"""Single-core V4.1/V5 causal audit. Source snapshots and raw logs stay in build/."""
import argparse
import csv
import ctypes as ct
import hashlib
import math
import os
from pathlib import Path
import re
import subprocess as sp
import time

HERE = Path(__file__).resolve().parent
BASE = HERE.parents[1]
DATA = BASE.parent / 'build' / 'cf2291'
OUT = DATA / 'attrib13'
OUT.mkdir(parents=True, exist_ok=True)
os.environ.update(TEMP=str(OUT), TMP=str(OUT), TMPDIR=str(OUT), OMP_NUM_THREADS='1')


def pin():
    if os.name == 'nt':
        k = ct.WinDLL('kernel32', use_last_error=True)
        mask, system = ct.c_size_t(), ct.c_size_t()
        h = ct.c_void_p(-1)
        assert k.GetProcessAffinityMask(h, ct.byref(mask), ct.byref(system))
        cpu = [i for i in range(64) if mask.value >> i & 1]
        bit = cpu[min(10, len(cpu)-1)]
        if not k.SetProcessAffinityMask(h, ct.c_size_t(1 << bit)):
            raise ct.WinError(ct.get_last_error())
        assert k.GetProcessAffinityMask(h, ct.byref(mask), ct.byref(system))
        assert mask.value == 1 << bit
    else:
        bit = min(os.sched_getaffinity(0))
        os.sched_setaffinity(0, {bit})
    print('pinned logical CPU', bit, flush=True)


def build(wall):
    # Non-invasive source instrumentation; fail on drift.
    src = (BASE / 'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf-8')
    def sub(old, new):
        nonlocal src
        assert src.count(old) == 1, old
        src = src.replace(old, new)
    sub('int main() {', 'int unused_original_main() {')
    sub(" : ' ');\n}", " : ' ');\n    return 0;\n}")
    sub('    lower = fixedCost;', '''    if (!useChain) { preparePairs(); return; }
    lower = fixedCost;''')
    sub('    if (lower > budget || trace(best) != best.cost || elapsed() >= until) return;',
        '''    assert(lower <= budget && trace(best) == best.cost);
    beamLower[rev] = lower;
    if (elapsed() >= until) return;''')
    sub('        if (s.cost == lower + layer[i].extra) record(s);',
        '''        assert(s.cost == lower + layer[i].extra);
        record(s);''')
    sub('    for (int i = 0; i < live; ++i) {\n        Route s;',
        '''    beamDone[rev] = live;
    for (int i = 0; i < live; ++i) {
        Route s;''')
    sub('        if (pool.empty()) return;', '''        if (pool.empty()) { beamDone[rev] = -t; return; }''')
    sub('                if (lower + state.extra + more > budget) continue;',
        '''                if (lower + state.extra + more > budget) {
                    if constexpr (detailed) ++beamOver;
                    continue;
                }''')
    sub('        layer.swap(next);', '''        if constexpr (detailed) {
            for (int i=0;i<live;i++)
                beamHash = (beamHash ^ (next[i].maskHash + next[i].order[t])) * 1099511628211ULL;
        }
        layer.swap(next);''')
    # Diagnostic hooks do not consume entropy. No changes inside exchangeBlocks.
    sub('    exchangeBlocks(l, j, k, r, temp, penalty, costOnly);',
        '''    if constexpr (detailed) if (!costOnly) checkSingle(l, j, k, r);
    exchangeBlocks(l, j, k, r, temp, penalty, costOnly);''')
    sub('        if (penalty < 0 && cur.cost + dc > budget) return;',
        '''        if constexpr (detailed) observe(cur.cost + dc <= budget);
        if (penalty < 0 && cur.cost + dc > budget) return;''')
    sub('            if (dc > free && penalty < 0) continue;',
        '''            if constexpr (detailed) observe(dc <= free);
            if (dc > free && penalty < 0) continue;''')
    sub('    if (left) exchangeBlocks(left, j, j + 1, right, INF, penalty, false);',
        '''    if constexpr (detailed) if (probe) return;
    if (left) exchangeBlocks(left, j, j + 1, right, INF, penalty, false);''')
    # Wall mode keeps the original timing, proposals and annealing phases.
    sub('            offset = clamp(offset * 0.965 + step, -0.60, 0.69);',
        '''            if (feedback) offset = clamp(offset * 0.965 + step, -0.60, 0.69);
            totalMoved += moved;
            lastOffset = offset;
            ++adjustments;''')
    sub('        double temp = edgeScale * 0.52 * exp(offset - 1.65 * t0 - 3.8 * max(0.0, t0 - 0.89));',
        '''        double temp = temperature(t0, offset);
        totalProps += 256;''')
    # Independent of run order: no embedded per-run switches in the beam core.
    (OUT / 'v5.inc').write_text(src, encoding='utf-8')
    flags = ['-std=c++23', '-O3', '-Wall', '-Wextra', '-I', str(OUT)]
    if wall:
        flags.append('-DWALL')
    exe = 'wall' if wall else 'mech'
    sp.run(['g++', *flags, HERE/'audit.cpp', '-o', exe+'.exe'], cwd=OUT, check=True)
    print('built', exe, 'v5.inc sha256', digest(OUT/'v5.inc'), flush=True)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def score(case, output):
    ret = sp.run([DATA/'score.exe', case, output], cwd=OUT, capture_output=True, text=True,
                 timeout=15, check=True)
    assert 'valid: yes' in ret.stdout, ret
    return float(re.search(r'^points: ([\d.]+)\s*$', ret.stdout, re.M)[1])


