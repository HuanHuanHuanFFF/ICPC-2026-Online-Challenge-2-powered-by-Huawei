"""Finite checks for product antichain inequalities on nested triangular groups."""
import json
from collections import Counter
from itertools import combinations, product
from math import comb


def times(f, g):
    z = [0] * (len(f) + len(g) - 1)
    for i, a in enumerate(f):
        for j, b in enumerate(g):
            z[i+j] += a*b
    return z


def power(f, n):
    ans = [1]
    for _ in range(n):
        ans = times(ans, f)
    return ans


def orders():
    cube = list(range(8))
    even = [v for v in cube if v.bit_count() % 2 == 0]
    edges = [(v, v ^ (1 << i)) for v in even for i in range(3)]
    possible = Counter()
    for mask in range(4096):
        arcs = [(x, y) if mask >> i & 1 else (y, x) for i, (x, y) in enumerate(edges)]
        done = set()
        for _ in cube:
            done.update(v for v in cube if all(source in done or target != v for source, target in arcs))
        if len(done) < 8:
            continue
        signs = set()
        for part in range(1, 255):
            if all(part >> x & 1 or not part >> y & 1 for x, y in arcs):
                imbalance = sum(1 if i in even else -1 for i in cube if part >> i & 1)
                if imbalance:
                    signs.add(imbalance > 0)
        if len(signs) < 2:
            continue
        paths = {frozenset((x, y, z)) for x, y in arcs for mid, z in arcs if mid == y}
        two = any(a.isdisjoint(b) for a, b in combinations(paths, 2))
        face = False
        for i in range(3):
            side = [{mask >> k & 1 for k, (x, y) in enumerate(edges)
                     if x >> i & 1 == s and y >> i & 1 == s} for s in (0, 1)]
            face |= all(len(c) == 2 for c in side)
        apex = any(all((x in (u, v)) == bool((mask >> k & 1) ^ invert)
                       for k, (u, v) in enumerate(edges)) for x in cube for invert in (0, 1))
        assert face == two != apex
        possible["two_paths" if two else "apex"] += 1
    assert possible == dict(two_paths=1148, apex=16)
    return possible


def cover_bound(n_apex, n_normal, n_missing):
    f = [1]
    methods = ([3, 2, 2, 1], [3, 3, 1, 1], [2, 2, 2, 1])
    for n, lengths in zip((n_apex, n_normal, n_missing), methods):
        weight = [0] * 5
        for length in lengths:
            for k in range(length):
                weight[3-length+2*k] += 1
        f = times(f, power(weight, n))
    return f[len(f)//2] + f[len(f)//2+1]


def apex_bound(a, b):
    q = [1, 3, 3]
    total = 0
    for i, j in product(range(a+1), range(b+1)):
        ranks = times(power(q, i), power(q[::-1], j))
        total += comb(a, i) * comb(b, j) * max(ranks)
    return total


def main():
    rows = []
    for n in range(1, 11):
        covers = [cover_bound(a, b, n-a-b) for a in range(n+1) for b in range(n+1-a)]
        assert max(covers) == cover_bound(n, 0, 0)
        rows.append(dict(groups=n, apex_splits=[apex_bound(n-j, j) for j in range(n+1)],
                         chain_upper=max(covers), mixed_chain_upper=max(covers[:-1]),
                         independent=4**n*comb(n, n//2), matching=2**n*comb(2*n, n)))
    assert rows[1]["apex_splits"] == [25, 26, 25]
    assert rows[2]["apex_splits"] == [172, 171, 171, 172]
    assert rows[2]["mixed_chain_upper"] == 168
    assert rows[3]["mixed_chain_upper"] == 1200
    print(json.dumps(dict(orientations=orders(), bounds=rows), sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
