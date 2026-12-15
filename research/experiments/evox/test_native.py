"""Offline tests. Never start a paid or subscription model."""
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from openai_codex.generated.v2_all import TurnStatus

from codex_backend import CodexBackend

TOY = '2 1 10\n1 0 1 1\n1 0 1 1\n0 10\n40 0\n0 0\n0 0\n0\n1 2\n1 2\n'


class FakeSDK:
    """Only replace the external SDK transport."""
    def __init__(self, config):
        self.config = config

    async def __aenter__(self):
        return self

    async def __aexit__(self, *args):
        pass

    async def account(self):
        return SimpleNamespace(account=SimpleNamespace(root=SimpleNamespace(type='chatgpt')))

    async def thread_start(self, **kwargs):
        self.settings = kwargs
        if not kwargs['ephemeral'] or kwargs['sandbox'].value != 'read-only':
            raise AssertionError('A new ephemeral read-only thread is required')
        if list(Path(kwargs['cwd']).iterdir()):
            raise AssertionError('Model work directory is not empty')
        return self

    async def run(self, prompt, **kwargs):
        return SimpleNamespace(status=TurnStatus.completed, error=None, usage=None,
                               final_response=self.settings['developer_instructions'] + '|' + prompt)


class TransportTests(unittest.IsolatedAsyncioTestCase):
    async def test_persistent_effort_is_opt_in_and_reaches_the_sdk(self):
        from native import parse_args

        class ShowEffort(FakeSDK):
            async def run(self, prompt, **kwargs):
                return SimpleNamespace(status=TurnStatus.completed, error=None, usage=None,
                                       final_response=kwargs['effort'].value)

        default = parse_args(['--probe'])
        self.assertEqual((default.effort, default.model_timeout), ('xhigh', 900))
        args = parse_args(['--probe', '--effort', 'persistent', '--model-timeout', '3600'])
        client = CodexBackend(args.model, effort=args.effort, timeout=args.model_timeout, sdk=ShowEffort)
        result = await client.generate('test', [{'role': 'user', 'content': 'one'}])
        self.assertEqual((result.text, client.timeout), ('persistent', 3600))

    async def test_api_login_cannot_silently_replace_subscription(self):
        class ApiLogin(FakeSDK):
            async def account(self):
                return SimpleNamespace(account=SimpleNamespace(root=SimpleNamespace(type='apiKey')))

        backend = CodexBackend('offline', sdk=ApiLogin)
        with self.assertRaisesRegex(RuntimeError, 'ChatGPT login'):
            await backend.probe()
        with self.assertRaisesRegex(RuntimeError, 'ChatGPT login'):
            await backend.generate('no retry', [{'role': 'user', 'content': 'input'}])

    async def test_startup_check_reuses_only_a_real_model_response(self):
        class Echo(FakeSDK):
            async def run(self, prompt, **kwargs):
                return SimpleNamespace(status=TurnStatus.completed, final_response='PONG',
                                       error=None, usage=None)

        backend = CodexBackend('offline', sdk=Echo)
        await backend.probe()
        check = await backend.generate('', [{'role': 'user', 'content': 'ping'}], max_tokens=1)
        self.assertEqual(check.text, 'PONG')
        with self.assertRaisesRegex(RuntimeError, 'probe'):
            await CodexBackend('offline', sdk=FakeSDK).probe()

    async def test_new_thread_preserves_all_prompt_text_and_only_current_context(self):
        backend = CodexBackend('offline', sdk=FakeSDK)
        earlier = await backend.generate('任务', [{'role': 'user', 'content': '旧程序'}])
        self.assertIn('旧程序', earlier.text)
        reply = await backend.generate('Summarize the population state', [
            {'role': 'user', 'content': '输入'}, {'role': 'assistant', 'content': '答复'},
            {'role': 'user', 'content': '新问题'}])
        for part in ('Summarize the population state', '输入', '答复', '新问题'):
            self.assertIn(part, reply.text)
        self.assertNotIn('旧程序', reply.text)


