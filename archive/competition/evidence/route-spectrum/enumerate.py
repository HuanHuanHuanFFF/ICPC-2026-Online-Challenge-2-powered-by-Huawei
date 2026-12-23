"""Finite independent oracle. Only standard Python, no input files, no search solver."""
import json
from collections import defaultdict
from fractions import Fraction as F
from itertools import combinations, permutations, product
from math import comb, factorial

import laws


def fixture(n):
    o = [1, 0, 8, 3, 2, 5][:n]
    p = [1, 7, 4, 6, 3, 8][:n]
    q = [2+i for i in range(n)]
    u = [2*i+1-n for i in range(n)]
    v = [1, -1]+[0]*(n-2)
    cycle = {(0, 1), (1, 2), (2, 0)}
    square = {(0, 1): 1, (1, 2): -1, (2, 3): 1, (0, 3): -1} if n > 3 else {}
    edges = {}
    for x, y in permutations(range(n), 2):
        es = u[x]+u[y]
        ea = v[x]-v[y]
        rs = square.get(tuple(sorted((x, y))), 0)
        ra = int((x, y) in cycle)-int((y, x) in cycle)
        gain = 50+es+ea+5*rs+7*ra
        risk_milli = 500+3*es-2*ea-30*rs+20*ra
        assert 0 <= gain <= 100 and 0 <= risk_milli <= 1000
        edges[x, y] = es, ea, rs, ra, gain-50, risk_milli-500
    return o, p, q, edges


def columns(n, words):
    o, p, q, edges = fixture(n)
    m2 = 2*(9*sum(p)+sum(x*y for x, y in zip(o, q))) + sum(
        o[i]*p[j] for i, j in permutations(range(n), 2))
    div = [oi*sum(p)-pi*sum(o) for oi, pi in zip(o, p)]
    raw = []
    costs = []
    for w in words:
        assert sorted(w) == list(range(n))
        tokens, cost = 9, 0
        for j, i in enumerate(w):
            assert 1 <= j+1 <= n
            cost += tokens*p[i]+o[i]*q[i]
            tokens += o[i]
        assert cost <= 10000
        costs.append(cost)
        y = n*(2*cost-m2)
        assert y == n*sum(o[a]*p[b]-o[b]*p[a] for a, b in combinations(w, 2))
        gradient = sum((n-1-2*j)*div[i] for j, i in enumerate(w))
        scores = list(map(sum, zip(*(edges[e] for e in zip(w, w[1:])))))
        assert scores[0] == -(2*w[0]+1-n)-(2*w[-1]+1-n)
        raw.append((y, gradient, y-gradient, *scores))
    z = list(map(list, zip(*raw)))
    assert all(sum(v) == 0 for v in z)
    assert all(dot(z[i], z[j]) == 0 for i, j in combinations(range(1, 7), 2)
               if (i, j) not in ((1, 4), (2, 6)))
    assert F(dot(z[1], z[1]), dot(z[0], z[0])) == laws.cost_weight(n, o, p)
    return z, [min(costs), max(costs)]


def dot(u, v):
    return sum(x*y for x, y in zip(u, v))


def weighted(v, u, w):
    return w*v+(1-w)*u


def local_rows(n, words, ids, insert):
    out = []
    for w in words:
        row = []
        for i, j in product(range(n), repeat=2) if insert else combinations(range(n), 2):
            q = list(w)
            if insert:
                q.insert(j, q.pop(i))
            else:
                q[i], q[j] = q[j], q[i]
            row.append(ids[tuple(q)])
        out.append(row)
    return out


def check_local(n, words, ids, z, insert, steps):
    rows = local_rows(n, words, ids, insert)
    weights = F(dot(z[1], z[1]), dot(z[0], z[0]))
    g, c = laws.local(n, insert)
    out, prev = [], z
    for t in range(1, steps+1):
        paths = len(rows[0])**t
        prev = [[sum(v[i] for i in row) for row in rows] for v in prev]
        rho = [F(dot(v, u), paths*dot(v, v)) if dot(v, v) else None
               for v, u in zip(z, prev)]
        assert rho[0] == weighted(g**t, c**t, weights)
        for j, lam in [(1, g), (2, c)]:
            assert all(a*lam**t*paths == b for a, b in zip(z[j], prev[j]))
        if insert:
            for odd in range(2):
                assert rho[3+odd] == sum(w*lam**t for r, lam, w in
                                         laws.endpoint_spectrum(n) if r % 2 == odd)
            if t == 1:
                assert tuple(rho[3:7]) == laws.insert_once(n)
                assert n < 5 or all(rho[0] > r for r in rho[3:])
        else:
            for j, lam in [(3, g), (4, g), (5, 1-F(4, n)), (6, c)]:
                assert all(a*lam**t*paths == b for a, b in zip(z[j], prev[j]))
            assert n < 5 or rho[0] > rho[5] > rho[6]
        # Mixed directed gain and risk must follow the variance-weighted law.
        for j, coef in [(7, (1, 1, 5, 7)), (8, (3, -2, -30, 20))]:
            assert rho[j] == sum(b*b*(rho[i] or 0)*dot(z[i], z[i])
                                  for i, b in enumerate(coef, 3))/dot(z[j], z[j])
        out.append([str(v) if v is not None else None for v in rho])
    return out


