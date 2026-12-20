"""Exact local and exhaustive checks on given full-crossing families."""
import json
from collections import Counter
from fractions import Fraction
from math import pi, sin
from random import Random

from budget import table, fee


def check_length(slack, w, counts):
    n = len(w)
    p = [(slack[i + 1] - slack[i]) / w[i] for i in range(n)]
    for i in range(1, n):
        assert p[i - 1] - p[i] > slack[i] / (w[i - 1] * w[i])
    h = max(w)
    for step in range(1, n + 2):
        assert n < 2 * step + 3 + 8 * h * h / (step ** 3)
    for g, prices, deriv in ((slack, w, p), (slack[::-1], w[::-1], [-x for x in p[::-1]])):
        for i in range(1, n):
            if deriv[i] <= 0:
                break
            old, new = g[i] / deriv[i - 1], g[i + 1] / deriv[i]
            assert 1 / new < 1 / old - 1 / (h * h)
            q, v = old - prices[i - 1] / 2, new - prices[i] / 2
            # Exact form of cbrt(v) > cbrt(q) + cbrt(1/4).
            assert (v - q - Fraction(1, 4)) ** 3 > 27 * q * v / 4
            counts["growth_tests"] += 1
    counts["length_tests"] += 1


def check_cube(costs, loads, counts):
    # Independent check of shortest-path existence by subset reachability.
    m = len(costs).bit_length() - 1
    for l in range(m):
        for r in range(l + 1, m + 1):
            n = r - l
            full = (1 << n) - 1
            pre = [(1 << k) - 1 for k in range(n + 1)]
            for x in range(1 << m):
                y = x ^ (full << l)
                if x > y:
                    continue
                budget = max(costs[x], costs[y])
                room = [budget - costs[x ^ (s << l)] for s in range(full + 1)]
                for mid in pre[1:-1]:
                    assert max(room[mid], room[full ^ mid]) >= 0
                    counts["tree_splits"] += 1
                reachable = {0}
                for s in range(1, full + 1):
                    if room[s] >= 0 and any(s ^ (1 << k) in reachable
                                           for k in range(n) if s >> k & 1):
                        reachable.add(s)
                assert full in reachable
                allowed = {s for s, v in enumerate(room) if v >= 0}
                assert len(allowed) >= n + 1
                counts["endpoint_pairs"] += 1
                if len(allowed) == n + 1:
                    if allowed != set(pre):
                        assert allowed == {full ^ s for s in pre}
                        x = y
                    slack = [budget - costs[x ^ (s << l)] for s in pre]
                    # The active half begins at l. Jobs before l in the second
                    # segment become part of the common middle gap.
                    origin = x ^ ((1 << l) - 1)
                    w = [Fraction(loads[origin ^ (1 << k)][1], loads[origin][1])
                         for k in range(l, r)]
                    check_length(slack, w, counts)
                    counts["equality_pairs"] += 1


def inspect_chain(n, shape, counts):
    d = 9999
    if shape == "linear":
        left_o = 1
        s = [k * (n - k) for k in range(n + 1)]
    else:
        left_o = 2
        s = [round(200000 * sin(pi * k / n)) for k in range(n + 1)]
    a = [s[k] - s[k + 1] for k in range(n)]
    assert all(a[i] < a[i + 1] for i in range(n - 1))
    left = [(left_o, 1)] * n
    right = [(left_o * (d + 1) + v, d + 1) for v in a]
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 for o, p in left + right)

    def cost(mask):
        first = [right[i] if mask >> i & 1 else left[i] for i in range(n)]
        second = [left[i] if mask >> i & 1 else right[i] for i in range(n)]
        return fee(first + second)

    pre = [(1 << k) - 1 for k in range(n + 1)]
    budget = cost(0)
    assert budget == cost(pre[-1]) and 1 <= budget <= 10 ** 15
    assert [budget - cost(x) for x in pre] == [n * y for y in s]
    gaps = []
    for k in range(1, n):
        gap = cost(pre[k - 1] | (1 << k)) - budget
        assert gap == (n + d) * (a[k] - a[k - 1]) - n * s[k]
        gaps.append(gap)
        counts["layer_checks"] += 1
    if min(gaps) > 0:
        check_length([n * y for y in s], [Fraction(n + d, n)] * n, counts)
    if n <= 12:
        minima = [None] * (n + 1)
        for z in range(1 << n):
            counts["short_chain_orders"] += 1
            if z in pre:
                continue
            k = z.bit_count()
            val = cost(z) - budget
            minima[k] = val if minima[k] is None else min(minima[k], val)
        assert minima[1:-1] == gaps
    row = dict(m=n, shape=shape, budget=budget, min_outside=min(gaps),
               layer=1 + gaps.index(min(gaps)))
    if shape != "linear":
        row["right_output"] = [o for o, p in right]
    return row


def main():
    seed = 462291
    rng = Random(seed)
    counts = Counter()
    for m in range(2, 8):
        for trial in range(8):
            def block(k):
                return [(rng.randint(0, 18), rng.randint(1, 13)) for _ in range(k)]
            l, r = [[block(rng.randint(1, 2)) for _ in range(m)] for _ in range(2)]
            g = [block(rng.randint(0, 1) if trial % 2 else 0) for _ in range(m - 1)] + [[]]
            costs, loads = table(l, r, g, g, block(trial % 2))
            check_cube(costs, loads, counts)
    g = [[], [], []]
    isolated, _ = table([[(0, 1)]] * 3, [[(1, 2)], [(23, 2)], [(5, 2)]], g, g, [])
    assert [i for i, v in enumerate(isolated) if v <= isolated[0]] == [0, 5]
    chains = [inspect_chain(n, "linear", counts) for n in range(2, 45)]
    assert all(row["min_outside"] > 0 for row in chains[:-1])
    assert chains[-1]["min_outside"] < 0
    sine = [inspect_chain(n, "sine", counts) for n in range(44, 48)]
    assert all(row["min_outside"] > 0 for row in sine[:3])
    assert sine[-1]["min_outside"] < 0
    for m, interval, step in ((65, 65, 23), (250, 35, 12)):
        h = 1 + Fraction(9999, m)
        assert 2 * step + 3 + 8 * h * h / (step ** 3) < interval
    print(json.dumps(dict(counts=counts, seed=seed, isolated=isolated,
                          chains=chains[-2:] + sine), indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
