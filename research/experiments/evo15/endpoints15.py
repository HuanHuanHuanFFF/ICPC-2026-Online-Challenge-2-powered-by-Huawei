"""Compare native EvoX outputs on the same cases. Never execute candidate code."""
import argparse
import collections
import csv
import hashlib
import json
import math
from pathlib import Path
from statistics import mean


def movement(a, b):
    """Broken directed edges, pair inversions, and replaced prefix members."""
    n = len(a)
    if n < 2:
        return 0, 0, 0
    pos = {value: i for i, value in enumerate(a)}
    idx = [pos[x] for x in b]
    edges = sum(y != x+1 for x,y in zip(idx, idx[1:])) / (n-1)
    pairs = sum(x > y for i,x in enumerate(idx) for y in idx[i+1:]) / math.comb(n,2)
    # A task displaced to the left by k enters k new prefixes. The reversed order
    # maximizes their total number at floor(n^2 / 4), across all prefix lengths.
    prefix = sum(max(0, x-i) for i,x in enumerate(idx)) / (n*n//4)
    return edges, pairs, prefix


def components(case, orders):
    data = iter(case.read_bytes().split())
    n, initial, budget = [int(next(data)) for _ in range(3)]
    jobs = [(float(next(data)), int(next(data)), int(next(data)), int(next(data))) for _ in range(n)]
    q = math.fsum(x[0] for x in jobs)
    matrices = [[next(data) for _ in range(n*n)] for _ in range(2)]
    arcs = [(int(next(data))-1,int(next(data))-1) for _ in range(int(next(data)))]
    windows = [(int(next(data)),int(next(data))) for _ in range(n)]
    if next(data,None) is not None:
        raise ValueError(case.name)
    for score, order in orders:
        seq = [i-1 for i in order]
        if sorted(seq) != list(range(n)):
            raise ValueError('permutation ' + case.name)
        pos = [0]*n
        size, cost = initial, 0
        for t, i in enumerate(seq,1):
            if not windows[i][0] <= t <= windows[i][1]:
                raise ValueError('window ' + case.name)
            pos[i] = t
            _, out, pin, pout = jobs[i]
            cost += size*pin + out*pout
            size += out
        if cost > budget or any(pos[x] >= pos[y] for x,y in arcs):
            raise ValueError('constraints ' + case.name)
        gain, risk = (math.fsum(float(mat[n*x+y]) for x,y in zip(seq,seq[1:])) for mat in matrices)
        u = q + 100*(n-1)
        quality = (q+gain)/u if u else 1.
        observed = 100*quality*math.exp(-cost/budget-.002*risk)
        if abs(observed-score)>1e-7:
            raise ValueError('score ' + case.name)
        yield quality, cost/budget, .002*risk


def compare(case, base, trial):
    a, x, first = base
    b, y, second = trial
    row = dict(case=case.name, base=x, trial=y, delta=y-x, base_status=a, trial_status=b,
               quality=None, cost=None, risk=None, edges=None, pairs=None, prefix=None)
    if a != 'valid' or b != 'valid':
        if (a != 'valid' and x) or (b != 'valid' and y):
            raise ValueError('nonzero failed score')
        return row
    (q,c,r), (t,d,s) = components(case, [(x, first), (y, second)])
    row['edges'], row['pairs'], row['prefix'] = movement(first, second)
    if min(q,t) == 0:
        # With a zero quality factor, log ratios are undefined. The continuous
        # limit assigns the entire change to quality.
        row.update(quality=y-x,cost=0.,risk=0.)
        return row
    log_gain = math.log(t/q)
    z = log_gain + c-d + r-s
    factor = x * math.expm1(z)/z if z else x
    row.update(quality=factor*log_gain, cost=factor*(c-d), risk=factor*(r-s))
    if abs(row['quality']+row['cost']+row['risk']-row['delta'])>1e-7:
        raise ValueError('accounting ' + case.name)
    return row


def summary(rows):
    groups = collections.defaultdict(list)
    for row in rows:
        groups[row['case']].append(row)
    if not groups:
        raise ValueError('no runs')
    delta = {k:mean(r['delta'] for r in g) for k,g in groups.items()}
    total = math.fsum(delta.values())
    wins = sum(x>1e-8 for x in delta.values())
    losses = sum(x < -1e-8 for x in delta.values())
    return dict(cases=len(groups), runs=len(rows), total=total, wins=wins, losses=losses,
                ties=len(groups)-wins-losses, worst=min(delta.values()), best=max(delta.values()),
                worst_case=min(delta,key=delta.get), best_case=max(delta,key=delta.get),
                without_best=total-max(delta.values()),
                base_failures=sum(r['base_status']!='valid' for r in rows),
                trial_failures=sum(r['trial_status']!='valid' for r in rows))


def native(folder,budget):
    report = json.loads((folder/'report.json').read_bytes())
    if hashlib.sha256((folder/'candidate.cpp').read_bytes()).hexdigest()!=report['sha256']:
        raise ValueError('source digest mismatch')
    files, results = {}, {}
    for r in report['runs']:
        if r['budget']!=budget:
            continue
        name = r['case']
        if name not in files:
            files[name] = len(files)
        rep = r['repeat']
        path = folder/f'{budget}-{files[name]}-{rep}.out'
        order = list(map(int,path.read_bytes().split())) if r['status']=='valid' else []
        if (name,rep) in results:
            raise ValueError('ambiguous case')
        results[name,rep] = r['status'], r['points'], order
    return results


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('cases',type=Path)
    p.add_argument('base',type=Path)
    p.add_argument('trial',type=Path)
    p.add_argument('csv',type=Path)
    p.add_argument('--budget',default='full',choices=['full','short'])
    args = p.parse_args()
    a,b = [native(path,args.budget) for path in (args.base,args.trial)]
    if a.keys() != b.keys():
        raise ValueError('different case or repeat lists')
    rows = [compare(args.cases/name,a[name,rep],b[name,rep]) | dict(repeat=rep) for name,rep in a]
    print(json.dumps(summary(rows),indent=2))
    with args.csv.open('x',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(rows)


if __name__ == '__main__':
    main()
