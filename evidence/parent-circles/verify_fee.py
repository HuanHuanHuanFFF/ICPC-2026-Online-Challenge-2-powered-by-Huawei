"""Integer and ordinal checks for the given chord rewiring, with no search objective."""
from collections import Counter
from itertools import permutations, combinations
import json

from circles import groups, succ


def rank(matrix):
    pivots = {}
    for row in matrix:
        v = list(row)
        for j in range(len(v)):
            if not v[j]:
                continue
            if j not in pivots:
                pivots[j] = v
                break
            u = pivots[j]
            v = [a*u[j] - b*v[j] for a, b in zip(v, u)]
    return len(pivots)


def multiply(a, b):
    cols = list(zip(*b))
    return [[sum(x*y for x,y in zip(v,w)) for w in cols] for v in a]


def square(r):
    return [[int(i == j) for j in range(r)] for i in range(r)]


def minus(a, b):
    return [[x-y for x,y in zip(v,w)] for v,w in zip(a,b)]


def expand(parts, n):
    copies = {i: [i] for i in range(n+1)}
    marker = 0
    chords, ids = [], []
    for i, g in enumerate(parts):
        for tail in g[2:]:
            marker -= 1
            copies[g[0]].append(marker)
        for z, x in zip(copies[g[0]], g[1:], strict=True):
            chords.append((z,x))
            ids.append(i)
    row = [v for cluster in copies.values() for v in cluster]
    edges = [tuple(sorted(e, key=row.index)) for e in chords]
    return row, edges, ids


def switched(row, edges):
    p = dict(zip(row, row[1:] + row[:1]))
    for a,b in edges:
        p[a], p[b] = p[b], p[a]
    loops, seen = [], set()
    for v in row:
        cycle = []
        while v not in seen:
            cycle.append(v)
            seen.add(v)
            v = p[v]
        if cycle:
            loops.append(cycle)
    return loops


def directed(row, edges):
    pos = {v: i for i,v in enumerate(row)}
    def inside(a, b, x):
        return int(0 < (pos[x]-pos[a])%len(row) < (pos[b]-pos[a])%len(row))
    return [[inside(a,b,x)-inside(a,b,y) for x,y in edges] for a,b in edges]


def profile(row, edges):
    loops = switched(row, edges)
    k = directed(row, edges)
    assert rank(k) == len(edges)+1-len(loops)
    if len(loops) == 1:
        ki = directed(loops[0], edges)
        assert multiply(k, ki) == square(len(edges))
        return loops[0], k, ki
    basis = []
    for loop in loops[1:]:
        v = [int(b in loop)-int(a in loop) for a,b in edges]
        assert all(sum(x*y for x,y in zip(r,v)) == 0 for r in k)
        basis.append(v)
    assert rank(basis) == len(basis)
    return None, None, None


def check(other, stats):
    n = len(other)
    word = tuple(range(1, n+1))
    old, new = succ(word), succ(other)
    parts = groups(old, new)
    row, edges, ids = expand(parts, n)
    if n <= 5:
        for j in range(len(edges)+1):
            for subset in combinations(edges, j):
                profile(row, subset)
                stats["all_subsets_tasks_le_5"] += 1
    O = {v: (7*v*v+3*v+n) % 17 for v in word}
    P = {v: 1+(11*v+2*n)%13 for v in word}
    Q = {v: 1+v%4 for v in word}
    def judge(s):
        assert sorted(s) == list(word)
        pos, fed = {}, {}
        cost, tokens = 0, 3
        for j, v in enumerate(s):
            pos[v] = j+1
            fed[v] = tokens
            cost += tokens*P[v] + O[v]*Q[v]
            tokens += O[v]
        return pos, fed, cost
    before, inputs, base_cost = judge(word)
    endpos, _, end_cost = judge(other)
    budget = max(base_cost, end_cost)
    dag = [(u, v) for u in word for v in word if u<v and endpos[u] < endpos[v]]
    def conditions(pos, cost):
        return (all(pos[u] < pos[v] for u,v in dag),
                all(min(v, endpos[v]) <= pos[v] <= max(v, endpos[v]) for v in word),
                cost <= budget)
    delta = {}
    all_k = directed(row, edges)
    for mask in range(1 << len(parts)):
        chosen = [e for e, i in zip(edges, ids) if mask >> i & 1]
        route, k, ki = profile(row, chosen)
        if route is None:
            stats["multiple"] += 1
            continue
        stats["single"] += 1
        s = [x for x in route if x>0]
        expected = old.copy()
        for i, g in enumerate(parts):
            if mask >> i & 1:
                for v in g:
                    expected[v] = new[v]
        assert succ(tuple(s)) == expected
        pos, fed, cost = judge(s)
        indicator = [[int(row.index(a) < row.index(v) <= row.index(b)) for v in word] for a,b in chosen]
        assert rank(indicator) == len(chosen)
        left = list(zip(*indicator))
        diff = (multiply(multiply(left, ki), indicator) if chosen else [[0]*n for _ in word])
        exact = [[int(pos[u]<pos[v]) - int(u<v) for v in word] for u in word]
        assert diff == exact
        delta[mask] = diff
        calc_pos = {v: before[v]+sum(r[v-1] for r in diff) for v in word}
        calc_in = {v: inputs[v]+sum(O[u]*diff[u-1][v-1] for u in word) for v in word}
        calc_cost = base_cost+sum(O[u]*P[v]*diff[u-1][v-1] for u in word for v in word)
        assert (calc_pos, calc_in, calc_cost) == (pos, fed, cost)
        assert conditions(calc_pos, calc_cost) == conditions(pos, cost)
        if 0 < mask < (1 << len(parts))-1:
            for name, ok in zip(("dag", "windows", "budget"), conditions(pos, cost)):
                if not ok:
                    stats["proper_violates_"+name] += 1
    for (u, du), (v, dv) in combinations(delta.items(), 2):
        assert rank(minus(du, dv)) == sum((u^v) >> k & 1 for k in ids)
        stats["pairs"] += 1
        if u and v and not (u & v) and (u|v) in delta:
            cross = [[all_k[i][j] for j, k in enumerate(ids) if v >> k & 1]
                     for i,l in enumerate(ids) if u >> l & 1]
            h = rank(cross)
            assert rank(minus(minus(delta[u|v], du), dv)) == 2*h
            stats["mixed"] += 1
            stats["mixed_nonzero"] += h > 0


def run():
    all_stats = Counter()
    sizes = []
    for n in range(1, 8):
        stats = Counter()
        for q in permutations(range(1, n+1)):
            check(q, stats)
            stats["parent_pairs"] += 1
        all_stats.update(stats)
        sizes.append(dict(tasks=n, **stats))
    return dict(totals=all_stats, sizes=sizes)


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
