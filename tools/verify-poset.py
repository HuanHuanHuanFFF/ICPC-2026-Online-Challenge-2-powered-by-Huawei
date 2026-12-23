"""Exhaust the eight-element witness, including every induced subposet. Python 3.9+."""
from itertools import combinations
from collections import Counter

edges = {(144, 1), (8, 1), (1, 11), (1, 110), (1, 86),
         (144, 3), (3, 110), (8, 7), (7, 86)}
points = sorted({x for pair in edges for x in pair})
lt = edges.copy()
for k in points:
    lt |= {(a, b) for a, x in lt for y, b in lt if x == y == k}
assert len(lt) == 15 and all(x != y for x, y in lt)


def subsets(points):
    for k in range(1, len(points) + 1):
        for part in combinations(points, k):
            yield frozenset(part)


def check(V):
    # Restrict the order first. Deleting points can create new covers.
    covers = {(a, b) for a, b in lt if a in V and b in V and
              not any((a, x) in lt and (x, b) in lt for x in V)}
    mins = V - {b for a, b in covers}
    maxs = V - {a for a, b in covers}

    def paths(a):
        if a in maxs:
            yield {a}
        for x, y in covers:
            if x == a:
                for rest in paths(y):
                    yield {a} | rest

    chains = [c for x in mins for c in paths(x)]
    order = len(mins) + len(maxs) + len(covers)
    chain = len(V) + len(chains)
    delta = chain - order
    antichains = [A for A in subsets(V)
                  if not any(a in A and b in A for a, b in lt)]
    maximal = [A for A in antichains if not any(A < B for B in antichains)]
    failures = []
    for A in antichains:
        counts = [sum(x in c for c in chains) for x in sorted(A)]
        rhs = sum(counts) - len(A)
        missed = sum(not (A & c) for c in chains)
        assert rhs + missed == len(chains) - len(A) >= delta
        if A in maximal and rhs < delta:
            failures.append((sorted(A), rhs, missed))
    if len(V) == 8:
        assert edges == covers and {len(c) for c in chains} == {3}
        assert (len(chains), order, chain, delta) == (8, 14, 16, 2)
        assert max(map(len, antichains)) == 3 and len(maximal) == 8
        assert failures == [([3, 7, 11], 1, 4)]
        print(dict(order=order, chain=chain, gap=delta, violations=failures))
    else:
        assert not failures
    return len(maximal)


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O to enable assertions')
    totals = Counter()
    for V in subsets(points):
        totals[len(V)] += check(V)
    assert sum(totals.values()) - totals[8] == 728
    print('Maximal antichains by induced size:', dict(totals))
    print('No violation on the 254 nonempty proper restrictions of this witness.')
