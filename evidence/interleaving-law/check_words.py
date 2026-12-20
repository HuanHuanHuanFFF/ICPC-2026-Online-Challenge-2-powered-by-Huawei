"""Independent word enumeration and full scorer for the given probability laws."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from itertools import combinations, product
from math import exp, fsum, isclose

from laws import (conditional_area, endpoints, exact_layers, block_weights, fixed_cost,
                  points_sum)


def words(a, b):
    for pos in combinations(range(a + b), a):
        yield ''.join('A' if i in pos else 'B' for i in range(a + b))


def area(w):
    return sum(w[:i].count('B') for i, c in enumerate(w) if c == 'A')


def switches(w):
    return sum(s != t for s, t in zip(w, w[1:]))


def direct(w, a, b, m):
    """Validate permutation, chain precedences and absolute intervals, then bill."""
    n = len(w)
    assert n == m * (a + b)
    index = {'A': 0, 'B': m * a}
    order = []
    for c in w:
        order.append(index[c])
        index[c] += 1
    assert sorted(order) == list(range(n))
    pos = {task: t for t, task in enumerate(order, 1)}
    for lo, size in ((0, a), (m * a, b)):
        for j in range(m * size):
            block = j // size
            assert block * (a + b) < pos[lo + j] <= (block + 1) * (a + b)
            if j:
                assert pos[lo + j - 1] < pos[lo + j]
    length, cost, q, g, risk10 = 1, 0, 0, 0, 0
    for t, task in enumerate(order):
        output = int(task >= m * a)
        cost += length + output
        length += output
        q += 40
        if t:
            cross = (order[t - 1] >= m * a) != output
            g += 80 if cross else 20
            risk10 += 8 if cross else 1
    return cost, 100 * (q + g) / (q + 100 * (n - 1)) * exp(-0.002 * risk10 / 10)


def single():
    families = total = strata = 0
    for n in range(2, 15):
        for a in range(1, n):
            b = n - a
            groups = defaultdict(list)
            hist = Counter()
            layers = [[0] * (a * b + 1) for _ in range(3)]
            mu, mean_t = F(a * b, 2), F(2 * a * b, n)
            c1 = c2 = var = 0
            for w in words(a, b):
                i, d, t = area(w), w.count('BA'), switches(w)
                groups[d].append(i)
                hist[i, d, int(w[0] == 'A'), int(w[-1] == 'A')] += 1
                layers[0][i] += 1
                layers[1][i] += t
                c1 += (t - mean_t) * (i - mu)
                c2 += (t - mean_t) * (i - mu) ** 2
                var += (t - mean_t) ** 2
            assert hist == endpoints(a, b)
            assert tuple(layers) == exact_layers(a, b, 1)
            assert c1 == 0 and c2 / hist.total() == F(-a * b * (a * b - 1), 3 * n)
            assert var / hist.total() == F(2 * a * b * (2 * a * b - n), n * n * (n - 1))
            for d, values in groups.items():
                x = F(sum(values), len(values))
                v = F(sum(i * i for i in values), len(values)) - x * x
                assert (len(values), min(values), max(values), x, v) == conditional_area(a, b, d)
                strata += 1
            families += 1
            total += hist.total()
    return dict(families=families, words=total, D_strata=strata)


def repeated():
    families = total = budgets = 0
    worst = 0
    for a, b in product(range(1, 5), repeat=2):
        for m in range(1, 7):
            if m * (a + b) > 16:
                continue
            layers = [[0] * (m * a * b + 1) for _ in range(3)]
            records = []
            for parts in product(words(a, b), repeat=m):
                w = ''.join(parts)
                i = sum(map(area, parts))
                x = sum(map(switches, parts))
                y = sum(p[-1] != q[0] for p, q in zip(parts, parts[1:]))
                assert x + y == switches(w)
                cost, factor = direct(w, a, b, m)
                assert cost == fixed_cost(a, b, m) + i
                records.append((cost, factor))
                layers[0][i] += 1
                layers[1][i] += x
                layers[2][i] += y
            assert tuple(layers) == exact_layers(a, b, m)
            weights = block_weights(a, b, m)
            for k in range(m * a * b + 1):
                budget = fixed_cost(a, b, m) + k
                valid = [(c, f) for c, f in records if c <= budget]
                pts = fsum(f * exp(-c / budget) for c, f in valid)
                assert len(valid) == sum(layers[0][:k + 1])
                pred = points_sum(a, b, m, k, weights)
                error = abs(pts - pred) / len(valid)
                assert isclose(pts, pred, rel_tol=2e-13) and error < 1e-10
                worst = max(worst, error)
                budgets += 1
            families += 1
            total += len(records)
    return dict(families=families, words=total, budgets=budgets,
                max_conditional_points_error=worst)


if __name__ == '__main__':
    print('single', single())
    print('repeated', repeated())
