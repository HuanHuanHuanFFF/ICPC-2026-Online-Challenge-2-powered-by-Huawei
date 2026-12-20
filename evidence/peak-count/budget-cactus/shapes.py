"""Fixed six-switch audit. Tests only necessary consequences of actual peaks."""
from collections import Counter, defaultdict
from itertools import combinations, product
import json


def linear(nbr, pref, signs):
    basis = [1 << j for j in range(6)] + [(1 << i) + (1 << j) for i, j in combinations(range(6), 2)
                                          if nbr[i] >> j & 1]
    def diff(a, b):
        return tuple(int((a & m) == m) - int((b & m) == m) for m in basis)
    def flip(v):
        return tuple(-x for x in v)
    forms = {}
    for (i, pattern), neg in signs.items():
        if i < 0:
            continue
        v = diff(pattern | (1 << i), pattern)
        forms[flip(v) if neg else v] = (i, pattern, "sign")
        bases = [x for x in range(64) if not x >> i & 1 and x & nbr[i] == pattern and (x, i) in pref]
        for x, y in product(bases, repeat=2):
            if pref[x, i] != 0 or pref[y, i] != 1:
                continue
            v = diff(x, y)
            forms[flip(v) if neg else v] = (i, x, y)
    for v in forms:
        if flip(v) in forms:
            return "linear_2"
    pairs = {}
    for u, v in combinations(forms, 2):
        s = tuple(x+y for x, y in zip(u, v))
        if flip(s) in forms:
            return "linear_3"
        pairs[s] = u, v
    for z in pairs:
        if flip(z) in pairs:
            return "linear_4"
    return None


def sign_constraints(vectors, yset, zset, joined, examples):
    nbr = [(16 if yset >> i & 1 else 0) | (32 if zset >> i & 1 else 0) for i in range(4)]
    nbr += [yset | (32 if joined else 0), zset | (16 if joined else 0)]
    eff = vectors[:3] + (0,)
    peaks = {x for x in range(64) if ((x & 15) ^ eff[x >> 4]).bit_count() == 2}
    lower = {x for x in range(64) if any((x | p) == p for p in peaks)}
    sig = lambda x, i: (i, x & nbr[i])
    pref = {(x, i): int((x | (1 << i)) in peaks)
            for x in lower for i in range(6)
            if x ^ (1 << i) in lower and (x in peaks or x ^ (1 << i) in peaks)}
    graph = defaultdict(list)
    source = (-1, -1)

    def attach(a, b, diff):
        graph[a].append((b, diff))
        graph[b].append((a, diff))

    for z, p in enumerate(vectors):
        for i in range(4):
            attach(source, sig(z << 4, i), p >> i & 1)
    for (x, i), first in pref.items():
        for j in range(6):
            if i != j and not x >> j & 1 and not nbr[i] >> j & 1:
                if pref.get((x ^ (1 << j), i), first) != first:
                    attach(sig(x, i), sig(x, j), first ^ 1)
    for i, j in combinations(range(6), 2):
        hold = nbr[i] | nbr[j] | (1 << i) | (1 << j)
        grouped = defaultdict(set)
        for x in lower:
            if (x, i) in pref and (x, j) in pref:
                grouped[x & hold].add((pref[x, i], pref[x, j]))
        for x, pairs in grouped.items():
            for a, b in pairs:
                if (1-a, 1-b) in pairs:
                    attach(sig(x, i), sig(x, j), a ^ b)
    forced = {source: 0}
    todo = [source]
    while todo:
        a = todo.pop()
        for b, diff in graph[a]:
            if b in forced:
                if forced[b] != forced[a] ^ diff:
                    return "comparison"
            else:
                forced[b] = forced[a] ^ diff
                todo.append(b)
    for i in range(6):
        known = [(x, v) for (j, x), v in forced.items() if i == j]
        for j in range(i):
            delta = set()
            for u, v in ((i, j), (j, i)):
                for (t, x), s in forced.items():
                    if t == u and not x >> v & 1:
                        h = forced.get((u, x | (1 << v)), s)
                        if s != h:
                            delta.add(h-s)
            if len(delta) > 1:
                return "mixed_orientation"
        sums = [set(), set()]
        for (x, s), (y, t) in combinations(known, 2):
            if s == t:
                sums[s].add((x & y, x | y))
        if sums[0] & sums[1]:
            return "affine"
    for tri in combinations(range(6), 3):
        if not all(nbr[i] >> j & 1 for i, j in combinations(tri, 2)):
            continue
        mask = sum(1 << i for i in tri)
        for base in range(64):
            if base & mask:
                continue
            face = [base | q for q in range(64) if not q & ~mask]
            if any(x not in lower for x in face):
                continue
            side = [x for x in face if x in peaks]
            if len(side) != 4:
                continue
            count = Counter()
            for x in side:
                signs = [forced.get(sig(x, i)) for i in tri]
                if None not in signs:
                    high = [s ^ (x >> i & 1) for s, i in zip(signs, tri)]
                    if len(set(high)) == 1:
                        count[high[0]] += 1
            if any(v >= 3 for v in count.values()):
                return "majorization"
    excluded = linear(nbr, pref, forced)
    if excluded:
        return excluded
    examples.append(vectors)
    return "survived"


def classify(p, q, both, joined):
    yset = (1 << (p+both))-1
    zset = ((1 << (p+q+both))-1) ^ ((1 << p)-1)
    options = []
    for i in range(4):
        variables = (1 if yset >> i & 1 else 0) + (2 if zset >> i & 1 else 0)
        possibilities = []
        for truth in range(16):
            if truth in (6, 9):
                continue
            if all((truth >> y & 1) == (truth >> (y & variables) & 1) for y in range(4)):
                possibilities.append(truth)
        options.append(possibilities)
    seen = []
    regular = set()
    counts = Counter()
    for table in product(*options):
        true = tuple(sum((f >> code & 1) << j for j, f in enumerate(table)) for code in range(4))
        if all(f in (0, 15, 3, 12, 5, 10) for f in table):
            regular.add(tuple(min(v, 15-v) for v in true))
        if true[3] in (0, 15):
            continue
        effective = true[:3] + (0,)
        if all(v.bit_count() % 2 == code.bit_count() % 2 for code, v in enumerate(effective)):
            seen.append(true)
    witnesses = []
    for true in seen:
        value = tuple(min(v, 15-v) for v in true[:3] + (0,))
        if value in regular:
            counts["already_single_owner"] += 1
            continue
        outcome = sign_constraints(true, yset, zset, joined, witnesses)
        counts[outcome] += 1
    return dict(left_only=p, right_only=q, shared=both, outer_edge=joined,
                max_degree=max(p+both+joined, q+both+joined, 2), candidates=len(seen),
                results=counts, surviving_examples=witnesses[:8])


def main():
    rows = []
    for common in (0, 1, 2):
        for p in range(5-common):
            for q in range(p, 5-common-p):
                if p+common == 0 or p+q+common < 2:
                    continue
                for edge in range(2 if common < 2 else 1):
                    rows.append(classify(p, q, common, edge))
    return json.dumps(rows, sort_keys=True, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
