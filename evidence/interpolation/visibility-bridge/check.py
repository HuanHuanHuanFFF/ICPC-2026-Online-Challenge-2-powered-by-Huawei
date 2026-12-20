"""Direct finite checks for the stated projection and prefix claims."""

from collections import Counter
from itertools import combinations, combinations_with_replacement, permutations, product


def masks(m, k):
    return [sum(1 << i for i in indices) for indices in combinations(range(m), k)]


def full(family, m, t):
    return all(len({x & face for x in family}) == 1 << t for face in masks(m, t))


def distance(x, y):
    return (x ^ y).bit_count()


def check_moduli():
    count = 0
    for m in range(2, 11):
        cube = range(1 << m)
        for t in range(1, m):
            for d in range(1, (m - t + 1) // 2 + 1):
                a, b = [
                    [x for x in cube if x.bit_count() % (2 * d) == r]
                    for r in (0, d)
                ]
                assert full(a, m, t) and full(b, m, t)
                assert min(distance(x, y) for x in a for y in b) == d
                count += 1
                if (m, t, d) == (6, 3, 2):
                    print(f"mod4 m=6 t=3 sizes {len(a)} {len(b)} delta {d}")
    print("moduli verified", count)


def check_signed_orders():
    for m in range(1, 8):
        t = m // 2 + 1
        cube = set(range(1 << m))
        prefixes = [(1 << i) - 1 for i in range(m + 1)]
        core = [x for x in cube if all(distance(x, y) <= t for y in prefixes)]
        count = common = 0
        positions = [[i for i in range(m) if x >> i & 1] for x in core]
        for order in permutations(range(m)):
            other = [sum(1 << order[i] for i in ids) for ids in positions]
            shifts = {x ^ y for x in core for y in other}
            # A sign reversal on the specified coordinates is XOR on masks.
            # A missing reversal must be one flip away from a realized one.
            if m % 2:
                for z in cube - shifts:
                    assert any((z ^ (1 << i)) in shifts for i in range(m))
            else:
                assert shifts == cube
            common += len(shifts)
            count += 1 << m
        print(f"prefix m={m} t={t} core={len(core)} signed={count} common={common}")


def check_caps():
    scored = caps = 0
    for m in range(2, 7):
        cube = range(1 << m)
        for t in range(1, m + 1):
            faces = masks(m, t)
            patterns = [[] for _ in range(t + 1)]
            for mask in faces:
                for v in cube:
                    if (v & mask) == v:
                        patterns[v.bit_count()].append([x for x in cube if (x & mask) == v])
            for costs in combinations_with_replacement((-3, 0, 2), m):
                for curvature in (0, 1, 3):
                    # Compare direct constrained maxima to the proposed
                    # extremal face, including all equalities and both ends.
                    vals = [
                        -curvature * (2 * x.bit_count() - m) ** 2
                        - sum(c for i, c in enumerate(costs) if x >> i & 1)
                        for x in cube
                    ]
                    K = []
                    for h in range(t + 1):
                        free = (1 << (m - h)) - (1 << (t - h))
                        ones = (1 << m) - (1 << (m - h))
                        worst = [x for x in cube if (x & ~free) == ones]
                        level = max(vals[x] for x in worst)
                        k = min(x.bit_count() for x in worst if vals[x] == level)
                        assert all(
                            any(x.bit_count() == k and vals[x] >= level for x in f)
                            for f in patterns[h]
                        )
                        K.append(k)
                        p = (1 << (t + k - 2 * h)) - 1
                        cap = [x for x in cube if x.bit_count() == k and distance(x, p) <= t]
                        assert min(vals[x] for x in cap) >= level
                        for y in cube:
                            lhs = min(distance(y, x) for x in cap)
                            assert lhs == max(abs(y.bit_count() - k), distance(y, p) - t)
                        caps += 1
                    assert all(0 <= y - x <= 2 for x, y in zip(K, K[1:]))
                    scored += 1
    print(f"uniform families={scored} cap checks={caps}")


def check_heterogeneous():
    cube = range(16)

    def dot(a, x):
        return sum(c for i, c in enumerate(a) if x >> i & 1)

    v, w = (9, -13, -19, -14), (14, 19, 11, -5)
    high = {x for x in cube if min(dot(v, x) + 32, dot(w, x) - 9) > 0}
    assert full(high, 4, 2)
    assert sorted(high) == [1, 2, 3, 4, 5, 7, 10, 11, 13]
    for k in (1, 2, 3):
        for p in masks(4, k):
            cap = {x for x in cube if x.bit_count() == k and distance(x, p) <= 2}
            assert cap - high
    print("heterogeneous cap failure", sorted(high))
    w, v = (14, 20, 10, 19), (225, 240, -13, -54)
    scores = [2 * dot(v, x) - sum(v) - (2 * dot(w, x) - sum(w)) ** 2 for x in cube]
    high = {x for x in cube if scores[x] >= -65}
    assert high == {3, 6, 9} and full(high, 4, 1)
    x = 5
    assert min(distance(x, y) for y in high) == 2
    assert max(distance(x, (1 << j) - 1) for j in range(5)) - 1 == 1
    print("heterogeneous radius failure", sorted(high))


def check_panels():
    for m in (6, 8):
        t = m // 2
        cube = range(1 << m)
        signs = [[1 if x >> i & 1 else -1 for i in range(m)] for x in cube]
        patterns = []
        restricted = []
        # Ascending ratios of the penalties are in reverse index order
        # in the displayed test panel. Enumerate the bounds by counts
        # of prescribed sign contributions, not bit-mask formulas.
        order = list(reversed(range(m)))
        for mask in masks(m, t):
            for v in cube:
                if (mask & v) == v:
                    patterns.append([x for x in cube if (mask & x) == v])
                    lo, hi = t, m - t
                    for j in range(1, m + 1):
                        forced0 = sum(1 for i in order[:j] if (mask >> i & 1) and not (v >> i & 1))
                        forced1 = sum(1 for i in order[-j:] if v >> i & 1)
                        lo = min(lo, t + j - 2 * forced0)
                        hi = max(hi, m - t - j + 2 * forced1)
                    restricted.append([x for x in patterns[-1] if lo <= x.bit_count() <= hi])
        counts = Counter()
        largest = 0
        for a, b, d in product((0, 1, 2, 4, 8, 16), (0, 1, 3, 6), range(4)):
            w = [1 + i * d // (m - 1) for i in range(m)]
            v = [w[i] * a * (b + 2 * i - m + 1) for i in range(m)]
            vals = [
                sum(c * x for c, x in zip(v, s)) - sum(c * x for c, x in zip(w, s)) ** 2
                for s in signs
            ]
            level = min(max(vals[x] for x in f) for f in patterns)
            high = {x for x in cube if vals[x] >= level}
            assert full(high, m, t)
            assert all(not high.isdisjoint(row) for row in restricted)
            rest = {x for x in cube if x not in high and all(x ^ (1 << j) not in high for j in range(m))}
            largest = max(largest, len(rest))
            if not full(rest, m, t):
                counts["incomplete"] += 1
                continue
            while rest:
                comp = [rest.pop()]
                for x in comp:
                    nxt = {y for y in rest if distance(x, y) <= 2}
                    rest -= nxt
                    comp.extend(nxt)
                assert not full(comp, m, t)
            counts["split"] += 1
        print(f"panel m={m} t={t} rows={len(restricted)} largest={largest} {dict(counts)}")


def check_corridor():
    m, t = 6, 3
    cube = range(1 << m)
    prefixes = [(1 << j) - 1 for j in range(m + 1)]
    near = [all(distance(x, p) <= t + 1 for p in prefixes) for x in cube]
    patterns = []
    for face in masks(m, t):
        for ones in cube:
            if (ones & face) != ones:
                continue
            zeros = face ^ ones
            lower = t - max(2 * (zeros & p).bit_count() - p.bit_count() for p in prefixes)
            upper = m - t + max(
                2 * (ones & ~p).bit_count() - m + p.bit_count() for p in prefixes
            )
            row = [x for x in cube if x & face == ones and lower <= x.bit_count() <= upper]
            assert row
            patterns.append(row)
    counts = Counter()
    for order in permutations(range(m)):
        mapping = [sum((x >> i & 1) << order[i] for i in range(m)) for x in cube]
        inv = [mapping.index(y) for y in cube]
        for delta in cube:
            if any(all(near[mapping[x] ^ delta] for x in row) for row in patterns):
                counts["forward"] += 1
            else:
                assert any(all(near[inv[y ^ delta]] for y in row) for row in patterns)
                counts["reverse_only"] += 1
    print("corridor m=6 t=3", len(patterns), dict(counts))


def check_odd_pairing():
    # Here B has fixed order. The cap center, relative signs and A's
    # target layer range independently over all possible choices.
    for m in (3, 5, 7, 9):
        t = m // 2
        cube = range(1 << m)
        prefixes = [(1 << j) - 1 for j in range(m + 1)]
        all_flips = (1 << m) - 1
        paired = []
        for x in cube:
            def anti(start):
                return all((x >> i) & 3 in (1, 2) for i in range(start, m - 1, 2))

            if ((x & 1) and anti(1)) or ((x >> (m - 1)) == 0 and anti(0)):
                assert max(distance(x, p) for p in prefixes) <= t + 1
                assert max(distance(x ^ all_flips, p) for p in prefixes) <= t + 2
                paired.append(x)
        count = 0
        for signs in cube:
            centers = [x for x in paired if distance(x, signs) in (t, t + 1)]
            for target in (t, t + 1):
                for p in cube:
                    assert any(distance(x, p) <= t + 1 or distance(x, signs) != target
                               for x in centers)
                    count += 1
        print("odd cap", m, count)


if __name__ == "__main__":
    check_moduli()
    check_signed_orders()
    check_caps()
    check_heterogeneous()
    check_panels()
    check_corridor()
    check_odd_pairing()
