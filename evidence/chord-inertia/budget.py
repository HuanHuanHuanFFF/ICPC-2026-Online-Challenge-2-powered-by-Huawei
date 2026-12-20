"""Check assignments against original token charges and the two weighted identities."""
import json
from collections import Counter
from itertools import combinations
from pathlib import Path
from random import Random

from exact import rank, zero

SEED = 314159


def gap_example():
    data = iter(map(int, Path(__file__).with_name("gap-five.in").read_text().split()))
    n, initial, budget = next(data), next(data), next(data)
    assert 1 <= n <= 500 and 1 <= initial <= 200000 and 1 <= budget <= 10 ** 15
    tasks = [(next(data), next(data), next(data), next(data)) for _ in range(n)]
    assert all(0 <= q <= 100 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= r <= 10000
               for q, o, p, r in tasks)
    assert all(next(data) == 0 for _ in range(2 * n * n))
    assert next(data) == 0
    windows = [(next(data), next(data)) for _ in range(n)]
    assert next(data, None) is None
    result = []
    for route in [[1, 2, 3, 4, 5], [4, 2, 3, 1, 5], [1, 2, 5, 4, 3], [4, 2, 5, 1, 3]]:
        assert sorted(route) == list(range(1, n + 1))
        tokens, value = initial, 0
        for k, i in enumerate(route, 1):
            l, r = windows[i - 1]
            assert 1 <= l <= k <= r <= n
            _, o, p, q = tasks[i - 1]
            value += tokens * p + o * q
            tokens += o
        result.append(dict(order=route, cost=value, legal=value <= budget))
    assert [row["cost"] for row in result] == [88, 90, 90, 88]
    assert [row["legal"] for row in result] == [True, False, False, True]
    return result


def agg(block):
    return (sum(o for o, p in block), sum(p for o, p in block))


def det(u, v):
    return u[0] * v[1] - u[1] * v[0]


def fee(route):
    cost, tokens = 0, 1
    for length, price in route:
        cost += tokens * price + length
        tokens += length
    return cost


def table(left, right, xg, yg, middle):
    m = len(left)
    fees, first = [], []
    for mask in range(1 << m):
        a, b = [], []
        for i in range(m):
            l, r = (right[i], left[i]) if mask >> i & 1 else (left[i], right[i])
            a.extend(l)
            a.extend(xg[i])
            b.extend(r)
            b.extend(yg[i])
        a.extend(middle)
        fees.append(fee(a + b))
        first.append(agg(a))
    return fees, first


def observe(left, right, xg, yg, middle, counts):
    m = len(left)
    all_mask = (1 << m) - 1
    fees, first = table(left, right, xg, yg, middle)
    f = [fees[(1 << k) - 1] - fees[0] for k in range(m + 1)]
    h = [f[i + 1] - f[i] for i in range(m)]
    rows = list(combinations(range(m), 2))
    j = {(i, k): fees[(1 << i) | (1 << k)] - fees[1 << i] - fees[1 << k] + fees[0]
         for i, k in rows}
    same = all(agg(l) == agg(r) for l, r in zip(xg, yg))
    counts["cases"] += 1
    counts["raw_orders"] += 1 << m
    counts["balanced_gaps"] += same
    for coord in (0, 1):
        w = [v[coord] for v in first]
        dp = [w[1 << i] - w[0] for i in range(m)]
        d = zero(m)
        for i, k in rows:
            d[i][k] = h[i] * dp[k] - h[k] * dp[i] - w[0] * j[i, k]
            d[k][i] = -d[i][k]
        residual_rank = rank(d)
        assert residual_rank <= 2
        assert not same or residual_rank == 0
        counts["nonzero_residual_tables"] += bool(residual_rank)
        observed = False
        for x, value in enumerate(fees):
            nx = all_mask ^ x
            bits = [(x >> i) & 1 for i in range(m)] + [0]
            interp = sum((bits[i] - bits[i + 1]) * w[x ^ ((2 << i) - 1)] * f[i + 1]
                         for i in range(m))
            corr = sum((1 - bits[i]) * bits[k] * d[i][k] for i, k in rows)
            assert interp + corr == w[0] * (value - fees[0])
            counts["interpolations"] += 1
            for k in range(1, m):
                y = x ^ ((1 << k) - 1)
                ny = all_mask ^ y
                lhs = w[nx] * fees[y] + w[x] * fees[ny] - w[ny] * value - w[y] * fees[nx]
                rhs = sum((1 - 2 * bits[i]) * (1 - 2 * bits[l]) * d[i][l]
                          for i in range(k) for l in range(k, m))
                assert lhs == rhs
                observed |= bool(lhs)
                counts["weighted_cut_tests"] += 1
                if same:
                    assert fees[y] - value == det(first[y], first[x])
                if coord == 1 and lhs <= 0:
                    assert min(fees[y], fees[ny]) <= max(value, fees[nx])
                    counts["budget_implications"] += 1
                if coord == 1 and min(fees[y], fees[ny]) > max(value, fees[nx]):
                    counts["budget_failures_unbalanced"] += 1
        assert observed == bool(residual_rank)
    return fees


def check_span(counts):
    for m in range(1, 8):
        left = [[(7, i + 1)] for i in range(m)]
        right = [[(11, m + 3 - i)] for i in range(m)]
        gaps = [[] for _ in range(m)]
        rows = [table(left, right, gaps, gaps, [])[0]]
        for i in range(m):
            copy = right[:]
            copy[i] = [(12, right[i][0][1])]
            rows.append(table(left, copy, gaps, gaps, [])[0])
        assert rank(rows) == m + 1
        counts["independent_prefix_dimensions"] += 1


def main():
    counts = Counter()
    rng = Random(SEED)

    def block(k):
        return [(rng.randint(0, 49), rng.randint(1, 31)) for _ in range(k)]

    for m in range(2, 8):
        for trial in range(24):
            left = [block(rng.randint(1, 3)) for _ in range(m)]
            right = [block(rng.randint(1, 3)) for _ in range(m)]
            xg = [block(rng.randint(0, 2)) for _ in range(m - 1)] + [[]]
            yg = [block(rng.randint(0, 2)) for _ in range(m - 1)] + [[]]
            if trial % 3 == 0:
                xg = yg = [[] for _ in range(m)]
                middle = []
            elif trial % 3 == 1:
                yg = [[agg(b)] if b else [] for b in xg]
                middle = block(rng.randint(0, 2))
            else:
                middle = block(rng.randint(0, 2))
            observe(left, right, xg, yg, middle, counts)
    check_span(counts)
    gap = gap_example()
    gap_fees = observe([[(3, 1)], [(2, 1)]], [[(5, 3)], [(6, 3)]],
                       [[(0, 4)], []], [[], []], [], counts)
    assert gap_fees == [row["cost"] for row in gap]
    # Interior singleton and its complement are *both* worse, despite a pure diagram.
    l, r = [[(1, 1)], [(2, 2)], [(2, 2)]], [[(2, 1)], [(1, 1)], [(1, 2)]]
    g = [[], [], []]
    interior = observe(l, r, g, g, [], counts)
    assert min(interior[2], interior[5]) > max(interior[0], interior[7])
    print(json.dumps(dict(counts=counts, seed=SEED, gap=gap, interior=interior),
                     sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
