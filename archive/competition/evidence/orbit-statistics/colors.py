"""Prepare and aggregate conditional simulations. The C++ process is a counter."""

from collections import defaultdict
from fractions import Fraction as F
from itertools import combinations
from json import loads, dumps
from math import prod, factorial, sqrt, isclose
from pathlib import Path
from subprocess import check_output
import sys

from flows import HERE, TYPES


STATS = TYPES + ['jumps','one','two','short','odd_one','even_one','same_two','unit']
SEED = 202612200839


def word(row):
    colors = [j for j,m in enumerate(row['lengths']) for _ in range(m)]
    p, slot = row['p'], 0
    order = []
    for _ in range(len(p)):
        order.append(slot)
        slot = p[slot]
    assert slot == 0 and sorted(order) == list(range(len(p)))
    return [colors[x] for x in order]


def cut(w, k):
    # Connected components of the interlacing relation of colors on a circle.
    groups = list(range(k))
    for i, j in combinations(range(k), 2):
        if groups[i] == groups[j]:
            continue
        seen = [x for x in w if x == i or x == j]
        if sum(x != y for x,y in zip(seen,seen[1:]+seen[:1])) > 2:
            groups = [groups[i] if c == groups[j] else c for c in groups]
    ids = sorted(set(groups))
    return [ids.index(x) for x in groups]


def design(j, row):
    w, lengths = word(row), row['lengths']
    g = cut(w, len(lengths))
    size = prod(factorial(m-1) for m in lengths)
    draws = 0 if size <= 50000 else 1024 if row['panel']=='REC' else 256
    request = [j, SEED+j, len(w), len(lengths), max(g)+1, draws, *lengths, *g, *w]
    return ' '.join(map(str, request)), size, draws, max(g)+1


def summarize(data):
    result = {}
    for i,key in enumerate(STATS):
        total, squared = 0., 0.
        for row in data:
            n = row['accepted']
            x, xx = row['moments'][i]
            total += x/n
            if row['seed'] is not None:
                squared += max(0., xx/n-(x/n)**2)/(n-1)
        result[key] = [total, sqrt(squared)]
    return dict(pairs=len(data), exact=sum(x['seed'] is None for x in data),
                split=sum(x['components']>1 for x in data), stats=result)


def run(executable, which):
    data = loads((HERE/'orders.json').read_bytes())['pairs']
    outputs = {}
    rows, cases = [], defaultdict(list)
    for j, row in enumerate(data):
        tag = 'REC' if row['panel']=='REC' else row['member']
        if which in ('all',tag):
            outputs[j] = design(j, row)
    inp = '\n'.join(spec[0] for spec in outputs.values())+'\n'
    raw = check_output([str(Path(executable).resolve())], input=inp, text=True).splitlines()
    assert len(raw)==len(outputs)
    for line, (j, (_, size, draws, nc)) in zip(raw, outputs.items(), strict=True):
        key, trials, n, *vals = line.split()
        assert int(key)==j and len(vals)==2*len(STATS)
        moments = [list(map(float, vals[i:i+2])) for i in range(0,len(vals),2)]
        result = dict(row=j, components=nc, accepted=int(n), trials=int(trials),
                      seed=SEED+j if draws else None, moments=moments)
        assert (int(n)==draws if draws else int(trials)==size)
        r = data[j]
        w, m = word(r), r['lengths']
        exact = sum(F(1,m[x]) for x,y in zip(w,w[1:]+w[:1]) if x==y and m[x] % 2)
        assert isclose(moments[11][0]/int(n),float(exact),abs_tol=1e-10)
        tag = 'REC' if r['panel']=='REC' else r['member']
        cases[tag].append(result)
        cases[tag+'_'+r['case']].append(result)
        rows.append(result)
    return dict(summary={k:summarize(v) for k,v in cases.items()}, columns=STATS, runs=rows)


if __name__ == '__main__':
    print(dumps(run(sys.argv[1],sys.argv[2] if len(sys.argv)>2 else 'all'), separators=(',',':')))
