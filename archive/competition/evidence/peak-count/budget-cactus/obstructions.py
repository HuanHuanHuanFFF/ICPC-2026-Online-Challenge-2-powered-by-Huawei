"""Direct finite checks on the exceptional square and small cactus blocks."""
from collections import Counter
from itertools import combinations, product
import json


def sample(t):
    # A state is (direction_i, direction_k, any other nonreference mismatch).
    counts = Counter()
    for vals in product((0, 1), repeat=5):
        a0, a1, b0, b1, other = vals
        actual = [(a0, b0, other), (a1, b0, other), (a0, b1, other), (a1, b1, other)]
        for mask in range(16):
            counts["square_choices"] += 1
            exc = [bool(mask >> h & 1) for h in range(4)]
            if any(exc[h] and not any(actual[h]) for h in range(4)):
                continue
            eff = [(0, 0, 0) if exc[h] else actual[h] for h in range(4)]
            # Restricted remote consistency. An extra mismatch is treated
            # as a single additional far vertex, opposite to the reference.
            if any(eff[h][c] != eff[h ^ bit][c] for h in range(4)
                   for bit, owner in ((1, 0), (2, 1)) for c in range(3) if c != owner):
                continue
            if any(exc[h] and exc[h ^ bit] and (not t or 3 not in (h, h ^ bit))
                   for h in range(4) for bit in (1, 2)):
                continue
            assert not exc[0]
            if len(set(eff)) == 1:
                counts["excluded_four_peak_faces"] += 1
                continue
            if a0 != a1 or b0 != b1:
                assert not any(exc)
                counts["real_trigger"] += 1
            elif not t:
                raise AssertionError((vals, mask))
            else:
                counts["only_at_top"] += 1
    return counts


def leaves(n, size=0, blocks=()):
    # Build representatives by appending an isolated component, a bridge, or
    # a leaf circle. Vertex labels record block order. Repetitions up to
    # isomorphism are kept. No graph matching routines are called.
    if size == n:
        yield blocks
        return
    yield from leaves(n, size+1, blocks)
    for count in range(1, n-size+1):
        new = tuple(range(size, size+count))
        for root in range(size):
            yield from leaves(n, size+count, blocks+((root,)+new,))


def check_graph(blocks, n, counts):
    # Enumerate the tiny fixed independent and pair subsets directly.
    full = (1 << n) - 1
    degree = [0] * n
    es = []
    for block in blocks:
        for u, v in zip(block, block[1:]+block[:1]):
            e = (1 << u) | (1 << v)
            if e not in es:
                es.append(e)
                degree[u] |= 1 << v
                degree[v] |= 1 << u
    subsets = [p for p in range(1 << n) if all(p & e != e for e in es)]
    a = max(p.bit_count() for p in subsets)
    b = n - a
    largest = [p for p in subsets if p.bit_count() == a]
    matching = []
    for size in range(n//2, -1, -1):
        for group in combinations(es, size):
            used = 0
            for e in group:
                used |= e
            if used.bit_count() == 2*size:
                matching.append((used, group))
        if matching:
            break
    counts["block_orders"] += 1
    if a % 2 == 0:
        if size != b-1:
            return
        for side in largest:
            outer = full ^ side
            if not any(neighbors == outer for neighbors in degree):
                continue
            choices = {used & outer for used, group in matching
                       if all((e & outer).bit_count() == 1 for e in group)}
            if all((outer ^ (1 << v)) in choices for v in range(n) if outer >> v & 1):
                counts["even_universal"] += 1
                assert sorted(x.bit_count() for x in degree if x) == [2, 2, 2]
    elif a >= 3 and size == b-2:
        unavoidable = full
        for used, group in matching:
            unavoidable &= used
        if not all(p & unavoidable == unavoidable for p in largest):
            return
        counts["odd_minimal_conditions"] += 1
        assert all(x.bit_count() != 1 for x in degree)
        terminal = [block for block in blocks if len(block) >= 3 and
                    sum(degree[v].bit_count() > 2 for v in block) <= 1]
        assert all(len(c) % 2 == 1 for c in terminal)
        assert any(not set(c) & set(d) for c, d in combinations(terminal, 2))
        found = False
        for inner in largest:
            exterior = full ^ inner
            pairs = []
            for j in range(n):
                if not (exterior >> j & 1) or (degree[j] & inner).bit_count() != 1:
                    continue
                i = (degree[j] & inner).bit_length() - 1
                if degree[i].bit_count() != 2:
                    continue
                u = (degree[i] ^ (1 << j)).bit_length() - 1
                pairs.append((i, j, u))
            for (i, j, u), (k, l, v) in combinations(pairs, 2):
                if len({i, j, k, l, u, v}) == 6 and not degree[j] >> l & 1:
                    found = True
        assert found, (n, blocks)
        if b == 4:
            assert len(blocks) == 2 and all(len(c) == 3 for c in blocks)


def main():
    counts = Counter()
    for n in range(2, 8):
        for blocks in leaves(n):
            check_graph(blocks, n, counts)
    for extra in [((0, 1, 2, 3, 4), (5, 6, 7, 8, 9, 10, 11)),
                  ((0, 1, 2), (3, 4, 5), (6, 7, 8), (9, 0), (9, 3), (9, 6))]:
        check_graph(extra, 12 if len(extra) == 2 else 11, counts)
    for a in range(3, 12, 2):
        t = a // 2
        for p in range(1 << a):
            for r in (t, t+1):
                for rest in range(1 << (a-1)):
                    if (rest ^ (p >> 1)).bit_count() != t:
                        continue
                    win = [(i, j) for i, j in product((0, 1), repeat=2)
                           if ((2*rest+i) ^ p ^ j).bit_count() == r]
                    assert set(win) in ({(0, 0), (1, 1)}, {(1, 0), (0, 1)})
                    assert any(i == 1 for i, j in win)
                    counts["balanced_faces"] += 1
    return json.dumps(dict(graph=counts, top=sample(True), below=sample(False)),
                      sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