class ScoringTests(unittest.TestCase):
    def test_light_rejects_over_budget_and_fast_scores_the_same_program(self):
        from native_score import NativeScore
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            case = root / 'toy.in'
            case.write_text(TOY)
            source = root / 'memory.cpp'
            source.write_text('#include <cstdio>\nvolatile char a[12<<20];\n'
                              'int main(){for(int i=0;i<sizeof(a);i+=4096)a[i]=1;'
                              'puts(SEARCH_MS==2250?"2 1":"1 2");}')
            light = NativeScore(root/'light', [case], profile='light')(source)
            self.assertEqual(light['full'], 0)
            log = json.loads((root/'light/eval0000/report.json').read_text())
            self.assertEqual(log['runs'][0]['status'], 'memory')
            fast = NativeScore(root/'fast', [case], profile='fast')(source)
            self.assertAlmostEqual(fast['combined_score'], 33.7124428, places=4)

    def test_comparison_uses_absolute_official_points_with_no_seed(self):
        from native_score import NativeScore
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            case = root / 'toy.in'
            case.write_text(TOY)
            source = root / 'solver.cpp'
            source.write_text('#include <cstdio>\nint main(){puts(SEARCH_MS>2500?"2 1":"1 2");}')
            score = NativeScore(root, [case], profile='pareto', repeat=2)
            result = score(source)
            self.assertAlmostEqual(result['full'], 33.7124428, places=4)
            self.assertAlmostEqual(result['short'], 9.6321265, places=4)
            self.assertEqual(result['combined_score'], result['full'])
            self.assertEqual(result['validity'], 1)
            self.assertEqual(result['failures'], 0)
            source.write_text('#include <cstdio>\nint main(){puts("1 1");}')
            bad = NativeScore(root / 'bad', [case])(source)
            self.assertEqual((bad['validity'], bad['combined_score']), (0, 0))

    def test_pareto_short_result_cannot_hide_an_invalid_primary_run(self):
        from native_score import NativeScore
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            case = root / 'toy.in'
            case.write_text(TOY)
            source = root / 'solver.cpp'
            source.write_text('#include <cstdio>\nint main(){puts(SEARCH_MS>2500?"2 2":"2 1");}')
            result = NativeScore(root, [case], profile='pareto')(source)
            self.assertEqual((result['failures'], result['validity']), (1, 0))


class NativeSearchTests(unittest.TestCase):
    def test_cli_does_not_start_evolution_without_explicit_run(self):
        cli = Path(__file__).with_name('native.py')
        result = subprocess.run([sys.executable, '-B', '-X', 'utf8', cli],
                                capture_output=True, text=True, encoding='utf8', timeout=30)
        self.assertEqual(result.returncode, 2)
        self.assertIn('--probe', result.stderr)
        self.assertIn('--run', result.stderr)

    def test_source_limit_checked_before_connecting(self):
        from native import parse_args
        import contextlib
        import io
        self.assertEqual(parse_args(['--probe']).max_source_chars, 60000)
        with contextlib.redirect_stderr(io.StringIO()):
            for limit in ['0','60001']:
                with self.assertRaises(SystemExit):
                    parse_args(['--probe', '--max-source-chars', limit])

    def test_blank_start_all_requests_and_strategy_migration(self):
        from collections import Counter
        from skydiscover.optimize.llm.base import LLMResponse
        from skydiscover.optimize.search.evox.utils.variation_operator_generator import COMBINED_SYSTEM_PROMPT
        from smoke import STRATEGY
        from native import evolve

        requests = Counter()
        prompts = []

        class Provider:
            async def generate(self, system_message, messages, **kwargs):
                text = messages[0]['content']
                if text == 'ping':
                    return LLMResponse(text='pong')
                if system_message == COMBINED_SYSTEM_PROMPT:
                    role = 'operators'
                    answer = '### EXPLORATION\nExplore.\n### EXPLOITATION\nRefine.'
                elif system_message.startswith('Summarize the population state'):
                    role, answer = 'population', 'Equal scores'
                elif system_message.startswith('Summarize the downstream problem'):
                    role, answer = 'task', 'Order two tasks'
                elif system_message.startswith('You are summarizing previous search algorithm'):
                    role, answer = 'prior', 'Previous selection was uniform'
                elif system_message.startswith('You are an expert coder evolving a search algorithm'):
                    role = 'strategy'
                    code = STRATEGY.replace('latest-after-switch', f'switched-{requests[role] + 1}')
                    answer = '```python\n' + code + '\n```'
                else:
                    role = 'solution'
                    prompts.append(system_message + text)
                    output = '2 1' if len(prompts) == 6 else '1 2'
                    answer = ('```cpp\n#include <cstdio>\nint main(){puts("' + output +
                              '");} // ' + str(len(prompts)) + '\n```')
                requests[role] += 1
                return LLMResponse(text=answer)

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            case = root / 'toy.in'
            case.write_text(TOY)
            result = evolve(root/'run', [case], 'Order two tasks.', Provider(),
                            iterations=6, switch=2)
            self.assertIn('Your solution here', prompts[0])
            self.assertNotIn('seed.cpp', prompts[0])
            self.assertIn('switched-2', prompts[-1])
            self.assertEqual(set(requests), {'solution', 'operators', 'population',
                                             'task', 'prior', 'strategy'})
            self.assertAlmostEqual(result.metrics['test_combined_score'], 33.7124428, places=4)
            self.assertIn('puts("2 1")', (root/'run'/'nominee.cpp').read_text())
            requests.clear()
            prompts.clear()
            result = evolve(root/'dual', [case], 'Order two tasks.', Provider(),
                            iterations=6, switch=2, profile='pareto', max_source_chars=14000)
            self.assertIn('"max_source_chars": 14000', (root/'dual'/'run.json').read_text())
            self.assertIn('14000 characters', (root/'dual'/'task.txt').read_text())
            self.assertIn('switched-2', prompts[-1])
            self.assertAlmostEqual(result.metrics['test_full'], 33.7124428, places=4)
            self.assertAlmostEqual(result.metrics['test_short'], 33.7124428, places=4)
