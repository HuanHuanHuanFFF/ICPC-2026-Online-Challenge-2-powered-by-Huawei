"""Exact fixed-size checks for MATCH.md. No numerical or construction imports."""
from collections import Counter
from itertools import combinations_with_replacement, permutations, product
import gzip
import json
from math import prod
from pathlib import Path


def row_counts():
    # A shape gives row lengths of the strict failures x+y>s, largest variables first.
    shapes = list(tuple(reversed(q)) for q in combinations_with_replacement(range(4), 3))
    assert len(shapes) == 20
    classifications = Counter()
    for a, b, c in product(shapes, repeat=3):
        ns = Counter(3 - int(z < a[y]) - int(x < b[z]) - int(y < c[x])
                     for x, y, z in product(range(3), repeat=3))
        charge = 21*ns[1] + 27*(ns[2]+ns[3])
        if charge >= 21*27:
            classifications["pass"] += 1
            continue

        # A displayed failure asserts that one X and one Y on its left
        # strictly dominate all three entries in the remaining row.
        def failure(part, i, j):
            return {((part+1) % 3, i), ((part+2) % 3, j)}

        entries = [[failure(q, i, j) for i in range(3) for j in range(length[i])]
                   for q, length in enumerate((a, b, c))]
        # Add one failure of each kind. Disjoint left sides are impossible.
        if any(len(u | v | w) == 6 for u, v, w in product(*entries)):
            classifications["three"] += 1
            continue
        # Otherwise add two of one kind and one each of the rest.
        # Check the actual coefficient of every positive variable in the sum.
        proved = False
        for q in range(3):
            for terms in product(*entries, entries[q]):
                counts = Counter(key for pair in terms for key in pair)
                if all(counts[p, v] <= 1+(p == q) for p, v in product(range(3), repeat=2)):
                    proved = True
                    break
            if proved:
                break
        assert proved, (a, b, c, ns)
        classifications["four"] += 1
    assert sum(classifications.values()) == 8000
    print("triple masks", sum(classifications.values()), dict(sorted(classifications.items())))


def transports():
    # Cell indices in base 4 with digits H,E,D,L.
    states = list(product(range(4), repeat=4))
    layer = [sum((0, 1, 1, 2)[c] for c in s) for s in states]
    capacity = [2*prod((3, 3, 1, 1)[c] for c in s) for s in states]
    assert sum(v for i, v in enumerate(capacity) if layer[i] == 3) == 2400

    def arc(x, y):
        if layer[x] > layer[y]:
            x, y = y, x
        diff = [(i, j) for i, j in zip(states[x], states[y]) if i != j]
        return len(diff) == 1 and diff[0] in ((0, 1), (0, 2), (1, 3))

    data = json.loads(gzip.decompress(Path(__file__).with_name("match.json.gz").read_bytes()))
    handled = set()
    entries = 0
    for pairs, lower, upper in data:
        degree = Counter(j for j, _ in pairs)
        assert all(0 <= j < 4 and 0 <= i < 4 and j != i and 1 <= degree[j] <= 2
                   for j, i in pairs)
        assert len({(j, i) for j, i in pairs}) == len(pairs)
        for p in permutations(range(4)):
            handled.add(tuple(sorted((p[j], p[i]) for j, i in pairs)))
        cap = capacity.copy()
        marked = set()
        for j, i in pairs:
            x = [1]*4
            y = [0]*4
            x[i], x[j], y[i], y[j] = 2, 0, 3, 1
            for state in (x, y):
                idx = states.index(tuple(state))
                assert idx not in marked and layer[idx] == 3
                marked.add(idx)
                cap[idx] -= (42 if degree[j] == 1 else 27)
                assert cap[idx] >= 0
        for level, rows in ((2, lower), (4, upper)):
            used = Counter()
            for x, y, value in rows:
                assert 0 <= x < 256 and 0 <= y < 256
                assert layer[x] == level and layer[y] == 3 and arc(x, y)
                assert type(value) == int and value > 0
                used[x] += value
                used[y] += value
                entries += 1
            assert all(used[idx] <= cap[idx] for idx in range(256))
            assert all(used[idx] == cap[idx] for idx in range(256) if layer[idx] == level)
    assert len(handled) == 7**4
    print("transport orbits", len(data), "assignments", len(handled), "entries", entries)


if __name__ == "__main__":
    row_counts()
    transports()
    print("++++ upper", 1200 - 4*21)
