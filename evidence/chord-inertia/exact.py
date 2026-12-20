"""Small exact linear algebra for the checks. No third-party packages."""
from fractions import Fraction
from math import lcm


def zero(n):
    return [[0] * n for _ in range(n)]


def rank(rows):
    if not rows:
        return 0
    a = [row[:] for row in rows]
    h = 0
    for j in range(len(a[0])):
        k = next((i for i in range(h, len(a)) if a[i][j]), None)
        if k is None:
            continue
        a[h], a[k] = a[k], a[h]
        for i in range(h + 1, len(a)):
            q = a[i][j]
            if q:
                a[i] = [a[h][j] * u - q * v for u, v in zip(a[i], a[h])]
        h += 1
    return h


def inertia(rows):
    """Congruence elimination. Multiplication by a positive scalar is harmless."""
    multiple = lcm(*(x.denominator for row in rows for x in row))
    a = [[int(x * multiple) for x in row] for row in rows]
    pos = neg = 0
    while a:
        n = len(a)
        k = next((i for i in range(n) if a[i][i]), None)
        if k is None:
            pair = next(((i, j) for i in range(n) for j in range(i) if a[i][j]), None)
            if pair is None:
                break
            k, j = pair
            for i in range(n):
                a[k][i] += a[j][i]
            for i in range(n):
                a[i][k] += a[i][j]
        p = a[k][k]
        pos += p > 0
        neg += p < 0
        s = 1 if p > 0 else -1
        rest = [j for j in range(n) if j != k]
        a = [[s * (p * a[i][j] - a[i][k] * a[k][j]) for j in rest] for i in rest]
    return pos, neg, len(a)


def det_inverse(rows):
    """Gauss-Jordan with rational entries. Return determinant and inverse."""
    n = len(rows)
    a = [[Fraction(x) for x in row] + [Fraction(i == j) for j in range(n)]
         for i, row in enumerate(rows)]
    det = 1
    for j in range(n):
        k = next((i for i in range(j, n) if a[i][j]), None)
        if k is None:
            return 0, None
        if k != j:
            a[k], a[j] = a[j], a[k]
            det = -det
        pivot = a[j][j]
        det *= pivot
        a[j] = [x / pivot for x in a[j]]
        for i in range(n):
            q = a[i][j]
            if i != j and q:
                a[i] = [x - q * y for x, y in zip(a[i], a[j])]
    return det, [row[n:] for row in a]
