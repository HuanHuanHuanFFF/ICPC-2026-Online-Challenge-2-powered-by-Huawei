"""Local SkyDiscover EvoX driver. Only feed reviewed C++ and Python to this process."""
import argparse
import asyncio
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import time

from skydiscover import run_discovery
from skydiscover.optimize.config import Config
from skydiscover.optimize.llm.base import LLMResponse


EXPERIMENTS = Path(__file__).resolve().parents[1]
BUILD = EXPERIMENTS.parents[1] / 'build/cf2291'
BASE = EXPERIMENTS.parent / 'solvers'/'CF2291A-Direct-ProReview-Codex-V22.cpp'
SCORER = BUILD / 'score.exe'

# 一次只替换一段。两个标志之间的空行也要保留，原样拼回时须与基线相同。
BLOCKS = {
    'orbit': ('void orbit(double until, int width) {', '// 移动一个点跨越全图'),
    'route': ('void optimizeRoute() {', 'void solve() {'),
    'market': ('namespace market {', '// 连续记录若干完整路径'),
    'defect': ('namespace defect {\nstruct Arc', 'namespace relink {'),
}


def split(source, block):
    start, end = BLOCKS[block]
    if source.count(start) != 1 or source.count(end) != 1:
        raise ValueError('V22 module boundaries changed')
    i, j = source.index(start), source.index(end)
    if i >= j:
        raise ValueError('Bad module range')
    seed = source[i:j].rstrip()
    return source[:i], seed, source[i + len(seed):]


def write(path, text):
    path.write_text(text, encoding='utf-8', newline='\n')


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


class PairedScore:
    """EvoX evaluator over a frozen baseline, scorer and development set."""

    def __init__(self, root, parts, cases, repeats):
        self.root, self.parts, self.cases, self.repeats = root, parts, cases, repeats
        self.base = root / 'base.cpp'
        write(self.base, ''.join(parts))
        self.inputs = [self.base, SCORER, EXPERIMENTS / 'duel.py', *cases]
        self.hashes = [sha(p) for p in self.inputs]
        self.evaluations = []

    def assemble(self, module):
        return self.parts[0] + module.strip() + self.parts[2]

    def __call__(self, program_path):
        module = Path(program_path).read_text(encoding='utf-8').strip()
        if not self.evaluations and module != self.parts[1]:
            raise SystemExit('Unexpected initial program')
        job = self.root / f'pair{len(self.evaluations):03d}'
        job.mkdir()
        source = job / 'candidate.cpp'
        write(source, self.assemble(module))
        cmd = [sys.executable, '-BI', EXPERIMENTS / 'duel.py', source,
               '--baseline', self.base, '--scorer', SCORER, '--cases', *self.cases,
               '--report', job / 'report', '--repeat', str(self.repeats), '--jobs', '1']
        if [sha(p) for p in self.inputs] != self.hashes:
            raise SystemExit('Baseline, scorer, harness or cases changed')
        with (job / 'duel.log').open('wb') as log:
            proc = subprocess.run(cmd, cwd=job, stdout=log, stderr=subprocess.STDOUT)
        if [sha(p) for p in self.inputs] != self.hashes or source.read_bytes() != self.assemble(module).encode():
            raise SystemExit(f'Inputs changed during {job.name}')
        summary = job / 'report/summary.json'
        data = json.loads(summary.read_text()) if summary.exists() else {}
        if proc.returncode or not data or data['base_failures'] or data['trial_failures']:
            if not self.evaluations or data.get('base_failures'):
                raise SystemExit(f'Unusable control, see {job}')
            metrics = {'validity': 0, 'combined_score': 0, 'error': f'Failed duel in {job.name}'}
        else:
            # 同一代码对自身的真实差值为 0。实测抖动仍保留在每组 report 内。
            control = module == self.parts[1]
            delta = 0. if control else data['total_delta']
            metrics = {'validity': 1, 'combined_score': 100 * len(self.cases) + delta,
                       'delta': delta, 'worst': 0. if control else data['worst_delta'],
                       'without_best': 0. if control else data['total_without_best_case'],
                       'max_seconds': data['max_trial_s']}
        entry = dict(job=job.name, sha256=sha(source), **metrics)
        self.evaluations.append(entry)
        with (self.root / 'duels.jsonl').open('a', encoding='utf-8') as f:
            print(json.dumps(entry), file=f)
        return metrics


