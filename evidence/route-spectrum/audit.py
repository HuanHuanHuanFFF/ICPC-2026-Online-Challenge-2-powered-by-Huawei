"""Extra finite checks. Use a two-card chain, no representation-theoretic eigenvalues."""
from itertools import permutations
from fractions import Fraction as F
import json

import laws
from enumerate import columns, direct_regression, forests
from limits import insertion_maps


def psd_rank(a):
    last = 1
    size = len(a)
    assert all(a[i][j] == a[j][i] for i in range(size) for j in range(i))
    rank = 0
    for i in range(size):
        p = a[i][i]
        assert p >= 0
        if not p:
            assert not any(a[i][i:])
            continue
        rank += 1
        for j in range(i+1, size):
            for k in range(j, size):
                value = p*a[j][k]-a[i][j]*a[i][k]
                a[j][k], r = divmod(value, last)
                assert r == 0
        last = p
    return rank


def pair_bound(n):
    pairs = list(permutations(range(n), 2))
    order = {ij: i for i, ij in enumerate(pairs)}
    routes = insertion_maps(n)
    trans = [[order[m[x], m[y]] for m in routes] for x, y in pairs]
    # Project all elementary coordinates onto the zero-row, zero-column subspace.
    # Scale by an integer to make the entire semidefiniteness check exact.
    rows = []
    d = 2*n*(n-1)*(n-2)
    for i, j in pairs:
        u = [((int(x == i)+int(x == j))*n-2)*(n-1) for x in range(n)]
        v = [(int(x == i)-int(x == j))*(n-1)*(n-2) for x in range(n)]
        row = [d*int((x, y) == (i, j))-2*(n-2)-u[x]-u[y]-v[x]+v[y] for x, y in pairs]
        for x in range(n):
            assert not sum(row[order[x, y]] for y in range(n) if y != x)
            assert not sum(row[order[y, x]] for y in range(n) if y != x)
        rows.append(row)
    cap = n*n-2*n-2
    image = [[cap*x-sum(row[j] for j in destinations)
              for x, destinations in zip(row, trans)] for row in rows]
    gram = [[sum(x*y for x, y in zip(left, right)) for right in image] for left in rows]
    rank = psd_rank(gram)
    assert rank == n*(n-3)
    return dict(n=n, dimension=n*n-3*n+1, psd_rank=rank,
                top_eigenvalue=str(F(cap, n*n)))


def regression_check(n):
    words = list(permutations(range(n)))
    z = columns(n, words)[0]
    totals = []
    for k in range(1, n):
        groups = forests(n, k, words)
        values = []
        for grad, target in [(True, z[1]), (False, z[2])]:
            direct = direct_regression(n, k, groups, target)
            assert direct == [laws.projection(n, k, h, grad) for h in range(1, n-k+1)]
            values.append(list(map(str, direct)))
        totals.append(dict(k=k, gradient=values[0], circulation=values[1]))
    return dict(n=n, fits=totals)


if __name__ == "__main__":
    print(json.dumps(dict(residual=[pair_bound(n) for n in range(3, 10)],
                          independent_targets=[regression_check(n) for n in range(3, 6)]),
                     indent=2))
