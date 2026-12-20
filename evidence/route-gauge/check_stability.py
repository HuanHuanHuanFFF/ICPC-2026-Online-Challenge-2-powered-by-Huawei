"""Exact stability bounds and equality cases. No solver, no external packages."""
from collections import Counter
from dataclasses import replace
from fractions import Fraction as F
from itertools import combinations, permutations
from random import Random

from check_cases import base, check_input, direct, matrix, shift


def condition(k, r, a, b, d, e):
    return d + 2*(k-1)*e + (a - (2-r)*b if k == 1 else r*b)


def inverse(n, W, D):
    values = {p: sum(W[i][j] for i, j in zip(p, p[1:])) +
                 sum(D[i][j] for i, j in combinations(p, 2))
              for p in permutations(range(n))}
    rho = max(values.values()) - min(values.values())
    symmetric = [F(W[i][j]+W[j][i], 2) for i, j in combinations(range(n), 2)]
    assert max(symmetric) - min(symmetric) <= rho
    groups = {}
    for p, value in values.items():
        for i, j in combinations(range(n), 2):
            key = p[i], p[j]
            if key not in groups:
                groups[key] = Counter(), Counter()
            sums, counts = groups[key]
            loc = j-i, (i == 0)+(j == n-1)
            sums[loc] += value - values[p[::-1]]
            counts[loc] += 1
    for (x, y), (sums, counts) in groups.items():
        a, d = F(W[x][y]-W[y][x], 2), D[x][y]
        others = set(range(n)) - {x, y}
        b = F(sum(W[x][z]-W[z][x]-W[y][z]+W[z][y] for z in others), 4*(n-2))
        e = F(sum(D[x][z]-D[y][z] for z in others), 2*(n-2))
        H = {l: F(sums[l], 2*counts[l]) for l in counts}
        assert all(condition(k, r, a, b, d, e) == h for (k, r), h in H.items())
        L, Y, Z = H[1, 1], H[2, 1], H[n-1, 2]
        X = H[2, 0] if n >= 5 else 0
        assert d == ((n-4)*X + 2*Y - Z)/(n-3)
        if n >= 5:
            assert a == L - X + (Z-H[n-3, 0])/2
        else:
            assert a == 2*L - H[1, 0] - 2*Y + Z
        assert abs(d)*2*(n-3) <= (n-1)*rho
        assert abs(a)*2 <= (6 if n == 4 else 3)*rho
    return len(groups)


def sharp(kind, n):
    # All differences below are measured in units of 1/500000.
    if kind == "D":
        a, b, d, e = -(n-1), 0, n-1, -1
        left, right, divisor = (6, 3), (n+5, 1), 3
    elif kind == "skew":
        a, b, d, e = (6, 2, -3, 0) if n == 4 else (3, 1, -1, 0)
        left, right, divisor = (2-d, 1), (2, 1), 1
    else:
        a = b = d = e = 0
        left = right = (2, 1)
        divisor = 1

    def parameters(pair, den):
        p = pair[:1]*2 + pair[1:]*(n-2)
        O = tuple(v//den + u for v, u in zip(p, (2, -2)+(0,)*(n-2)))
        assert min(p) >= 1 and max(p) <= 10000 and min(O) >= 0 and max(O) <= 50000
        assert all(v % den == 0 for v in p)
        P = sum(p)
        bound = P + sum(O) + F(P*P-sum(v*v for v in p), 2*den) + 2*P
        assert bound <= 1000000
        return p, O, bound

    p, o, l = parameters(left, divisor)
    pp, oo, r = parameters(right, 1)

    def coeff(i, j):
        return F(oo[i]*pp[j]-oo[j]*pp[i]-o[i]*p[j]+o[j]*p[i], 4)

    assert (coeff(0, 1), coeff(0, 2), coeff(1, 2), coeff(2, 3)) == (d, e, -e, 0)
    assert max(abs(a), abs(b)) <= 500
    if kind == "sym":
        rho = 1
    else:
        loc = [(1, 0), (1, 1), (n-1, 2)]
        loc += [(k, 1) for k in range(2, n-1)] + [(k, 0) for k in range(2, n-2)]
        rho = 2*max(abs(condition(k, u, a, b, d, e)) for k, u in loc)
        if kind == "D":
            assert abs(d)*2*(n-3) == (n-1)*rho
        else:
            assert abs(a)*2 == (6 if n == 4 else 3)*rho
    if n <= 7:
        def W(i, j):
            if kind == "sym":
                return int({i, j} == {0, 1})
            if i > j:
                return -W(j, i)
            if (i, j) == (0, 1):
                return a
            return b if i == 0 else -b if i == 1 else 0

        x = replace(base(n, 1000), p=p, O=o, B=1000000)
        y = replace(x, p=pp, O=oo, R=shift(x, W))
        check_input(x)
        check_input(y)
        prices = []
        for path in permutations(range(n)):
            old, new = direct(x, path), direct(y, path)
            assert old[2] <= l and new[2] <= r
            prices.append((new[1]-old[1])*500000)
        assert max(prices) - min(prices) == rho
        print(f"n={n} {kind} direct paths={len(prices)} range={rho}")
    return max(l, r)


if __name__ == "__main__":
    assert __debug__
    rng = Random(2291)
    for n in range(4, 8):
        checked = 0
        for _ in range(3):
            W = matrix(n, lambda i, j: rng.randint(-80, 80))
            s = matrix(n, lambda i, j: rng.randint(-80, 80))
            D = matrix(n, lambda i, j: s[i][j]-s[j][i])
            checked += inverse(n, W, D)
        print(f"n={n} recovered ordered pairs={checked}")
    for kind in ("D", "skew", "sym"):
        upper = max(sharp(kind, n) for n in range(4, 501))
        print(f"{kind} compact cases=497 max cost upper bound={upper}/1000000")
