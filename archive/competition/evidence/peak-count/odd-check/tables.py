"""Fixed enumeration for a=3, k<=6. Bit i is the orientation of block i (zero-based)."""
from collections import Counter
from itertools import combinations, product
import json


def independent(k, links):
    chosen = []
    for i in range(k):
        if i == 0 or not links & (1 << (i-1)) or i-1 not in chosen:
            chosen.append(i)
    return tuple(chosen)


def subwords(vertices):
    return [sum(bit << i for bit, i in zip(values, vertices))
            for values in product(range(2), repeat=len(vertices))]


def candidates(k, chosen):
    """Only use the missing corner of each three-dimensional slice."""
    external = [i for i in range(k) if i not in chosen]
    ivals, yvals = subwords(chosen), subwords(external)
    for parity in range(2):
        same = [x for x in range(1 << k) if x.bit_count() % 2 == parity]
        plane = sum(1 << x for x in same)
        options = [[x for x in ivals if (x|y).bit_count() % 2 == parity] for y in yvals]
        for drop in product(*options):
            if k == 6 and len(set(drop)) != 8:
                continue  # the complementary three coordinates are also independent
            yield plane ^ sum(1 << (x|y) for x, y in zip(drop, yvals))


def pair_requirements(k, links):
    nbr = [0]*k
    for i in range(k-1):
        if links & (1 << i):
            nbr[i] |= 1 << (i+1)
            nbr[i+1] |= 1 << i
    events = []
    for i, j in combinations(range(k), 2):
        if nbr[i] & (1 << j):
            continue
        both = (1 << i)|(1 << j)
        for x in range(1 << k):
            if x & (1 << i):
                continue
            # Both peaks 00,11 force opposite quality signs. 01,10 force identical signs.
            events.append(((1 << x)|(1 << (x ^ both)), (i, x & nbr[i]), (j, x & nbr[j]),
                           1 ^ (x >> j & 1)))
    return events


def consistent(peaks, events):
    # An auxiliary sign for each possible one-block quality difference at its neighbors.
    related = {}
    for two, i, j, difference in events:
        if peaks & two == two:
            related.setdefault(i, []).append((j, difference))
            related.setdefault(j, []).append((i, difference))
    signs = {}
    for i in related:
        if i in signs:
            continue
        todo = [(i, 0)]
        while todo:
            v, value = todo.pop()
            if v in signs:
                if signs[v] != value:
                    return False
                continue
            signs[v] = value
            todo.extend((u, value ^ d) for u, d in related[v])
    return True


def proposals(k, links, chosen):
    external = [i for i in range(k) if i not in chosen]
    choices = [[None]+[j for j in external if abs(i-j) == 1 and links & (1 << min(i, j))]
               for i in chosen]
    for owners in product(*choices):
        exc = [j for j in external if owners.count(j) != 1]
        if len(exc) > 1:
            continue
        for orientation in range(8):
            terms = [(i, j, orientation >> t & 1) for t, (i, j) in enumerate(zip(chosen, owners))]
            if exc:
                terms.append((exc[0], None, 1))
            yield terms, 1+len(exc), ('all_single_owners' if not exc else
                                    'exception_'+str(owners.count(exc[0])))


def evaluate(k, terms, target):
    peaks = 0
    for x in range(1 << k):
        h = sum((x >> i & 1) ^ (0 if j is None else x >> j & 1) ^ s for i, j, s in terms)
        if h == target:
            peaks |= 1 << x
    return peaks


def folded(k, links):
    """All disjoint allowed neighboring pairs, both middle layers, all sign choices."""
    result = set()
    for m in (k-3, k-4):
        if m < 0:
            continue
        for family in combinations([i for i in range(k-1) if links & (1 << i)], m):
            paired = {j for i in family for j in (i, i+1)}
            if len(paired) != 2*m:
                continue
            features = [(i, i+1) for i in family]+[(i, None) for i in range(k) if i not in paired]
            for signs in product(range(2), repeat=len(features)):
                terms = [(i, j, x) for (i, j), x in zip(features, signs)]
                for target in {len(terms)//2, (len(terms)+1)//2}:
                    result.add(evaluate(k, terms, target))
    return result


def graphs():
    for k in range(3, 7):
        for links in range(1 << (k-1)):
            i = independent(k, links)
            if len(i) == 3:
                yield k, links, i


def check(k, links, chosen):
    all_sets = set(candidates(k, chosen))
    events = pair_requirements(k, links)
    passed = {x for x in all_sets if consistent(x, events)}
    made = {}
    reps = 0
    for terms, target, kind in proposals(k, links, chosen):
        p = evaluate(k, terms, target)
        reps += 1
        made[p] = kind
    match = folded(k, links)
    physical = folded(k, (1 << (k-1))-1)
    assert all(x.bit_count() == 3*(1 << (k-3)) for x in passed | set(made))
    return dict(k=k, seams=''.join(str(links >> j & 1) for j in range(k-1)),
                independent=[i+1 for i in chosen], initial=len(all_sets), necessary=len(passed),
                constructions=reps, distinct_constructed=len(made), types=dict(Counter(made.values())),
                folded=len(match), beyond_prescribed_pairs=len(passed-match),
                beyond_any_neighbor_pairs=len(passed-physical),
                unclassified=list(map(hex, sorted(passed-set(made)))),
                rejected_constructions=list(map(hex, sorted(set(made)-passed))),
                peak_tables=list(map(hex, sorted(passed))))


if __name__ == "__main__":
    print(json.dumps([check(*g) for g in graphs()], indent=2))
