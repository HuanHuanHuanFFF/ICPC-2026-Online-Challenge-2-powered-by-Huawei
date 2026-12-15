"""CF2291A scoring for seedless search. Run the controller in a disposable environment."""
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
import time

EXPERIMENTS = Path(__file__).resolve().parents[1]
BUILD = EXPERIMENTS.parents[1] / 'build/cf2291'
sys.path.insert(0, str(EXPERIMENTS))
from round14.check import peak_mib

# 名称、编译时 SEARCH_MS、外部超时秒数。候选必须在超时前完成标准输出。
FULL = ('full', 4500, 5.0)
PROFILES = {
    'full': (256, (FULL,)),
    'light': (8, (FULL,)),
    'fast': (48, (('short', 2250, 2.5),)),
    'pareto': (256, (FULL, ('short', 1800, 2.0))),
}


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


class NativeScore:
    """Maximize the sum of per-input mean official points, including zeroes."""
    def __init__(self, root, cases, profile='full', repeat=1, scorer=BUILD/'score.exe'):
        self.root = Path(root)
        self.cases = [Path(f).resolve(strict=True) for f in cases]
        self.scorer = Path(scorer).resolve(strict=True)
        self.compiler = shutil.which('g++')
        if os.name != 'nt' or not self.compiler:
            raise RuntimeError('Requires Windows peak working set measurement and g++')
        if repeat < 1 or not self.cases or len(set(self.cases)) != len(self.cases):
            raise ValueError('Expected distinct inputs and repeat >= 1')
        self.repeat = repeat
        self.limit, self.budgets = PROFILES[profile]
        self.hashes = {f: digest(f) for f in [self.scorer, *self.cases]}
        self.evaluations = []

    def _run(self, exe, case, output, timeout):
        start = time.perf_counter()
        with case.open('rb') as inp, output.open('wb') as out, subprocess.Popen(
                [exe], stdin=inp, stdout=out, stderr=subprocess.DEVNULL, cwd=exe.parent) as proc:
            try:
                proc.wait(timeout=timeout)
                status = 'runtime_error' if proc.returncode else 'valid'
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
                status = 'timeout'
            seconds = time.perf_counter() - start
            peak = peak_mib(proc)
        if peak > self.limit:
            status = 'memory'
        if output.stat().st_size > 65536:
            status = 'excessive_output'
        points = 0.
        if status == 'valid':
            check = subprocess.run([self.scorer, case, output], capture_output=True,
                                   text=True, timeout=15, cwd=exe.parent)
            if check.returncode == 1 and 'valid: no' in check.stdout:
                status = 'invalid'
            else:
                match = re.search(r'^points: ([\d.]+)\s*$', check.stdout, re.M)
                if check.returncode or 'valid: yes' not in check.stdout or not match:
                    raise RuntimeError('Official scorer failed for ' + case.name)
                points = float(match[1])
                if not 0 <= points <= 100:
                    raise RuntimeError('Unexpected official score')
        return dict(case=case.name, status=status, points=points, seconds=seconds, peak_mib=peak)

    def _verify(self):
        if any(digest(f) != h for f, h in self.hashes.items()):
            raise RuntimeError('Input or scorer changed during evolution')

    def __call__(self, program_path):
        self._verify()
        job = self.root / f'eval{len(self.evaluations):04d}'
        job.mkdir(parents=True)
        source = job / 'candidate.cpp'
        source.write_bytes(Path(program_path).read_bytes())
        signature = digest(source)
        results, scores = [], {}
        error = None
        if source.stat().st_size > 65535:
            error = 'Source exceeds 65535 bytes'
        with tempfile.TemporaryDirectory(prefix='evox-bin-') as tmp:
            for name, millis, timeout in self.budgets:
                if error:
                    break
                exe = Path(tmp) / (name + '.exe')
                log = job / (name + '.log')
                try:
                    with log.open('wb') as out:
                        compiled = subprocess.run(
                            [self.compiler, '-std=gnu++23', '-O2', f'-DSEARCH_MS={millis}',
                             source, '-o', exe], stdout=out, stderr=subprocess.STDOUT,
                            stdin=subprocess.DEVNULL, timeout=120, cwd=tmp)
                except subprocess.TimeoutExpired:
                    error = 'Compile timeout'
                    break
                if compiled.returncode:
                    error = log.read_text(encoding='utf8', errors='replace')[:1200] or 'Compile error'
                    break
                means = []
                for i, case in enumerate(self.cases):
                    runs = []
                    for rep in range(self.repeat):
                        out = job / f'{name}-{i}-{rep}.out'
                        row = self._run(exe, case, out, timeout)
                        results.append(dict(budget=name, repeat=rep, **row))
                        runs.append(row['points'])
                    means.append(statistics.mean(runs))
                scores[name] = math.fsum(means)
        self._verify()
        if digest(source) != signature:
            raise RuntimeError('Candidate changed during evaluation')
        failures = sum(r['status'] != 'valid' for r in results)
        # 无效输出只让该测试点记零。主时限全无效或编译失败的程序不入选。
        primary = self.budgets[0][0]
        valid = not error and any(r['budget'] == primary and r['status'] == 'valid' for r in results)
        if not valid:
            scores = {name: 0. for name, _, _ in self.budgets}
        metrics = dict(validity=int(valid), combined_score=scores[primary],
                       failures=failures, **scores)
        if error or not valid:
            metrics['error'] = error or 'No valid outputs'
        entry = dict(job=job.name, sha256=signature, **metrics)
        self.evaluations.append(entry)
        (job/'report.json').write_text(json.dumps(dict(**entry, runs=results), indent=2), encoding='utf8')
        with (self.root/'scores.jsonl').open('a', encoding='utf8') as f:
            print(json.dumps(entry), file=f)
        return metrics
