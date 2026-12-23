"""Counts for prescribed interleavings. This module never selects a permutation."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from math import comb, exp, fsum


def convolve(x, y):
    out = [0] * (len(x) + len(y) - 1)
    for i, a in enumerate(x):
        for j, b in enumerate(y):
            out[i + j] += a * b
    return out


def power(x, m):
    out = [1]
    for _ in range(m):
        out = convolve(out, x)
    return out


def rectangle(a, b):
    """Coefficient list for the Gaussian binomial, from the product."""
    a, b = sorted((a, b))
    f = [1]
    for i in range(1, a + 1):
        f += [0] * b
        for k in range(i * b, b + i - 1, -1):
            f[k] -= f[k - b - i]
        for k in range(i, i * b + 1):
            f[k] += f[k - i]
    assert sum(f) == comb(a + b, a)
    return f


def descents(a, b):
    """Recover [q^i z^d] by binomial inversion of marked BA counts."""
    out = Counter()
    for j in range(min(a, b) + 1):
        fj = convolve(rectangle(a - j, b - j), rectangle(j, a + b - 2 * j))
        for d in range(j + 1):
            factor = (-1) ** (j - d) * comb(j, d)
            for i, count in enumerate(fj):
                out[i + j * (j + 1) // 2, d] += factor * count
    assert min(out.values()) >= 0
    return +out


def endpoints(a, b):
    """(area, number BA, first A?, last A?) -> multiplicity, a,b positive."""
    all_words = descents(a, b)
    first_a = descents(a - 1, b)
    last_b = descents(a, b - 1)
    both = descents(a - 1, b - 1)
    out = Counter()
    for (i, d), count in all_words.items():
        x, y, z = first_a[i, d], last_b[i, d], both[i, d]
        out[i, d, 1, 0] = z
        out[i, d, 1, 1] = x - z
        out[i, d, 0, 0] = y - z
        out[i, d, 0, 1] = count - x - y + z
    assert min(out.values()) >= 0
    return +out


def conditional_area(a, b, d):
    m = d + 1
    x, y = F(a + 1, m), F(b + 1, m)
    vx = F((a - d) * (a + 1), m * (m + 1))
    vy = F((b - d) * (b + 1), m * (m + 1))
    mean = x * y * m * d / 2
    var = F(m * m - 1, 12) * (m * (x * x * vy + y * y * vx) + vx * vy)
    return (comb(a, d) * comb(b, d), d * (d + 1) // 2,
            a * b - d * (d - 1) // 2 if d else 0, mean, var)


def exact_layers(a, b, m):
    """For each area return count, total internal switches, total seam switches."""
    f = rectangle(a, b)
    left = rectangle(a - 1, b)
    # (1+q)[b]_q F_{a-1,b}, evaluated with a sliding sum.
    h, running = [], 0
    for i in range(a * b):
        if i < len(left):
            running += left[i]
        if i >= b:
            running -= left[i - b]
        h.append(running)
    h = [u + v for u, v in zip(h + [0], [0] + h)]
    if m == 1:
        return f, h, [0] * len(f)
    right = rectangle(a, b - 1)
    j = convolve(left, right)
    j = [u + v for u, v in zip(j + [0] * (a + b), [0] * (a + b) + j)]
    other = power(f, m - 2)
    rest = convolve(other, f)
    return (convolve(rest, f), [m * x for x in convolve(rest, h)],
            [(m - 1) * x for x in convolve(other, j)])


def block_weights(a, b, m):
    """At u=exp(-0.7/500), sum u^T and T u^T by area, without division."""
    one = endpoints(a, b)
    u = exp(-0.7 / 500)
    kernels = {}
    for last in (None, 0, 1):
        kernel = defaultdict(lambda: [0.0, 0.0])
        for (i, d, x, y), count in one.items():
            t = 2 * d + x - y + (last is not None and last != x)
            value = count * u ** t
            pair = kernel[i, y]
            pair[0] += value
            pair[1] += value * t
        kernels[last] = [(i, y, v, dv) for (i, y), (v, dv) in kernel.items()]
    state = {(0, None): [1.0, 0.0]}
    for _ in range(m):
        new = defaultdict(lambda: [0.0, 0.0])
        for (i, last), (x, dx) in state.items():
            for j, y, v, dv in kernels[last]:
                pair = new[i + j, y]
                pair[0] += x * v
                pair[1] += dx * v + x * dv
        state = new
    return [[state[i, 0][j] + state[i, 1][j] for i in range(m * a * b + 1)]
            for j in (0, 1)]


def fixed_cost(a, b, m):
    n = m * (a + b)
    return n + m * b + comb(m * b, 2) + a * b * comb(m, 2)


def points_sum(a, b, m, k, weights):
    """Sum of unrounded official points over all words at budget C_fixed + k."""
    n, cost = m * (a + b), fixed_cost(a, b, m)
    z, dz = weights
    factor = 100 * exp(-0.1 * (n - 1) / 500) / (40 * n + 100 * (n - 1))
    return factor * fsum(((40 * n + 20 * (n - 1)) * z[i] + 60 * dz[i])
                         * exp(-(cost + i) / (cost + k)) for i in range(k + 1))


def unexplained(a, b):
    n = a + b
    if min(a, b) < 2:
        return F(0)
    harmonic = sum(F(1, i) for i in range(1, n))
    return (F(4 * a * (a - 1) * b * (b - 1), n * (n - 2) * (n - 3))
            * (1 - 2 * harmonic / n))
