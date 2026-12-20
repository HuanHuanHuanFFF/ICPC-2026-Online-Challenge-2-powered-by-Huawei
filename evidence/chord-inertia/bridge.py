"""Substitute each slot transposition by two cut transpositions, then follow arcs."""
import json
from collections import Counter

from verify import crossing, diagrams, pairs, raw_fee


def oriented_crossings(labels, route, enabled):
    # Keep the labels on the original endpoint slots, even after rewiring.
    n = len(labels)
    arcs = [i for i in route if i < n and enabled >> (labels[i] // 2) & 1]
    pos = {v: i for i, v in enumerate(arcs)}
    endpoints = []
    for i in sorted(set(labels)):
        if enabled >> (i // 2) & 1:
            a, b = [j for j, tag in enumerate(labels) if tag == i]
            endpoints.append((pos[a], pos[b]))
    ans = []
    for a, b in endpoints:
        def within(z):
            return 0 < (z - a) % len(arcs) < (b - a) % len(arcs)
        ans.append([int(within(c)) - int(within(d)) for c, d in endpoints])
    return ans


def check(word, counts):
    pairs0 = pairs(word)
    a = crossing(pairs0)
    m = len(a)
    labels = [2 * i + side for i in word for side in (0, 1)]
    n = len(labels)
    tasks = [((3 * i + 7) % 13, (2 * i + 5) % 11 + 1, (5 * i + 2) % 7 + 1)
             for i in range(2 * m)]
    base = raw_fee(tasks, list(range(2 * m)), 31)
    e = ((0, 1), (-1, 0))
    f = (1, -1)
    sizes = [(i, s) for i in range(m) for s in (0, 1)]
    doubled = [[a[i][j] + int(i == j) * e[s][t] for j, t in sizes] for i, s in sizes]
    inverse = [[a[i][j] * f[s] * f[t] - int(i == j) * e[s][t] for j, t in sizes]
               for i, s in sizes]
    identity = [[int(i == j) for i in range(2 * m)] for j in range(2 * m)]
    assert doubled == oriented_crossings(labels, list(range(n)), (1 << m) - 1)
    assert [[sum(x * y for x, y in zip(row, col)) for col in zip(*inverse)]
            for row in doubled] == identity
    for mask in range(1 << m):
        succ = list(range(1, n + 1)) + [0]
        expected = list(range(2 * m))
        intervals = []
        chosen = []
        for i, (l, r) in enumerate(pairs0):
            if mask >> i & 1:
                expected[l], expected[r] = expected[r], expected[l]
                for side in (0, 1):
                    u, v = 2 * l + side, 2 * r + side
                    succ[u], succ[v] = succ[v], succ[u]
                    identities = [j // 2 for j in range(u + 1, v + 1) if j % 2]
                    intervals.append(tuple(sum(tasks[j][k] for j in identities) for k in (0, 1)))
                    chosen.append(2 * i + side)
        walk = []
        cur = n
        for _ in range(n + 1):
            walk.append(cur)
            cur = succ[cur]
        assert cur == n and sorted(walk) == list(range(n + 1))
        actual = [i // 2 for i in walk if i % 2]
        assert actual == expected
        old_inverse = [[inverse[i][j] for j in chosen] for i in chosen]
        assert oriented_crossings(labels, walk, mask) == old_inverse
        delta = sum(x[0] * old_inverse[i][j] * y[1]
                    for i, x in enumerate(intervals) for j, y in enumerate(intervals))
        assert raw_fee(tasks, actual, 31) - base == delta
        counts["rewirings"] += 1
    counts["diagrams"] += 1


def main():
    counts = Counter()
    for m in range(1, 6):
        for word in diagrams(m):
            check(word, counts)
    print(json.dumps(dict(counts=counts), sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