def forests(n, k, words):
    groups = defaultdict(list)
    for cuts in combinations(range(1, n), k-1):
        boundaries = (0, *cuts, n)
        for i, w in enumerate(words):
            pieces = tuple(sorted(w[a:b] for a, b in zip(boundaries, boundaries[1:])))
            groups[pieces].append(i)
    assert all(len(ids) == factorial(k) for ids in groups.values())
    assert len(groups)*factorial(k) == len(words)*comb(n-1, k-1)
    return groups


def direct_regression(n, k, groups, y):
    """Full directed feature design without the two-channel reduction, exact Bareiss."""
    p = n*(n-1)
    m = n-k
    idx = {ij: i for i, ij in enumerate(permutations(range(n), 2))}
    last = 1+p*m  # 0 is the intercept
    a = [[0]*(last+1) for _ in range(last+1)]
    for components, ids in groups.items():
        cols = [0]
        for piece in components:
            for i, j in combinations(range(len(piece)), 2):
                cols.append(1+(j-i-1)*p+idx[piece[i], piece[j]])
        for i in cols:
            for j in cols:
                a[i][j] += len(ids)
            a[i][last] += sum(y[t] for t in ids)
        a[last][last] += sum(y[t]**2 for t in ids)
    base = a[last][last]
    prev = 1
    out = []
    for i in range(last):
        v = a[i][i]
        if v:
            for j in range(i+1, last+1):
                b = a[i][j]
                for l in range(j, last+1):
                    cell = v*a[j][l]-b*a[i][l]
                    a[j][l], rem = divmod(cell, prev)
                    assert not rem
            prev = v
        else:
            assert not any(a[i][i:])
        if i and not i % p:
            out.append(1-F(a[last][last], prev*base))
    return out


def check_block(n, k, words, z):
    groups = forests(n, k, words)
    count = comb(n-1, k-1)
    paths = count*factorial(k)
    g, c, edges = laws.block(n, k)
    w = F(dot(z[1], z[1]), dot(z[0], z[0]))
    sums = [[0]*len(words) for _ in z]
    join = [[0]*n for _ in range(n)]
    for pieces, ids in groups.items():
        # Regenerate every word in this conditional population in a different way.
        assert {words[i] for i in ids} == {
            tuple(x for piece in order for x in piece) for order in permutations(pieces)}
        if 0 in ids:
            for i in ids:
                for a, b in zip(words[i], words[i][1:]):
                    join[a][b] += 1
        for s, v in zip(sums, z):
            total = sum(v[i] for i in ids)
            for i in ids:
                s[i] += total
    for x, y in permutations(range(n), 2):
        assert F(join[x][y], paths) == laws.block_price(n, k, x, y)
    o, p, _, a = fixture(n)
    gap_price = [factorial(k)*comb(n-1-d, k-1) for d in range(n)]
    for t, word in enumerate(words):
        expected = n*sum(gap_price[j-i]*(o[word[i]]*p[word[j]]-o[word[j]]*p[word[i]])
                         for i, j in combinations(range(n), 2))
        assert sums[0][t] == expected
        for c_id in [4, 5]:
            assert sums[3+c_id][t] == sum(join[x][y]*a[word[x], word[y]][c_id]
                                          for x, y in permutations(range(n), 2))
    correlations = [F(dot(s, v), paths*dot(v, v)) if dot(v, v) else None
                    for s, v in zip(sums, z)]
    assert correlations[:7] == [weighted(g, c, w), g, c, *edges]
    for j, coef in [(7, (1, 1, 5, 7)), (8, (3, -2, -30, 20))]:
        assert correlations[j] == sum(b*b*(edges[r] or 0)*dot(z[r+3], z[r+3])
                                       for r, b in enumerate(coef))/dot(z[j], z[j])
    if n >= 4 and 1 < k < n:
        assert edges[3] > edges[2] >= F(n-k, n-1) > correlations[0]
    direct = direct_regression(n, k, groups, z[0]) if n <= 5 else []
    gains = []
    for h in range(1, n-k+1):
        gg, cc = (laws.projection(n, k, h, grad) for grad in (True, False))
        val = weighted(gg, cc, w)
        if h == 1:
            assert (gg, cc) == laws.one_edge(n, k)
        if h == n-k:
            assert (gg, cc) == (g, c)
        if k > 1:
            bg, bc = laws.tail_bounds(n, k, h)
            assert bg[0] <= 1-gg/g <= bg[1] and bc[0] <= 1-cc/c <= bc[1]
        if direct:
            assert direct[h-1] == val
        gains.append(str(val))
    return dict(k=k, forests=len(groups), pairs=len(words)*paths,
                rho=[str(x) if x is not None else None for x in correlations],
                radius=gains, full_directed_regression=bool(direct))


def main():
    results = {"columns": ["fee", "fee_gradient", "fee_circulation", "endpoint_even",
                           "endpoint_odd", "symmetric_residual", "skew_residual", "gain", "risk"]}
    for n in range(3, 7):
        words = list(permutations(range(n)))
        ids = {v: i for i, v in enumerate(words)}
        z, bounds = columns(n, words)
        row = dict(words=len(words), cost_min_max=bounds)
        row["transposition"] = check_local(n, words, ids, z, False, 3)
        row["insertion"] = check_local(n, words, ids, z, True, 5)
        row["block"] = [check_block(n, k, words, z) for k in range(1, n+1)]
        results[str(n)] = row
    print(json.dumps(results, indent=2))


if __name__ == "__main__":
    main()
