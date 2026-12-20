"""Eight positions. A mask of 256 signs checks all relative flips at once."""

from itertools import permutations

from check import masks

M, T = 8, 4
cube = range(1 << M)
ALL = (1 << len(cube)) - 1
prefixes = [(1 << j) - 1 for j in range(M + 1)]
near = [x for x in cube if all((x ^ p).bit_count() <= T + 1 for p in prefixes)]
shifts = [sum(1 << (x ^ y) for x in near) for y in cube]


def patterns():
    rows = []
    for face in masks(M, T):
        for ones in cube:
            if face & ones != ones:
                continue
            zeros = face ^ ones
            low = T - max(2 * (zeros & p).bit_count() - p.bit_count() for p in prefixes)
            high = T + max(2 * (ones & ~p).bit_count() - M + p.bit_count() for p in prefixes)
            row = [x for x in cube if x & face == ones and low <= x.bit_count() <= high]
            rows.append(row)
    return sorted(rows, key=len)


def consequences():
    implications = []
    for x in cube:
        witnesses = [x ^ p for p in prefixes if (x ^ p).bit_count() > T]
        sets = [[y for y in cube if (y ^ x) & bad == 0] for bad in witnesses]
        together = [y for y in cube if y != x and all(y in q for q in sets)]
        if together:
            implications.append((x, together))
    return implications


def exclude(low, remaining, rows):
    for row in rows:
        covered = remaining
        for x in row:
            covered &= low[x]
            if not covered:
                break
        remaining ^= covered
        if not remaining:
            break
    return remaining


def transform(order):
    perm = [0] * len(cube)
    for i, j in enumerate(order):
        for x in range(1 << i):
            perm[x | (1 << i)] = perm[x] | (1 << j)
    return perm


balls = [sum(1 << y for y in cube if (x ^ y).bit_count() <= 1) for x in cube]


def propagate(left, right, mapping, rows):
    for row in rows:
        must = ALL
        for x in row:
            if x not in left:
                must &= balls[mapping[x]]
                if not must:
                    break
        if must == ALL:
            return True
        while must:
            bit = must & -must
            right.add(bit.bit_length() - 1)
            must ^= bit
    return False


def cross_conflict(perm, bit, low, rows):
    delta = bit.bit_length() - 1
    ab = [x ^ delta for x in perm]
    ba = [0] * len(cube)
    for x, y in enumerate(ab):
        ba[y] = x
    left = {x for x in cube if low[x] & bit}
    right = {ab[x] for x in near}
    old = -1
    while old != len(left) + len(right):
        old = len(left) + len(right)
        if propagate(left, right, ab, rows) or propagate(right, left, ba, rows):
            return True
    return False


def main():
    rows = patterns()
    implications = consequences()
    after1 = after2 = after3 = 0
    first = None
    for order in permutations(range(M)):
        perm = transform(order)
        low = [shifts[k] for k in perm]
        remaining = exclude(low, ALL, rows)
        after1 += remaining.bit_count()
        if order == tuple(range(M)):
            assert (remaining >> 143) & 1
        if not remaining:
            continue
        for x, group in implications:
            if low[x] & remaining:
                for y in group:
                    low[y] |= low[x]
        remaining = exclude(low, remaining, rows)
        after2 += remaining.bit_count()
        while remaining:
            bit = remaining & -remaining
            if not cross_conflict(perm, bit, low, rows):
                after3 += 1
                if first is None:
                    first = (order, bit.bit_length() - 1)
            remaining ^= bit
    print("8! x 256 signed relative orders", 40320 * 256)
    print("rows", len(rows), "nontrivial implications", len(implications))
    print("unresolved after each step", after1, after2, after3)
    assert first is None and after3 == 0


if __name__ == "__main__":
    main()
