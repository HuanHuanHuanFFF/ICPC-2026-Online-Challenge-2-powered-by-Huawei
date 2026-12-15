"""Offline, paired CF2291A comparison. Runs trusted local C++ files, not a sandbox."""
import argparse
import concurrent.futures
import csv
import hashlib
import json
import math
from pathlib import Path
import re
import statistics
import subprocess
import sys
import tempfile
import time


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def evaluate(exe, case, output, scorer, timeout):
    start = time.perf_counter()
    try:
        with case.open('rb') as inp, output.open('wb') as out, \
                output.with_suffix('.stderr').open('wb') as err:
            result = subprocess.run([exe], stdin=inp, stdout=out, cwd=output.parent,
                                    timeout=timeout, stderr=err)
    except subprocess.TimeoutExpired:
        return 'timeout', 0., time.perf_counter() - start
    duration = time.perf_counter() - start
    if result.returncode:
        return 'runtime_error', 0., duration
    if output.stat().st_size > 65536:
        return 'excessive_output', 0., duration
    check = subprocess.run([scorer, case, output], capture_output=True, text=True, timeout=15)
    if check.returncode == 1 and 'valid: no' in check.stdout:
        return 'invalid', 0., duration
    points = re.search(r'^points: ([\d.]+)\s*$', check.stdout, re.MULTILINE)
    if check.returncode or 'valid: yes' not in check.stdout or not points:
        raise RuntimeError(f'Cannot score {case.name}: {check.stdout} {check.stderr}')
    score = float(points[1])
    if not 0 <= score <= 100:
        raise ValueError('Scorer returned invalid points')
    return 'valid', score, duration


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('candidate', type=Path)
    parser.add_argument('--baseline', type=Path,
                        default=Path(__file__).resolve().parents[1] / 'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp')
    parser.add_argument('--scorer', type=Path, required=True)
    parser.add_argument('--cases', type=Path, nargs='+', required=True,
                        help='directories of *.in files or individual input files')
    parser.add_argument('--report', type=Path, required=True, help='new results directory')
    parser.add_argument('--repeat', type=int, default=4,
                        help='paired repetitions per input (default: 4, balanced ABBA/BAAB)')
    parser.add_argument('--jobs', type=int, default=1)
    parser.add_argument('--limit', type=float, default=5.0)
    args = parser.parse_args()
    if args.repeat < 1 or args.jobs < 1 or not 0 < args.limit <= 5:
        parser.error('Expected repeat/jobs >= 1 and 0 < limit <= 5')
    cases = [file.resolve(strict=True) for path in args.cases
             for file in (sorted(path.glob('*.in')) if path.is_dir() else [path])]
    if not cases or len(set(cases)) != len(cases):
        parser.error('Expected a nonempty collection of different files')
    scorer = args.scorer.resolve(strict=True)
    sources = {'base': args.baseline.resolve(strict=True), 'trial': args.candidate.resolve(strict=True)}
    report = args.report.resolve()
    report.mkdir(exist_ok=False, parents=True)
    hashes = {key: digest(path) for key, path in sources.items()}
    hashes['scorer'] = digest(scorer)
    hashes['cases'] = [digest(path) for path in cases]
    (report/'hashes.json').write_text(json.dumps(hashes, indent=2))
    flags = ['-std=gnu++23', '-O2', '-Wall', '-Wextra', '-Wshadow']
    manifest = {
        'baseline': args.baseline.name, 'candidate': args.candidate.name,
        'compiler': subprocess.check_output(['g++', '--version'], text=True).splitlines()[0],
        'flags': flags, 'python': sys.version.split()[0], 'jobs': args.jobs,
        'repeats': args.repeat, 'timeout_s': args.limit, 'cache': False,
        'first_in_pair': 'ABBA repeated for even input indices, BAAB for odd; A=base',
        'cases': [case.name for case in cases]
    }
    (report/'run.json').write_text(json.dumps(manifest, indent=2, ensure_ascii=False), encoding='utf-8')
    with tempfile.TemporaryDirectory(prefix='route-duel-') as folder:
        binaries = {}
        for key, source in sources.items():
            copy = report / (key + '.cpp')
            copy.write_bytes(source.read_bytes())
            if digest(copy) != hashes[key]:
                raise RuntimeError('Source changed during compilation setup')
            binaries[key] = Path(folder)/(key+'.exe')
            subprocess.run(['g++', *flags, copy, '-o', binaries[key]], check=True, timeout=120)

        def pair(job):
            repeat, i = job
            scores = {}
            base_first = (repeat % 4 in (0, 3)) == (i % 2 == 0)
            order = ['base', 'trial'] if base_first else ['trial', 'base']
            for key in order:
                out = report / f'{i}-{repeat}.{key}.out'
                scores[key] = evaluate(binaries[key], cases[i], out, scorer, args.limit)
            a, b = scores['base'], scores['trial']
            return (i, cases[i].name, repeat, order[0], *a, *b, b[1] - a[1])

        results = []
        with concurrent.futures.ThreadPoolExecutor(args.jobs) as pool, \
                (report/'pairs.csv').open('w', newline='', encoding='utf-8') as log:
            writer = csv.writer(log)
            writer.writerow(['id','case','repeat','first','base_status','base','base_sec',
                             'trial_status','trial','trial_sec','delta'])
            tasks = ((r, i) for r in range(args.repeat) for i in range(len(cases)))
            for row in pool.map(pair, tasks):
                results.append(row)
                writer.writerow(row)
                log.flush()
        if any(digest(f) != h for f, h in zip(cases, hashes['cases'])) or digest(scorer) != hashes['scorer']:
            raise RuntimeError('Scorer or cases changed during comparison')

    # Each instance counts once regardless of how many times it was run.
    deltas = []
    with (report/'by_case.csv').open('w', newline='', encoding='utf-8') as log:
        writer = csv.writer(log)
        writer.writerow(['id','case','base_mean','trial_mean','delta_mean','delta_min','delta_max',
                         'base_first_runs','trial_first_runs'])
        for i, case in enumerate(cases):
            rows = results[i::len(cases)]  # pool.map preserves the repeat-major task order.
            if len(rows) != args.repeat or any(r[0] != i for r in rows):
                raise RuntimeError('Incomplete or misordered pair log')
            diff = [r[-1] for r in rows]
            deltas.append(statistics.mean(diff))
            first = sum(r[3] == 'base' for r in rows)
            writer.writerow([i,case.name,statistics.mean(r[5] for r in rows),
                             statistics.mean(r[8] for r in rows),deltas[-1],min(diff),max(diff),
                             first,args.repeat-first])
    summary = {
        'cases': len(cases), 'repeats': args.repeat, 'jobs': args.jobs, 'limit': args.limit,
        'base_failures': sum(row[4] != 'valid' for row in results),
        'trial_failures': sum(row[7] != 'valid' for row in results),
        'max_trial_s': max(row[9] for row in results),
        'total_delta': math.fsum(deltas), 'median_delta': statistics.median(deltas),
        'wins': sum(d > 1e-8 for d in deltas), 'losses': sum(d < -1e-8 for d in deltas),
        'worst_delta': min(deltas), 'best_delta': max(deltas),
        'total_without_best_case': math.fsum(deltas) - max(deltas),
        'balanced_order': args.repeat % 2 == 0
    }
    text = json.dumps(summary, indent=2)
    (report/'summary.json').write_text(text)
    print(text)
    if summary['trial_failures'] or summary['base_failures']:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
