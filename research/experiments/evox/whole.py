"""Independent whole-program EvoX run. Input programs must be reviewed locally."""
import argparse
import logging
import math
import tempfile
from pathlib import Path
from relay import PairedScore, Relay, discover, write

PROMPT = """CF2291A. Return one complete standalone GNU C++23 program. Rewrite any part.
Maximize expected total score, favor new algorithms and representations. Use only stdin/stdout.
Respect the 5s, 256 MiB limits. Write clear code, brief Chinese comments, few macros.
Development fitness is 100 per case plus the sum of paired mean point differences against
this run's frozen seed. Check by_case.csv for failure patterns and timing variability.
Do not change the harness. Input contract and score follow.
"""


def run(root, seed, cases, repeat, rounds, switch, threshold, wait, fixture=None):
    code = seed.read_text(encoding='utf-8-sig').strip()
    if not code or len(code.encode()) > 60000 or 'main' not in code:
        raise ValueError('Expected a standalone C++ seed of at most 60000 bytes')
    # 前后不保留任何固定代码，初始、候选和重跑均为整份独立程序。
    score = PairedScore(root, ('', code, ''), cases, repeat)
    client = Relay(root, wait, fixture)
    task = (seed.parent / 'problem.txt').read_text(encoding='utf-8-sig')
    return discover(score, client, 'whole', rounds, switch,
                    prompt=PROMPT + task, threshold=threshold)


def smoke():
    from smoke import STRATEGY
    with tempfile.TemporaryDirectory() as temp:
        root = Path(temp)
        case = root / 'toy.in'
        write(case, '2 1 10\n1 0 1 1\n1 0 1 1\n0 10\n40 0\n0 0\n0 0\n0\n1 2\n1 2\n')
        write(root / 'problem.txt', 'independent toy')
        def program(output):
            return '#include <cstdio>\nint main(){' + output + ';}'
        seed = root / 'seed.cpp'
        write(seed, program('puts("1 2")'))
        replies = {'001.cpp': program('puts("2 1")'), '002.cpp': program('std::puts("2 1")'),
                   '003.py': STRATEGY, '004.cpp': program('puts("2 2")'),
                   '005.cpp': program('std::puts("1 2")')}
        result = run(root, seed, [case], 1, 4, 1, .05, 10, replies.__getitem__)
        logging.shutdown()  # Windows 不允许删除仍由上游日志占用的文件。
        assert result.best_score > 100 and result.metrics['test_combined_score'] == result.best_score
        assert (root / 'base.cpp').read_bytes() == seed.read_bytes()
        assert 'latest-after-switch' in (root / '004.cpp.md').read_text(encoding='utf8')
        for request in root.glob('*.md'):
            assert 'V22' not in request.read_text(encoding='utf8')
        print('PASS whole-program seed, switch, migration, sampling, invalid rejection and replay')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('folder', type=Path, nargs='?')
    p.add_argument('cases', nargs='*')
    p.add_argument('--seed', default='seed.cpp')
    p.add_argument('--iterations', type=int, default=5)
    p.add_argument('--switch', type=int, default=2)
    p.add_argument('--threshold', type=float, default=.05)
    p.add_argument('--repeat', type=int, default=1)
    p.add_argument('--wait', type=int, default=3600)
    p.add_argument('--smoke', action='store_true')
    args = p.parse_args()
    if args.smoke:
        smoke()
    else:
        if not args.folder or not args.cases or min(args.iterations, args.switch, args.repeat, args.wait) < 1:
            p.error('Supply a lane directory, cases, and positive counts')
        lane = args.folder.resolve(strict=True)
        inputs = [(lane / s).resolve(strict=True) for s in [args.seed, *args.cases]]
        if any(f.parent != lane for f in inputs) or len(set(inputs)) != len(inputs):
            p.error('Expected distinct local inputs in the lane directory')
        if not math.isfinite(args.threshold) or args.threshold < 0:
            p.error('Expected a nonnegative finite threshold')
        folder = Path(tempfile.mkdtemp(prefix='evo-', dir=lane))
        print(folder, flush=True)
        run(folder, inputs[0], inputs[1:], args.repeat, args.iterations, args.switch,
            args.threshold, args.wait)
