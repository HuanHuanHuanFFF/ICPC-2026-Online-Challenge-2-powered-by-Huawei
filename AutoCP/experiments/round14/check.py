"""Check a trusted standalone solver with the official scorer and a small exact oracle."""
import argparse
import ctypes as ct
import hashlib
import itertools
import json
import math
import os
from pathlib import Path
import random
import re
import subprocess
import time

BUILD = Path(__file__).resolve().parents[3] / 'build/cf2291'


def tiny(n, seed):
    rng = random.Random(seed)
    rnd = rng.randint
    jobs = [(rnd(0, 100000)/1000 if n > 1 else 0, rnd(0, 50000), rnd(1, 10000), rnd(1, 10000)) for _ in range(n)]
    base = 200000
    order = rng.sample(range(n), n)
    edges = [(a+1, b+1) for a, b in itertools.combinations(order, 2) if rnd(1, 6) == 1]
    win = [(rnd(1, order.index(i)+1), rnd(order.index(i)+1, n)) for i in range(n)]
    if seed % 2:
        win = [(1, n)] * n
    total = sum(base*p + o*q for _, o, p, q in jobs)
    total += sum(jobs[a][1] * jobs[b][2] for a, b in itertools.combinations(order, 2))
    rows = [(n, base, total), *jobs]
    for limit in [100000, 1000]:
        rows += [[rnd(0, limit)/1000 if i != j else 0 for j in range(n)] for i in range(n)]
    rows += [(len(edges),), *edges, *win]
    return '\n'.join(' '.join(map(str, row)) for row in rows) + '\n'


def oracle(data, out):
    tokens = iter(data.split())
    def num():
        return int(next(tokens))
    n, start, budget = num(), num(), num()
    jobs = [(float(next(tokens)), num(), num(), num()) for i in range(n)]
    S, R = [[[float(next(tokens)) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    edges = [(num()-1, num()-1) for _ in range(num())]
    windows = [(num(), num()) for _ in range(n)]
    quality = sum(j[0] for j in jobs)
    upper = quality + 100*(n-1)

    def score(pi):
        pos = [0]*n
        for t, i in enumerate(pi, 1):
            pos[i] = t
            if not windows[i][0] <= t <= windows[i][1]:
                return -1, None
        if any(pos[u] >= pos[v] for u, v in edges):
            return -1, None
        length, cost = start, 0
        gain = risk = 0.
        for t, i in enumerate(pi):
            _, o, p, q = jobs[i]
            cost += length*p + o*q
            length += o
            if t:
                gain += S[pi[t-1]][i]
                risk += R[pi[t-1]][i]
        if cost > budget:
            return -1, cost
        return 100*((quality+gain)/upper if upper else 1.)*math.exp(-cost/budget-.002*risk), cost

    words = out.split()
    assert all(re.fullmatch(r'[0-9]{1,10}', x) for x in words)
    order = [int(x)-1 for x in words]
    assert sorted(order) == list(range(n))
    got, cost = score(order)
    assert got >= 0
    opt = max(score(pi)[0] for pi in itertools.permutations(range(n))) if n <= 8 else None
    return got, cost, opt


def peak_mib(proc):
    if os.name != 'nt':
        return None
    class Counters(ct.Structure):
        _fields_ = [('size', ct.c_uint32), ('faults', ct.c_uint32), ('peak', ct.c_size_t),
                    ('rest', ct.c_size_t * 7)]
    c = Counters()
    if not ct.windll.psapi.GetProcessMemoryInfo(ct.c_void_p(int(proc._handle)), ct.byref(c), ct.sizeof(c)):
        raise ct.WinError()
    return round(c.peak / 2**20, 2)


def check(source, dest, stress):
    dest.mkdir(parents=True)
    raw = source.read_bytes()
    sha = hashlib.sha256(raw).hexdigest()
    print(source.name, len(raw), sha, flush=True)
    assert len(raw) <= 65535 and b'\0' not in raw
    exe = dest / 'solve.exe'
    subprocess.run(['g++', '-std=gnu++23', '-O2', source, '-o', exe], check=True, timeout=100)
    cases = [BUILD/'sample1.in', BUILD/'sample2.in']
    for n, seed in [(1, 0), (7, 41), (8, 88)]:
        f = dest / f'small{n}.in'
        f.write_text(tiny(n, seed), encoding='ascii')
        cases.append(f)
    cases.extend(BUILD / name for name in stress)
    for case in cases:
        out = dest / (case.stem + '.out')
        with case.open('rb') as inp, out.open('wb') as stdout:
            start = time.perf_counter()
            with subprocess.Popen([exe], stdin=inp, stdout=stdout, cwd=dest) as proc:
                try:
                    status = proc.wait(timeout=5)
                    assert status == 0
                except subprocess.TimeoutExpired:
                    proc.kill()
                    raise
                elapsed = round(time.perf_counter()-start, 4)
                peak = peak_mib(proc)
        assert peak is None or peak < 256
        feedback = subprocess.check_output([BUILD/'score.exe', case, out], text=True, timeout=10)
        value, cost, opt = oracle(case.read_text(), out.read_text())
        assert 'valid: yes' in feedback and int(re.search(r'cost: (\d+)', feedback)[1]) == cost
        assert abs(float(feedback.split()[-1])-value) < 1e-8
        row = dict(sha256=sha, case=case.name, cost=cost, points=value,
                   gap=None if opt is None else opt-value, seconds=elapsed, peak_mib=peak)
        print(json.dumps(row), flush=True)
        with (dest/'checks.jsonl').open('a') as log:
            print(json.dumps(row), file=log)
    assert hashlib.sha256(source.read_bytes()).hexdigest() == sha


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('dest', type=Path)
    parser.add_argument('stress', nargs='*', default=['bench0-tight.in', 'bench0-mix.in'])
    args = parser.parse_args()
    check(args.source.resolve(strict=True), args.dest.resolve(), args.stress)
