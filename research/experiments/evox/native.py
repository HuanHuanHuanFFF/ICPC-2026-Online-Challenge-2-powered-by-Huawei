"""Native SkyDiscover EvoX, from scratch, with a Codex SDK backend."""
import argparse
import asyncio
import json
import logging
import shutil
import tempfile
from importlib.metadata import version
from pathlib import Path

from skydiscover import run_discovery
from skydiscover.optimize.config import Config

from codex_backend import CodexBackend
from native_score import BUILD, PROFILES, NativeScore, digest


def evolve(root, cases, problem, client, *, iterations=100, switch=None, profile='full', repeat=1,
           cf_feedback=False, max_source_chars=60000):
    if not 1 <= max_source_chars <= 60000:
        raise ValueError('Invalid source character limit')
    if cf_feedback and profile == 'pareto':
        raise ValueError('CF feedback requires one objective')
    root = Path(root).resolve()
    root.mkdir(parents=True, exist_ok=False)
    scorer = NativeScore
    if cf_feedback:
        from evo15.official15 import official_scorer
        scorer = official_scorer(NativeScore)
    score = scorer(root, cases, profile, repeat)
    database = {'auto_generate_variation_operators': True}
    if profile == 'pareto':
        database.update(pareto_objectives=['full', 'short'], fitness_key='full',
                        higher_is_better={'full': True, 'short': True})
    search = {'type': 'evox', 'share_llm': True, 'database': database,
              'output_dir': str(root/'meta')}
    if switch is not None:
        search['switch_interval'] = switch
    budgets = ', '.join(f'{name}: -DSEARCH_MS={ms}, process limit {seconds}s'
                        for name, ms, seconds in score.budgets)
    if cf_feedback:
        compact = profile in ('light','fast')
        target = '10000-16000' if compact else '20000-30000'
        local = 'development' if compact else 'full'
        limit = ("""Prefer one compact, clearly explained algorithm. Keep source under 20000 UTF-8 bytes,
with ordinary formatting and no code golf. Ensure the unmodified source's default SEARCH_MS value
equals this track's time budget when compiled without any command-line defines.
Keep the stated memory and time limits throughout. Submit no benchmark-specific code.""" if compact
                 else 'Do not expand a parent above 45000 bytes; simplify it first.')
        if max_source_chars < 60000:
            target = f'{max_source_chars//2}-{max_source_chars*2//3}'
            limit = """Use a single, readable algorithm. Prefer replacing an idea to accumulating modules.
Simplify the algorithm if necessary. No code golf or artificially long lines.
Set the default SEARCH_MS to this track's time budget. Submit no benchmark-specific code."""
        objective = f"""The primary fitness combined_score is the confirmed official Codeforces preliminary score (25 cases).
The local {local} score is a diagnostic on synthetic inputs only. Solve for the official task.
Your WHOLE source must fit within {max_source_chars} characters and 65535 UTF-8 bytes. Aim for {target}
bytes including comments, leaving room for future generations. Do not provide long explanations.
Compile on MinGW GCC 13 and GCC 14 C++23. Prefer portable input functions and standard headers.
Keep the code in its own namespace. {limit}"""
    else:
        objective = f"combined_score uses {score.budgets[0][0]}. Objectives: {database.get('pareto_objectives', ['combined_score'])}."
        if max_source_chars < 60000:
            objective += f" Output at most {max_source_chars} characters of readable C++."
    prompt = f"""CF2291A. Independently design a complete GNU C++23 solver. You can rewrite any part.
Return the entire program in one cpp code block. Use stdin/stdout only. Do not use tools,
external files, or assumptions about test identities. Use clear names and brief Chinese comments.
This experiment measures peak working set <= {score.limit} MiB. {budgets}.
Use SEARCH_MS as the internal deadline in milliseconds from startup, including input time.
Define it as {score.budgets[0][1]} if absent. Maximize expected total official points.
Per budget, average each input's points over repetitions and sum the means.
Invalid outputs, timeouts and memory violations score zero on the affected input.
{objective}

{problem}"""
    model = getattr(client, 'model', 'offline')
    cfg = Config.from_dict({
        'language': 'cpp', 'file_suffix': '.cpp', 'diff_based_generation': False,
        'max_iterations': iterations, 'checkpoint_interval': min(iterations, 10),
        'max_solution_length': max_source_chars,
        'llm': {'models': [{'name': model, 'api_base': 'sdk://codex',
                            'init_client': lambda _: client}]},
        'search': dict(search, database=database.copy()),
        'prompt': {'system_message': prompt},
        'evaluator': {'file_suffix': '.cpp', 'cascade_evaluation': False, 'max_retries': 0,
                      'timeout': (7500 if cf_feedback else 0) + len(score.budgets) * (150 + 22 * len(cases) * repeat)},
    })
    effort = client.effort.value if isinstance(client, CodexBackend) else None
    manifest = dict(fitness_source='official CF receipt' if cf_feedback else 'local development',
                    iterations=iterations, model=model, effort=effort, max_source_chars=max_source_chars,
                    model_timeout_s=getattr(client, 'timeout', None),
                    sdk=version('openai-codex'), profile=profile, budgets=score.budgets,
                    memory_mib=score.limit, repeat=repeat, search=search,
                    inputs=[{'file': path.name, 'sha256': sig} for path, sig in score.hashes.items()])
    (root/'run.json').write_text(json.dumps(manifest, indent=2), encoding='utf8')
    (root/'task.txt').write_text(prompt, encoding='utf8')
    # 上游向根日志添加文件句柄，在 Windows 上会阻止本轮目录被释放。
    logger = logging.getLogger()
    handlers, level = logger.handlers.copy(), logger.level
    try:
        result = run_discovery(initial_program=None, evaluator=score, config=cfg,
                               output_dir=str(root/'sky'), cleanup=False)
    finally:
        for handler in logger.handlers.copy():
            if handler not in handlers:
                logger.removeHandler(handler)
                handler.close()
        logger.setLevel(level)
    if getattr(client, 'failure', None):
        raise RuntimeError(client.failure)
    if not result.best_solution or result.metrics.get('test_validity') != 1:
        raise RuntimeError('No valid nominee and replay. See sky/logs and scores.jsonl.')
    last = score.evaluations[-1]
    source = root / last['job'] / 'candidate.cpp'
    if (digest(source) != last['sha256']
            or source.read_text(encoding='utf8').strip() != result.best_solution.strip()):
        raise RuntimeError('Final replay source does not match the nominated program')
    (root/'nominee.cpp').write_bytes(source.read_bytes())
    summary = dict(sha256=last['sha256'], metrics=result.metrics, replay=last['job'])
    (root/'result.json').write_text(json.dumps(summary, indent=2), encoding='utf8')
    return result


