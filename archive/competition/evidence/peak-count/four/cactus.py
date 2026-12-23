"""Finite controls for the separator and signed-star estimates in CACTUS.md."""
from fractions import Fraction as F
from itertools import product
from math import comb, factorial, sqrt
from random import Random


def bag_fixture(k, kind):
    # The singleton bags 0..k-1 carry all original vertex weights.
    vertices = [set() for _ in range(k)]
    bags = [(v,) for v in range(k)]
    tree = [set() for _ in range(k)]
    rng = Random(8276 + k)

    def connect(table, a, b):
        assert b not in table[a] and a != b
        table[a].add(b)
        table[b].add(a)

    def add(nodes):
        bags.append(nodes)
        tree.append(set())
        return len(tree) - 1

    root = add(())
    connect(tree, root, 0)
    count = 1
    while count < k:
        if kind == "disjoint" and rng.randrange(5) == 0:
            connect(tree, root, count)
            count += 1
            continue
        if kind == "path":
            start, size = count - 1, 1
        elif kind == "star":
            start, size = 0, 1
        elif kind == "fan":
            start, size = 0, 2
        elif kind == "ring":
            start, size = 0, k - 1
        else:
            start = 0 if rng.randrange(3) == 0 else rng.randrange(count)
            size = rng.choice((1, 2, 3, 7, 19, 43))
        size = min(k - count, size)
        part = (start,) + tuple(range(count, count + size))
        count += size
        for a, b in zip(part, part[1:]):
            connect(vertices, a, b)
        if size == 1:
            idx = add(part)
            for v in part:
                connect(tree, idx, v)
        else:
            connect(vertices, start, part[-1])
            fan = [add((start, part[i], part[i + 1])) for i in range(1, size)]
            for i, j in zip(fan, fan[1:]):
                connect(tree, i, j)
            connect(tree, start, fan[0])
            for i, v in enumerate(part[1:]):
                connect(tree, v, fan[max(0, i - 1)])
    order = [root]
    parent = {root: -1}
    for v in order:
        for j in tree[v]:
            if j == parent[v]:
                continue
            assert j not in parent
            parent[j] = v
            order.append(j)
    assert len(order) == len(tree)
    return vertices, bags, tree, order, parent


