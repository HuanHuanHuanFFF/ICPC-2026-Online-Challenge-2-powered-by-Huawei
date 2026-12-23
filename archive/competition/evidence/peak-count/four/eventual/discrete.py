"""Small independent checks of the rank obstruction and equal-size sets."""
from collections import Counter
from itertools import product, permutations
from math import comb


f = [(0, -1, 0, 3)[i.bit_count()] for i in range(8)]
z = [(0, -1, 0, 1)[i.bit_count()] for i in range(8)]


def reachability():
    directed = {(i, j) for i, j in product(range(8), repeat=2)
                if (i ^ j).bit_count() == 1 and f[i] < f[j]}
    low = [i for i in range(8) if z[i] == -1]
    middle = [i for i in range(8) if z[i] == 0 and (i, 7) in directed]
    valid = set()
    for order in permutations(middle):
        if all(p in directed for p in zip(low, order)):
            valid.update(zip(low, order))
    assert valid == {(i, j) for i in low for j in middle if (i, j) in directed}
    assert len(valid) == 6 and set(middle) == {3, 5, 6}
    closure = directed | {(i, i) for i in range(8)}
    for _ in range(8):
        closure |= {(i, j) for i, k in closure for t, j in closure if k == t}
    pairs = list(product(range(8), repeat=2))
    rank = {(a, b): z[a]-z[b] for a, b in pairs}
    high = {(a, b) for a, b in pairs if z[a] != 0 and z[b] == 0}
    down = {(a, b) for a, b in pairs if z[a] == 0 and z[b] != 0}
    assert len(high) == len(down) == 16
    assert sum(rank[p] for p in down)-sum(rank[p] for p in high) == 16
    assert sum(n*n for n in rank.values()) == 56

    def up(u, v):
        return (u[0], v[0]) in closure and (v[1], u[1]) in closure

    above = {x: {v for v in pairs if up(x, v)} for x in pairs}
    below = {x: {v for v in pairs if up(v, x)} for x in pairs}
    impacts = Counter()
    for side, candidates in ((1, high), (-1, down)):
        same, opposite = (above, below) if side == 1 else (below, above)
        for p in candidates:
            forced = same[p]
            if len(forced) > 8:
                impacts["large closure"] += 1
                continue
            for q, v in rank.items():
                if v*side < 0:
                    assert len(forced | same[q]) > 8
                if v*side > 0:
                    assert forced & opposite[q] or len(forced | opposite[q]) > 8
            energy = sum(1+2*side*rank[x] for x in forced)
            assert energy >= 13
            impacts[f"forced energy {energy}"] += 1
    print("six H-E choices extend, mixed parity shift witnesses", dict(sorted(impacts.items())))


def chain_widths():
    def central(chain, n, other):
        # Direct convolution, without the closed form in the proof.
        row = [comb(n, j) for j in range(n+1)]
        for length in (chain, other):
            row = [sum(row[j-h] for h in range(length) if 0 <= j-h < len(row))
                   for j in range(len(row)+length-1)]
        return max(row)
    for g in range(1, 84):
        target = 2**g*comb(2*g, g)
        one_special = 2**(g-1)*sum(central(t, 2*g-2, 1) for t in (3, 2, 2, 1))
        assert one_special == target
        if g >= 2:
            for other in ((3, 2, 2, 1), (3, 3, 1, 1)):
                good = 2**(g-2)*sum(central(t, 2*g-4, u) for t in (3, 3, 1, 1) for u in other)
                loss = 2**(g-2)*sum(central(t, 2*g-4, u) for t in (4, 2, 2) for u in other)
                assert loss < good == target
    print("single-special width and four-point chain loss checked through g=83")


def signatures():
    ordinary, unusual = [], []
    for singleton in range(3):
        for flip, reverse in product((0, 1), repeat=2):
            table = []
            for state in range(8):
                pair = state & (7 ^ (1 << singleton))
                table.append((pair.bit_count() % 2 ^ flip) + ((state >> singleton & 1) ^ reverse)-1)
            ordinary.append(tuple(table))
    for apex, sign in product(range(8), (1, -1)):
        unusual.append(tuple(sign*z[x ^ apex ^ 7] for x in range(8)))
    assert len(set(ordinary)) == 12 and len(set(unusual)) == 16

    def build(prefix, special):
        if not prefix:
            yield {0: 1}
            return
        for head in (unusual if special == prefix-1 else ordinary):
            for tail in build(prefix-1, special):
                width = 8**(prefix-1)
                values = Counter()
                for i, r in enumerate(head):
                    for j, mask in tail.items():
                        values[r+j] |= mask << (i*width)
                yield values

    for g in range(2, 5):
        all_sets = Counter()
        for special in range(-1, g):
            for tail in build(g-1, special):
                for last in (unusual if special == g-1 else ordinary):
                    code = sum(tail[-value] << (i * 8**(g-1)) for i, value in enumerate(last))
                    assert code.bit_count() == 2**g*comb(2*g, g)
                    all_sets[code] += 1
        assert len(all_sets) == 12**(g-1)*(6+8*g)
        assert set(all_sets.values()) == {2}
        print("g", g, "candidate sets", len(all_sets), "multiplicity 2")


if __name__ == "__main__":
    reachability()
    chain_widths()
    signatures()
