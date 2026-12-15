"""SkyDiscover model interface backed by the official Codex SDK, one thread per request."""
import asyncio
import hashlib
import json
import tempfile
import time

from openai_codex import ApprovalMode, AsyncCodex, CodexConfig, Sandbox
from openai_codex.generated.v2_all import ReasoningEffort, TurnStatus
from skydiscover.optimize.llm.base import LLMInterface, LLMResponse


class CodexBackend(LLMInterface):
    def __init__(self, model, *, effort='xhigh', timeout=900, sdk=AsyncCodex, log=None):
        self.model = model
        self.effort = ReasoningEffort(effort)
        self.timeout = timeout
        self.sdk = sdk
        self.log = log
        self.health = None
        self.failure = None

    async def probe(self):
        # 上游两个模型池的启动探测各限 15 秒。提前做真实请求，只缓存这次健康检查。
        reply = await self.generate('Connectivity test. Reply with the literal PONG only. No tools.',
                                    [{'role': 'user', 'content': 'ping'}])
        if reply.text.strip() != 'PONG':
            raise RuntimeError('Codex probe failed: expected PONG')
        self.health = reply

    async def generate(self, system_message, messages, **kwargs):
        if self.failure:
            raise RuntimeError(self.failure)
        if (self.health and not system_message and kwargs.get('max_tokens') == 1
                and messages == [{'role': 'user', 'content': 'ping'}]):
            return self.health
        if not messages or any(not isinstance(m.get('content'), str) for m in messages):
            raise ValueError('Expected text messages from EvoX')
        # SDK 的一轮只接受一个用户输入。单条原样转发，多条保留角色和顺序。
        prompt = (messages[0]['content'] if len(messages) == 1 and messages[0]['role'] == 'user'
                  else json.dumps(messages, ensure_ascii=False))
        start = time.monotonic()
        try:
            result = await self._turn(system_message, prompt)
        except (Exception, asyncio.CancelledError) as exc:
            # EvoX 会捕获部分模型异常并沿用原策略。停止继续请求，防止耗尽额度仍反复重试。
            self.failure = f'Codex {self.model}: {type(exc).__name__}: {exc}'
            raise
        if self.log:
            usage = result.usage.total.model_dump(mode='json') if result.usage else None
            row = dict(model=self.model, effort=self.effort.value, seconds=time.monotonic()-start,
                       prompt_sha256=hashlib.sha256((system_message+'\0'+prompt).encode()).hexdigest(),
                       reply_chars=len(result.final_response), usage=usage)
            with self.log.open('a', encoding='utf8') as f:
                print(json.dumps(row), file=f)
        return LLMResponse(text=result.final_response)

    async def _turn(self, system_message, prompt):
        # 摘要和策略可能在不同事件循环里并发请求，不跨循环复用客户端。
        with tempfile.TemporaryDirectory(prefix='evox-model-') as cwd:
            config = CodexConfig(cwd=cwd, config_overrides=(
                'features.memories=false', 'features.apps=false', 'features.plugins=false',
                'features.shell_tool=false', 'features.hooks=false', 'features.multi_agent=false',
                'features.multi_agent_v2=false', 'web_search="disabled"', 'project_doc_max_bytes=0',
            ))
            async with asyncio.timeout(self.timeout), self.sdk(config) as codex:
                account = (await codex.account()).account
                if account is None or account.root.type != 'chatgpt':
                    raise RuntimeError('Expected a ChatGPT login. Run codex login status.')
                thread = await codex.thread_start(
                    model=self.model, model_provider='openai', cwd=cwd, ephemeral=True, sandbox=Sandbox.read_only,
                    approval_mode=ApprovalMode.deny_all, developer_instructions=system_message)
                result = await thread.run(prompt, effort=self.effort)
                if result.status != TurnStatus.completed or not (result.final_response or '').strip():
                    raise RuntimeError(f'Codex returned no usable response: {result.status}, {result.error}')
                return result