def parse_args(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument('--probe', action='store_true', help='Send one SDK connectivity request only')
    action.add_argument('--run', action='store_true',
                        help='Start evolution. Compiles and executes generated C++ and loads generated Python locally.')
    parser.add_argument('--model', default='gpt-6.3-astra')
    parser.add_argument('--effort', choices=('low', 'medium', 'high', 'xhigh', 'max', 'persistent'),
                        default='xhigh', help='Codex effort for each independent request, including strategy and summaries')
    parser.add_argument('--model-timeout', type=int, default=900, metavar='SECONDS',
                        help='Timeout per SDK request (default 900). Never changes the solver time limit.')
    parser.add_argument('--profile', choices=PROFILES, default='full')
    parser.add_argument('--cf-feedback', action='store_true',
                        help='Rank by verified CF receipts supplied by the controller. Does not submit.')
    parser.add_argument('--iterations', type=int, default=100)
    parser.add_argument('--max-source-chars', type=int, default=60000,
                        help='Hard character limit for a complete solver in the upstream controller')
    parser.add_argument('--switch', type=int, help='Override the upstream stall window')
    parser.add_argument('--repeat', type=int, default=1)
    parser.add_argument('--problem', type=Path, default=Path(__file__).with_name('problem.txt'))
    parser.add_argument('--output', type=Path, help='New run folder, never reused')
    parser.add_argument('cases', type=Path, nargs='*', help='Development inputs, default bench0-*.in')
    args = parser.parse_args(argv)
    if not 1 <= args.max_source_chars <= 60000:
        parser.error('--max-source-chars must be between 1 and 60000')
    if args.cf_feedback and (not args.run or args.profile == 'pareto'):
        parser.error('--cf-feedback requires --run and a single objective')
    if min(args.iterations, args.repeat, args.model_timeout) < 1 or (args.switch is not None and args.switch < 1):
        parser.error('iterations, switch, repeat and model-timeout must be positive')
    if args.run:
        args.cases = args.cases or sorted(BUILD.glob('bench0-*.in'))
        if not args.problem.is_file() or not args.cases or not all(f.is_file() for f in args.cases):
            parser.error('Supply a nonempty problem description and input files')
        if not shutil.which('g++') or not (BUILD/'score.exe').is_file():
            parser.error('Requires g++ and build/cf2291/score.exe')
        if len(set(f.resolve() for f in args.cases)) != len(args.cases):
            parser.error('Duplicate input files')
        if args.output is not None and args.output.exists():
            parser.error('Output folder already exists')
    return args


def main():
    args = parse_args()
    if args.run:
        problem = args.problem.read_text(encoding='utf-8-sig').strip()
        if not problem:
            raise SystemExit('Problem description is empty')
    client = CodexBackend(args.model, effort=args.effort, timeout=args.model_timeout)
    asyncio.run(client.probe())
    print(f'Codex SDK {version("openai-codex")} / {args.model} / {args.effort}: PONG', flush=True)
    if args.probe:
        return
    output = args.output or Path(tempfile.mkdtemp(prefix='evox-native-', dir=BUILD))/'run'
    print(output.resolve(), flush=True)
    client.log = output/'requests.jsonl'
    result = evolve(output, args.cases, problem, client, iterations=args.iterations,
                    switch=args.switch, profile=args.profile, repeat=args.repeat,
                    cf_feedback=args.cf_feedback, max_source_chars=args.max_source_chars)
    print('Development scores:', result.metrics)


if __name__ == '__main__':
    main()
