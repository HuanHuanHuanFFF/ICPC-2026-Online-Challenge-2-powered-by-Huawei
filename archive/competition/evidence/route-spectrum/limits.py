"""Exact finite checks, certified bounds for the illustrative n=500 calculations."""
import json
from fractions import Fraction as F
from itertools import combinations, permutations, product
from math import comb, factorial, exp

import laws


def enclose(lo, hi=None, precision=10):
    if hi is None:
        hi = lo
    assert lo <= hi
    s = 10**precision
    return [(lo*s)//1/s, -((-hi*s)//1)/s]


def insertion_maps(n):
    maps = []
    for i, j in product(range(n), repeat=2):
        word = list(range(n))
        word.insert(j, word.pop(i))
        maps.append([word.index(a) for a in range(n)])
    return maps


def sharp_examples(n):
    """Compute the two lags from words and direct one/two-tag transitions."""
    p = [10000]+[1]*(n-1)
    o = [10000, 2, 0]+[1]*(n-3)
    u = [1, -1]+[0]*(n-2)
    w = laws.cost_weight(n, o, p)
    assert w == laws.min_weight(n)
    pairs = list(combinations(range(n), 2))
    d = [[o[i]*p[j]-p[i]*o[j] for j in range(n)] for i in range(n)]
    m2 = 2*(sum(o)+sum(p))+sum(o[i]*p[j] for i, j in permutations(range(n), 2))
    z = {ij: 0 for ij in pairs}
    a = [0]*n
    v_c = v_a = 0
    for word in permutations(range(n)):
        tokens, cost, gain = 1, 0, 0
        for i in word:
            cost += tokens*p[i]+o[i]
            tokens += o[i]
        for x, y in zip(word, word[1:]):
            gain += 50+u[x]-u[y]
        assert 0 < cost <= 10**15 and gain-50*(n-1) == u[word[0]]-u[word[-1]]
        yc, ya = 2*cost-m2, gain-50*(n-1)
        v_c += yc*yc
        v_a += ya*ya
        for x, y in pairs:
            z[x, y] += yc*d[word[x]][word[y]]
        for x in range(n):
            a[x] += ya*u[word[x]]
    assert sum(z.values()) == v_c and a[0]-a[-1] == v_a
    maps = insertion_maps(n)
    g, c = laws.local(n, True)
    pc = {(x, y): (1 if x < y else -1) for x, y in permutations(range(n), 2)}
    pe = [1]+[0]*(n-2)+[-1]
    first = None
    for t in range(1, 17):
        pc = {(x, y): sum(pc[m[x], m[y]] for m in maps) for x, y in pc}
        pe = [sum(pe[m[x]] for m in maps) for x in range(n)]
        path_count = n**(2*t)
        rc = F(sum(z[ij]*pc[ij] for ij in pairs), v_c*path_count)
        ra = F(sum(x*y for x, y in zip(a, pe)), v_a*path_count)
        assert rc == w*g**t+(1-w)*c**t
        assert ra == sum(ww*lam**t for r, lam, ww in laws.endpoint_spectrum(n) if r % 2)
        if ra > rc and first is None:
            first = dict(t=t, fee=str(rc), endpoint=str(ra))
    assert first["t"] == [1, 1, 2, 3, 7, 16][n-3]
    return dict(n=n, words=factorial(n), first_crossing=first)


def finite_chords():
    maxima = [(-1, 0), (-1, 0)]
    small = {}
    for n in range(3, 501):
        vals = tuple(laws.chord(n, j) for j in range(2))
        assert vals == tuple(laws.telescoped_chord(n, j) for j in range(2))
        if n >= 5:
            g, c = laws.local(n, True)
            w = laws.min_weight(n)
            assert w*g+(1-w)*c > max(laws.insert_once(n))
        if n >= 9:
            assert max(vals) < F(n+1, 2*n)
            for j in range(2):
                maxima[j] = max(maxima[j], (vals[j], n))
        if n in (*range(9, 14), 500):
            small[n] = list(map(str, vals))
    return dict(sizes=[3, 500], exact=small,
                max_from_9=[dict(n=n, value=str(v)) for v, n in maxima])


def gap(n, a, t):
    """Counts for the gap conditioned on never selecting any of a marked labels."""
    cap = n-a
    den = n*cap
    up = [(cap-i)*(i+1) for i in range(cap+1)]
    down = [i*(n-i) for i in range(cap+1)]
    hold = [den-up[i]-down[i] for i in range(cap+1)]
    assert min(hold) >= 0
    row = [1]+[0]*cap
    for _ in range(t):
        row = [row[i]*hold[i]+(row[i-1]*up[i-1] if i else 0)
               +(row[i+1]*down[i+1] if i < cap else 0) for i in range(cap+1)]
    assert sum(row) == den**t
    x = F(row[0], den**t)
    assert abs(x-F(n, n+t)) <= t*(F(2, n*(n-a))+F(2, n*n))
    return x, F(row[-1], den**t)


def insertion_band(n, t):
    p, q = gap(n, 1, t)
    u = F(n-1, n)**t
    same, opposite = u*p+(1-u)/n, u*q+(1-u)/n
    x, _ = gap(n, 2, t)
    v = F(n-2, n)**t
    # Last touched card contributes a stationary baseline with a bounded error.
    mid_f = (n-1)*(v*x+(1-v)/n)
    mid_b = (n-1)*(1-v)/n
    err = (1-v)*(1+F(1, n*(n-2)))**t/n
    es, ea, rs, ra = laws.edge_correlations(n, same, opposite, mid_f, mid_b)
    eps_s = 2*err/(n-3)
    eps_a = 2*err/(n-1-F(2, n))
    return [(es, es), (ea, ea), (rs-eps_s, rs+eps_s), (ra-eps_a, ra+eps_a)]


def check_bands():
    for n in range(4, 10):
        trans = insertion_maps(n)
        f = {(x, y): int(y == x+1) for x, y in permutations(range(n), 2)}
        e = [1]+[0]*(n-1)
        for t in range(1, 10):
            f = {(x, y): sum(f[m[x], m[y]] for m in trans) for x, y in f}
            e = [sum(e[m[x]] for m in trans) for x in range(n)]
            den = n**(2*t)
            fwd = F(sum(f[i, i+1] for i in range(n-1)), den)
            bwd = F(sum(f[i+1, i] for i in range(n-1)), den)
            actual = laws.edge_correlations(n, F(e[0], den), F(e[-1], den), fwd, bwd)
            for val, (lo, hi) in zip(actual, insertion_band(n, t)):
                assert lo <= val <= hi
    out = {}
    n = 500
    for t in (125, 500, 1000):
        s = t/n
        bounds = insertion_band(n, t)
        first = laws.insert_once(n)
        g, c = laws.local(n, True)
        w = laws.min_weight(n)
        out[t] = dict(bands=[enclose(a, b) for a, b in bounds],
                      fee_range=enclose(w*g**t+(1-w)*c**t, g**t),
                      AR1=[float(x**t) for x in first],
                      limits=[exp(-s)/(1+s), exp(-2*s)/(1+s)])
        assert first[2]**t < bounds[2][0] and first[3]**t < bounds[3][0]
    return out


def compositions():
    checks = 0
    for n in range(3, 13):
        for k in range(1, n):
            m = n-k
            joint = [[0]*(m+1) for _ in range(m+1)]
            for cuts in combinations(range(1, n), k-1):
                bounds = (0, *cuts, n)
                for begin, end in zip(bounds, bounds[1:]):
                    for i in range(begin, end):
                        joint[i-begin][end-i-1] += 1
            for a, row in enumerate(joint):
                assert sum(row) == k*comb(n-1-a, k-1)
                for r in range(m+1):
                    moment = F(sum(comb(b, r)*nb for b, nb in enumerate(row)), sum(row))
                    assert moment == F(comb(m-a, r), comb(k+r-1, r))
                    checks += 1
            if k > 1:
                for h in range(1, m+1):
                    for j, (lo, hi) in enumerate(laws.tail_bounds(n, k, h)):
                        captured = laws.projection(n, k, h, j == 0)
                        full = laws.block(n, k)[j]
                        assert lo <= 1-captured/full <= hi
    return dict(sizes=[3, 12], moments=checks)


def certified_capture(n, k, h, grad):
    """Floating coefficients are just a witness. Certify both ends by exact residual."""
    a = laws.gram(n, k, h, grad)
    work = [list(map(float, row)) for row in a]
    for i in range(h):
        for j in range(i+1, h):
            ratio = work[j][i]/work[i][i]
            for l in range(i+1, h+1):
                work[j][l] -= ratio*work[i][l]
    x = [0.0]*h
    for i in range(h-1, -1, -1):
        x[i] = (work[i][-1]-sum(x[j]*work[i][j] for j in range(i+1, h)))/work[i][i]
    x = list(map(F, x))
    residual = [row[-1]-sum(c*y for c, y in zip(row, x)) for row in a]
    lb = sum((a[i][-1]+residual[i])*x[i] for i in range(h))
    if grad:
        pmin = F(min(comb(n-h, k-1), comb(n-h, k)), comb(n, k))
        min_eig = pmin*(1-F(2, k*(k+1)))/2
        full = laws.block(n, k)[0]*F(n*n-1, 3)
    else:
        min_eig = (1-F(8, k))*F(n*comb(n-h, k), comb(n, k))
        full = laws.block(n, k)[1]*F((n-1)*(n-2), 6)
    assert min_eig > 0
    ub = lb+sum(e**2 for e in residual)/min_eig
    assert 0 <= lb <= ub <= full and ub-lb < F(1, 10**18)*full
    return enclose(lb/full, ub/full)


def size_500():
    n, k = 500, 20
    g, c, edges = laws.block(n, k)
    w = laws.min_weight(n)
    out = dict(n=n, k=k, min_weight=str(w), fee_channels=list(map(str, (g, c))),
               fee_range=enclose(g, w*g+(1-w)*c), edges=list(map(str, edges)))
    out["relative_to_full_forest"] = {
        h: dict(gradient=certified_capture(n, k, h, True),
                circulation=certified_capture(n, k, h, False),
                limit=1-exp(-h*k/n)) for h in (1, 10, 25, 50, 75)}
    return out


if __name__ == "__main__":
    print(json.dumps(dict(chord=finite_chords(), sharp=[sharp_examples(n) for n in range(3, 9)],
                          insert_500=check_bands(), compositions=compositions(), blocks=size_500()),
                     indent=2))