class Relay:
    """SkyDiscover's init_client hook. No network client or second agent."""

    def __init__(self, root, wait, fixture=None):
        self.root, self.wait, self.fixture = root, wait, fixture
        self.requests = []

    async def generate(self, system_message, messages, **kwargs):
        if messages == [{'role': 'user', 'content': 'ping'}]:
            return LLMResponse(text='pong')
        # 上游还会并发请求三种摘要。保留种群统计原文，其余用上游的未摘要模板。
        if system_message.startswith('Summarize the population state'):
            return LLMResponse(text=messages[0]['content'])
        if system_message.startswith(('Summarize the downstream problem',
                                      'You are summarizing previous search algorithm')):
            return LLMResponse(text='')
        meta = system_message.startswith('You are an expert coder evolving a search algorithm')
        if not meta and 'CF2291A' not in system_message:
            raise SystemExit('Unexpected prompt type. Check pinned SkyDiscover version.')
        suffix = 'py' if meta else 'cpp'
        name = f'{len(self.requests) + 1:03d}.{suffix}'
        self.requests.append(name)
        prompt = '\n\n'.join([system_message, *(m['content'] for m in messages)])
        write(self.root / f'{name}.md', prompt)
        ready = self.root / f'{name}.reviewed'
        print(f'Waiting for {ready}', flush=True)
        if self.fixture:
            write(ready, self.fixture(name))
        deadline = time.monotonic() + self.wait
        while True:
            if (self.root / 'STOP').exists() or time.monotonic() > deadline:
                raise SystemExit('Stopped at the local handoff')
            if ready.exists():
                break
            await asyncio.sleep(0.5)
        code = ready.read_text(encoding='utf-8-sig').strip()
        if not code or '```' in code:
            raise SystemExit('Expected raw reviewed source without Markdown')
        lang = 'python' if meta else 'cpp'
        return LLMResponse(text=f'```{lang}\n{code}\n```')


def discover(score, client, block, iterations, interval, *, prompt=None, threshold=None):
    root = score.root
    manifest = {'module': block, 'iterations': iterations, 'switch_interval': interval,
                'repeat': score.repeats, 'wait_seconds': client.wait,
                'inputs': [{'name': path.name, 'sha256': digest}
                           for path, digest in zip(score.inputs, score.hashes)]}
    if threshold is not None:
        from skydiscover.optimize.search.evox.controller import CoEvolutionController
        # 每个搜索进程只跑一路。上游停滞和策略评分读同一个类属性。
        CoEvolutionController.DEFAULT_IMPROVEMENT_THRESHOLD = threshold
        manifest['improvement_threshold'] = threshold
    write(root / 'run.json', json.dumps(manifest, indent=2))
    initial = root / 'initial.cpp'
    write(initial, score.parts[1])
    # share_llm 同时接管策略生成；关闭自动标签，避免额外模型调用。
    config = Config.from_dict({
        'language': 'cpp', 'file_suffix': '.cpp', 'diff_based_generation': False,
        'max_solution_length': 60000, 'max_iterations': iterations, 'checkpoint_interval': 1,
        'llm': {'models': [{'name': 'local-review', 'api_base': 'file://relay',
                             'init_client': lambda cfg: client}]},
        'search': {'type': 'evox', 'share_llm': True, 'switch_interval': interval,
                   'num_context_programs': 2, 'output_dir': str(root / 'meta'),
                   'database': {'auto_generate_variation_operators': False}},
        'prompt': {'system_message': prompt or f"""CF2291A, V22, module {block}. Return the entire replacement
module only. See base.cpp for all callers and contracts. Seek a structural change in how
solutions are generated or recombined. Keep DAG, windows, integer budget, exact scoring,
the 4.20s internal deadline and 256 MB. No I/O or changes to evaluation. Maximize combined_score
= 100 per map plus the sum of paired mean point differences. Inspect per-map by_case.csv,
including regressions. Distinguish real mechanism changes from timer noise. Use the existing
C++ style, concise Chinese comments at non-obvious invariants and no packing macros."""},
        'evaluator': {'file_suffix': '.cpp', 'cascade_evaluation': False, 'max_retries': 0,
                      'timeout': 360 + 15 * len(score.cases) * score.repeats},
    })
    result = run_discovery(initial_program=initial, evaluator=score, config=config,
                           output_dir=str(root / 'sky'), cleanup=False)
    if not result.best_solution or result.metrics.get('test_validity') != 1:
        raise RuntimeError('Missing winner or failed final development replay')
    write(root / 'nominee.cpp', score.assemble(result.best_solution))
    if sha(root / 'nominee.cpp') != score.evaluations[-1]['sha256']:
        raise RuntimeError('Replay did not evaluate the nominated source')
    summary = json.dumps({'requests': client.requests, 'metrics': result.metrics}, indent=2)
    write(root / 'result.json', summary)
    print(summary)
    return result


def workdir():
    parent = BUILD / 'sky14'
    parent.mkdir(parents=True, exist_ok=True)
    root = Path(tempfile.mkdtemp(prefix='run-', dir=parent))
    print(root, flush=True)
    return root


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('block', choices=BLOCKS)
    parser.add_argument('cases', nargs='+', type=Path)
    parser.add_argument('--iterations', type=int, required=True)
    parser.add_argument('--switch', type=int, default=4)
    parser.add_argument('--repeat', type=int, choices=[2, 4], default=2)
    parser.add_argument('--wait', type=int, default=1200)
    args = parser.parse_args()
    cases = [p.resolve(strict=True) for p in args.cases]
    if min(args.iterations, args.switch, args.wait) < 1 or len(set(cases)) != len(cases):
        parser.error('Positive counts and distinct cases required')
    parts = split(BASE.read_text(encoding='utf-8'), args.block)
    if len(parts[1]) > 60000:
        parser.error('Seed exceeds EvoX module limit')
    root = workdir()
    score = PairedScore(root, parts, cases, args.repeat)
    discover(score, Relay(root, args.wait), args.block, args.iterations, args.switch)


if __name__ == '__main__':
    main()