def checker(case):
    # Independent verification using original windows, prices, matrices and DAG.
    inp = case.read_bytes().split()
    n, start, B = map(int, inp[:3])
    jobs = [tuple(map(float,inp[3+4*i:7+4*i])) for i in range(n)]
    Q = sum(j[0] for j in jobs)
    base = 3 + 4*n
    end = base + 2*n*n
    m = int(inp[end])
    edges = [(int(inp[end+1+2*i])-1,int(inp[end+2+2*i])-1) for i in range(m)]
    windows = list(map(int, inp[end+1+2*m:]))
    assert len(windows) == n*2
    def test(output):
        a = [int(s)-1 for s in output.read_bytes().split()]
        assert sorted(a) == list(range(n))
        pos = [0] * n
        prefix, cost = start, 0
        for k,i in enumerate(a,1):
            assert windows[2*i] <= k <= windows[2*i+1]
            pos[i] = k
            _,size,p,q = jobs[i]
            cost += prefix * int(p) + int(size) * int(q)
            prefix += int(size)
        assert all(pos[x]<pos[y] for x,y in edges) and cost<=B
        G = sum(float(inp[base+x*n+y]) for x,y in zip(a,a[1:]))
        E = sum(float(inp[base+n*n+x*n+y]) for x,y in zip(a,a[1:]))
        return 100*(Q+G)/(Q+100*(n-1))*math.exp(-cost/B-.002*E)
    return test


def run(args):
    cases = sorted(DATA.glob('bench[01]-*.in'))
    if args.cases:
        cases = [c for c in cases if re.fullmatch(args.cases, c.stem)]
    assert len(cases) > 0 and all(c.parent == DATA for c in cases)
    exe = OUT / ('wall.exe' if args.wall else 'mech.exe')
    d = OUT / args.tag
    d.mkdir(exist_ok=False)
    print(args, flush=True)
    with (d/'manifest.txt').open('w') as man:
        print(args, file=man)
        for f in [HERE/'audit.cpp', HERE/'run.py', BASE/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp',
                  OUT/'v5.inc', exe, DATA/'score.exe', *cases]:
            print(digest(f), f.name, file=man)
    with (d/'raw.csv').open('w', newline='') as csvout:
        writer = None
        for idx, case in enumerate(cases):
            start = time.perf_counter()
            count = 0
            check = checker(case)
            for rep in range(args.reps):
                # Per input reverse arm order in the next repetition, rotate across families.
                order = [int(a) for a in args.arms]
                shift = (idx * 3 + idx // 12) % len(order)
                order = order[shift:] + order[:shift]
                if rep % 2:
                    order.reverse()
                armsets = [str(a) for a in order] if args.wall else [''.join(map(str, order))]
                for armset in armsets:
                    begin = time.perf_counter()
                    with case.open('rb') as inp:
                        ret = sp.run([exe, armset, str(rep), str(args.steps), str(args.sec)],
                                     cwd=d, stdin=inp, stdout=sp.PIPE, text=True,
                                     check=True, timeout=150)
                    runtime = time.perf_counter() - begin
                    lines = ret.stdout.splitlines()
                    assert len(lines) == len(armset)
                    for line in lines:
                        result = dict(t.split('=',1) for t in line.split())
                        arm = int(result['arm'])
                        run = f'{case.stem}_{rep}_{arm}'
                        out = d / (run+'.out')
                        out.write_text(result.pop('perm').replace(',', ' ')+'\n')
                        points = check(out)
                        assert abs(points - float(result['points'])) < 1e-7
                        official = ''
                        if args.check == 'all' or (args.check=='sample' and rep==0 and arm==order[0]):
                            official = score(case, out)
                            assert abs(official - points) < 1e-7
                        row = dict(case=case.stem, rep=rep, seq=order.index(arm),
                                   solver_call_s=runtime, official=official, checked=points, **result)
                        if writer is None:
                            writer = csv.DictWriter(csvout, fieldnames=row.keys())
                            writer.writeheader()
                        writer.writerow(row)
                        count += 1
                        csvout.flush()
            print(case.stem, count, 'valid', round(time.perf_counter()-start, 3), 'sec', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', action='store_true')
    parser.add_argument('--wall', action='store_true')
    parser.add_argument('--tag')
    parser.add_argument('--cases')
    parser.add_argument('--arms', default='01234567')
    parser.add_argument('--reps', type=int, default=2)
    parser.add_argument('--check', choices=['all','sample','local'], default='sample')
    parser.add_argument('--steps', type=int, default=32, help='units of 12288 proposals')
    parser.add_argument('--sec', type=float, default=4.2)
    a = parser.parse_args()
    pin()
    if a.build:
        build(a.wall)
    if a.tag:
        assert re.fullmatch(r'[a-z0-9_]+', a.tag)
        run(a)