def inspect_separators():
    for shape in ("path", "star", "ring", "fan", "mixed", "disjoint"):
        trials = total_removed = sum_sizes = 0
        for n in (3, 17, 85, 500, 4096):
            graph, bags, tree, order, parent = bag_fixture(n, shape)
            for limit in (1, 2, 4, 11, 32, 127, 511):
                weight = [int(i < n) for i in range(len(tree))]
                cut = set()
                for v in reversed(order):
                    if weight[v] > limit:
                        cut.update(bags[v])
                    elif parent[v] != -1:
                        weight[parent[v]] += weight[v]
                assert len(cut) <= 3 * (n // (limit + 1))
                # This readback knows only the original edges and the cut vertices.
                left = set(range(n)) - cut
                while left:
                    comp = [left.pop()]
                    for v in comp:
                        for w in graph[v]:
                            if w in left:
                                left.remove(w)
                                comp.append(w)
                    assert len(comp) <= limit
                    sum_sizes += len(comp)
                total_removed += len(cut)
                trials += 1
        print("separator", shape, "cases", trials, "deleted", total_removed, "retained", sum_sizes)


def inspect_defect(graph, k, b):
    terms = [(v,) for v in range(k)] + graph
    incidence = [{j for j, item in enumerate(terms) if v in item} for v in range(k)]
    degree = max(len(indices) - 1 for indices in incidence)
    parity = [[s[t[0]] if len(t) == 1 else s[t[0]] * s[t[1]] for t in terms]
              for s in product((-1, 1), repeat=k)]
    rng = Random(411125 + len(terms))
    draws = [tuple(rng.randrange(-9, 10) for _ in terms) for _ in range(1000)]
    # A unit unary at every vertex avoids zero derivatives with even edge weights.
    draws += [tuple([1] * k + [4] * len(graph))]
    draws += [tuple([-1 if i % 2 else 1 for i in range(k)] + [6] * len(graph))]
    live = repaired = wrong_examples = 0
    for coefficients in draws:
        twice_q = [sum(a * s for a, s in zip(coefficients, row)) for row in parity]
        edges = [(v, x, x ^ (1 << (k - v - 1))) for x in range(1 << k)
                 for v in range(k) if not (x >> (k - v - 1)) & 1]
        width2 = min(abs(twice_q[x] - twice_q[y]) for _, x, y in edges)
        if width2 == 0:
            continue
        assert width2 % 2 == 0
        w = width2 // 2
        live += 1
        chosen = {j for j, c in enumerate(coefficients) if abs(c) >= w}
        assert all(indices & chosen for indices in incidence)
        for j in sorted(chosen):
            if all(len(incidence[v] & chosen) >= 2 for v in terms[j]):
                chosen.remove(j)
        assert len(chosen) >= b
        energy = sum(x*x for x in twice_q) // (1 << k)
        assert energy == sum(c*c for c in coefficients)
        excess = energy - b*w*w
        assert excess >= 0
        rounded = [0 if i not in chosen else (1 if a > 0 else -1)
                   for i, a in enumerate(coefficients)]
        for v, indices in enumerate(incidence):
            if len(indices & chosen) % 2:
                continue
            j = min(indices & chosen)
            assert len(terms[j]) == 2
            leaf = sum(terms[j]) - v
            assert len(incidence[leaf] & chosen) == 1
            chosen.remove(j)
            chosen.add(leaf)
            rounded[j] = 0
            rounded[leaf] = 1
            repaired += 1
        assert all(len(indices & chosen) % 2 for indices in incidence)
        assert all(len(incidence[i] & chosen) == 1 or len(incidence[j] & chosen) == 1
                   for i, j in (terms[t] for t in chosen if t >= k))
        rank = [sum(a * s for a, s in zip(rounded, row)) for row in parity]
        wrong = {v for v, x, y in edges if (rank[x]-rank[y]) * (twice_q[x]-twice_q[y]) <= 0}
        wrong_examples += bool(wrong)
        assert w*w * (len(chosen) - b + len(wrong)) <= (4*degree + 5) * excess
    print("defect", graph, "b", b, "draws", len(draws), "nonzero", live,
          "repairs", repaired, "with disagreement", wrong_examples)


def inspect_star(m, n):
    values = {}
    for center, total in product(range(2), range(n+1)):
        a, target = 2*m*(1+center), m+center
        u = F(total-target, a+target)
        assert abs(u) < 1
        middle = sum((-u)**j / factorial(j) for j in range(23))
        error = 2 * abs(u)**23 / factorial(23)
        values[center, total] = ((1+u)*(middle-error), (1+u)*(middle+error))
    scores = [values[x & 1, (x >> 1).bit_count()] for x in range(1 << (n+1))]
    count = 0
    for x, (lo, hi) in enumerate(scores):
        others = [scores[x ^ (1 << i)] for i in range(n+1)]
        peak = all(lo > upper for _, upper in others)
        if not peak:
            assert any(hi < lower for lower, _ in others)
        assert peak == ((x >> 1).bit_count() == m + (x & 1))
        count += peak
    expected = comb(n, m) + comb(n, m+1)
    assert count == expected
    ratio = F(count, 2*comb(n, m))
    assert ratio == (1 if n & 1 else F(2*m+1, 2*m+2))
    best = (n-1) / (4*sqrt((m*m+n/4)*(n/4)))
    print("star leaves", n, "angles", len(scores), "peaks", count, "central ratio", ratio,
          "best minimal-cover correlation", format(best, ".8f"))


if __name__ == "__main__":
    inspect_separators()
    inspect_defect([(0, 1), (1, 2), (2, 0)], 3, 2)
    inspect_defect([(0, 1), (1, 2), (2, 3)], 4, 2)
    inspect_defect([(0, 1), (0, 2), (0, 3)], 4, 3)
    inspect_defect([(0, 1), (0, 2), (0, 3), (0, 4)], 5, 4)
    inspect_defect([(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 2)], 5, 3)
    for m in range(1, 7):
        for n in (2*m, 2*m+1):
            inspect_star(m, n)
