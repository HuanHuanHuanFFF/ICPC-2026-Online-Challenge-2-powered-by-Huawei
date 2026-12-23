"""Exact two-end conditioning. Integrate powers of u=1-x and v=-x."""

from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from itertools import combinations
from math import factorial


@lru_cache(maxsize=1024)
def coefficients(shape):
    # Product of (1 - z^j) without the alternating sign in v.
    if not shape:
        return ((0, 1),)
    c = dict(coefficients(shape[:-1]))
    for i, v in coefficients(shape[:-1]):
        c[i + shape[-1]] = c.get(i + shape[-1], 0) - v
    return tuple((i, v) for i, v in c.items() if v)


@lru_cache(maxsize=256)
def kernel(n):
    return tuple((-1)**i * factorial(i) * factorial(n - i) for i in range(n + 1))


def weight(rest, n, offset):
    w = kernel(n)
    return sum(c * w[j + offset] for j, c in coefficients(rest))


def beta(shape):
    """Return (n+1)! p(shape) as a signed beta sum."""
    return weight(shape, sum(shape), 0)


def endpoint(shape):
    return F(beta(shape), factorial(sum(shape)+1))


def kind(m, d):
    assert 0 < d < m-1
    return 'tri' if m == 3 else 'unit' if d in (1, m-2) else 'other'


def same(m, rest, n):
    """One orbit, split by displacement. Return unnormalized integer masses."""
    one, two = Counter(), Counter()
    a = [weight(rest, n - 1, j) for j in range(m)]
    b = [weight(rest, n - 2, j) for j in range(m-1)]
    chain = [(i+1)//2 if i % 2 else (-i//2) % m for i in range(m)]
    for x in chain:
        d = (2*x - 1) % m
        if d not in (0, m-1):
            one[kind(m, d)] += a[0] - a[d] - a[m-1-d] + a[m-1]
    for t in range(2, m):
        if t % 2 == 0:
            count = b[0] - b[m-2]
        else:
            j = (t-1)//2
            l = m - 2 - 2*j
            count = b[0] - 2*b[j] + b[2*j] - b[l] + 2*b[l+j] - b[l+2*j]
        assert count >= 0
        if not count:
            continue
        for x, y in zip(chain, chain[t:]):
            two[kind(m, (x + y - 1) % m)] += count
    return one, two


def cross(shape, n):
    """Sum all different-orbit terms with the closed identity in the note."""
    total, even = 0, [j for j in shape if j % 2 == 0]
    for i, j in combinations(range(len(shape)), 2):
        rest = shape[:i] + shape[i+1:j] + shape[j+1:]
        total += 2 * shape[i] * shape[j] * weight(rest, n-2, 0)
    if even:
        assert len(even) >= 2
        m, l = even[:2]
        rest = list(shape)
        rest.remove(m)
        rest.remove(l)
        # (u^m-v^m)/(u+v) for even m has alternating coefficients in u,v.
        correction = sum((-1)**i * min(i+1, m, l, m+l-1-i) * weight(tuple(rest), n-2, i)
                         for i in range(m+l-1))
        total -= len(even)*(len(even)-1) * correction
    return F(total, factorial(n-1)) - len(shape)*(len(shape)-1) * endpoint(shape)


@lru_cache(maxsize=512)
def expected(shape):
    n, p = sum(shape), endpoint(shape)
    assert p > 0 and n >= 3
    one, two = Counter(), Counter()
    for i, m in enumerate(shape):
        a, b = same(m, shape[:i] + shape[i+1:], n)
        one.update(a)
        two.update(b)
    two['cross'] = cross(shape, n) * factorial(n-1)
    one = {k: v / (factorial(n) * (n-1) * p) for k, v in one.items()}
    two = {k: v / (factorial(n-1) * (n-1) * (n-2) * p) for k, v in two.items()}
    assert all(x >= 0 for x in (*one.values(), *two.values()))
    assert sum(one.values()) == 2 * (n-len(shape)+1 - 1/p) / (n-1)
    return {'one_'+k: v for k, v in one.items()} | {'two_'+k: v for k, v in two.items()}
