"""Single-corner deletion on fixed nonalternating task words up to eight positions."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations
from math import comb
import json


def words(n, prefix=()):
    if len(prefix) == n:
        yield prefix
    else:
        for j in range(max(prefix, default=-1)+2):
            if j in prefix and set(prefix[:prefix.index(j)]) & set(prefix[prefix.index(j)+1:]):
                continue
            yield from words(n, prefix+(j,))


def check(word, labels, counts):
    n, k = len(word), len(labels)
    # Assign a cyclic movement in the specified slots of each label.
    tag = [labels.index(v) if v in labels else -j-1 for j, v in enumerate(word)]
    seq = list(range(n))
    alt = seq[:]
    for i in range(k):
        group = [p for p, t in enumerate(tag) if t == i]
        for u, v in zip(group, group[1:]+group[:1]):
            alt[v] = u
    arcs = {}
    for p, (x, y) in enumerate(zip(tag, tag[1:])):
        if x != y:
            assert (x, y) not in arcs
            arcs[x, y] = p
    physical = {tuple(sorted(pair)) for pair in arcs if min(pair) >= 0}
    main = {(i, j) for i, j in physical if i % 2 == 0 and j == i+1}
    outer = {j for i, j in main}
    extra = {edge for edge in physical-main if outer & set(edge)}
    a = k - len(outer)
    # Exclude the first mixed word, not either parent.
    z = 1

    def order(mask):
        return [alt[p] if t >= 0 and mask >> t & 1 else p for p, t in enumerate(tag)]

    target = order(z)
    costs = [10000]*n
    for i in range(k):
        other = order(z ^ (1 << i))
        moved = [u for u in seq if other.index(u) > target.index(u)]
        assert moved
        costs[moved[0]] = 9999
    limit = sum((200000 + p)*costs[u] + 1 for p, u in enumerate(target))-1
    base = 250000 - 400*(a//2) - len(extra)//2
    weights = {}
    for i, j in sorted(main | extra):
        p = arcs.get((i, j), arcs.get((j, i)))
        for mask in range(1 << k):
            dest = order(mask)
            pair = tuple(dest[p:p+2])
            v = ((mask >> i) ^ (mask >> j)) & 1
            if (i, j) in main:
                v ^= ((z >> i) ^ (z >> j) ^ int(a == 1)) & 1
                v *= 400
            assert weights.setdefault(pair, v) == v
    for i in range(k):
        if any(i in edge for edge in main):
            continue
        want = 1 - (z >> i & 1)
        places = [p for (x, y), p in arcs.items() if x == i]
        if places:
            p = places[0]
            seen = set()
            for mask in range(1 << k):
                edge = tuple(order(mask)[p:p+2])
                if mask >> i & 1 == want and edge not in seen:
                    weights[edge] = weights.get(edge, 0) + 400
                    seen.add(edge)
        else:
            start = tag.index(i)
            forward = order(want << i)[start:]
            reverse = order((1-want) << i)[start:]
            own = set(zip(forward, forward[1:])) - set(zip(reverse, reverse[1:]))
            weights[min(own)] = 400
            counts["terminal_private"] += 1
    assert max(weights.values()) <= 500
    raw, recorded, intended = [], [], set()
    with localcontext() as ctx:
        ctx.prec = 55
        for x in range(1 << k):
            dest = order(x)
            assert sorted(dest) == seq
            total, tokens = 0, 200000
            for u in dest:
                total += tokens*costs[u]+1
                tokens += 1
            assert (total > limit) == (x == z)
            score = sum(weights.get(pair, 0) for pair in zip(dest, dest[1:]))
            if score // 400 == a // 2:
                intended.add(x)
            raw.append(score)
            val = D(100)*(base+score)/(base+100000*(n-1))
            val *= (-D(total)/limit - D(score)/250000).exp()
            recorded.append(val.quantize(D("0.0000000001")))
        for i, j in combinations(range(k), 2):
            mixed = raw[0] - raw[1 << i] - raw[1 << j] + raw[(1 << i) | (1 << j)]
            assert bool(mixed) == ((i, j) in main | extra)
    observed = {x for x in range(1 << k) if x != z and
                all((x ^ (1 << i)) == z or recorded[x] > recorded[x ^ (1 << i)] for i in range(k))}
    assert observed == intended and len(observed) == 2**len(outer)*comb(a, a//2)
    counts["words"] += 1
    counts["all_angles"] += len(raw)
    counts["multislot"] += any(tag.count(i) > 2 for i in range(k))
    counts["cases_with_weak_terms"] += bool(extra)


def main():
    counts = Counter()
    for n in range(4, 9):
        for w in words(n):
            labels = [i for i in sorted(set(w)) if w.count(i) > 1]
            if len(labels) >= 2:
                check(w, labels, counts)
    return json.dumps(counts, sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
