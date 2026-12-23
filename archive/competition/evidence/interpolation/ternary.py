"""Verification for a fixed ternary family only. Python 3.11+, no dependencies."""
from collections import Counter
from decimal import Decimal, getcontext
from hashlib import sha256
from itertools import product
from pathlib import Path
import json

getcontext().prec = 56
ROOT = Path(__file__).resolve().parent
B = 10**15


def size(h):
    return (3 ** (h+1) - 1) // 2


def layout(h, i=0):
    yield i
    if h:
        for j in range(3):
            yield from layout(h-1, i+1+j*size(h-1))
    yield i


class Instance:
    def __init__(self, h):
        self.labels = list(layout(h))
        n = self.n = len(self.labels)
        self.k = n // 2
        self.spots = [tuple(t for t, y in enumerate(self.labels) if x == y)
                      for x in range(self.k)]
        self.pairs = {a: b for i, j in self.spots for a, b in ((i, j), (j, i))}
        self.good = {(word[t], word[t+1])
                     for word in (self.word(0), self.word(2**self.k-1))
                     for t in range(n-1)}
        assert len(self.good) == 2*(n-1)
        assert all(i != j for i, j in self.good)
        assert len(set(zip(self.labels, self.labels[1:]))) == n-1

    def word(self, m):
        return tuple(self.pairs[t] if m >> x & 1 else t for t, x in enumerate(self.labels))

    def data(self):
        n = self.n
        yield f"{n} 1 {B}"
        for _ in range(n):
            yield "0 0 1 1"
        for risk in (False, True):
            for i in range(n):
                yield " ".join(str(int(i != j and (i, j) not in self.good)
                                   if risk else 100 * int((i, j) in self.good)) for j in range(n))
        yield "0"
        for x in self.labels:
            i, j = self.spots[x]
            yield f"{i+1} {j+1}"

    def input(self):
        return ("\n".join(self.data())+"\n").encode("ascii")

    def test(self, mask):
        perm = self.word(mask)
        assert sorted(perm) == list(range(self.n))
        assert all(self.spots[self.labels[x]][0] <= s <= self.spots[self.labels[x]][1]
                   for s, x in enumerate(perm))
        broken = sum(e not in self.good for e in zip(perm, perm[1:]))
        assert broken == sum((mask >> a ^ mask >> b) & 1
                             for a, b in zip(self.labels, self.labels[1:]))
        assert broken % 2 == 0
        return broken // 2

    def points(self, b):
        return Decimal(100) * (self.n-1-2*b)/(self.n-1) * (
            -Decimal(self.n)/B-Decimal(2*b)/500).exp()

    def count_by_windows(self):
        # Enumerate all placements directly by window, rejecting expired tasks.
        win = [self.spots[x] for x in self.labels]

        def rec(s, remaining):
            if s == self.n:
                return 1
            due = [i for i in remaining if win[i][1] == s]
            if len(due) > 1:
                return 0
            return sum(rec(s+1, remaining-{i}) for i in (due or remaining) if win[i][0] <= s)

        return rec(0, set(range(self.n)))


def majority(h, m, p=0):
    if not h:
        return (m >> p) & 1
    return int(sum(majority(h-1, m, p+1+i*size(h-1)) for i in range(3)) >= 2)


def transitions(h, b, inst):
    # All pairs in the low-seam sublevel. Check that each has a homogeneous
    # opposing complete subtree, not only that its Hamming distance is large.
    states = [[], []]
    for m in range(2**inst.k):
        if inst.test(m) <= b:
            states[majority(h, m)].append(m)
    islands = [((1 << size(h-b))-1) << i for i in roots(h, b)]
    min_count = 0
    for a in states[0]:
        for c in states[1]:
            assert any((a & w) == 0 and (c & w) == w for w in islands)
            if (a ^ c).bit_count() == size(h-b):
                min_count += 1
    return [len(states[0])+len(states[1]), min_count]


def roots(h, b, p=0):
    if b == 0:
        yield p
    else:
        for i in range(3):
            yield from roots(h-1, b-1, p+1+i*size(h-1))


def walk(h, b, p=0):
    if not b:
        yield (2**size(h)-1) << p
        return
    yield 1 << p
    for i in range(3):
        yield from walk(h-1, b-1, p+1+i*size(h-1))


def walk_profile(h, b, inst):
    m = 0
    old = inst.word(0)
    loss = []
    jumps = []
    for delta in walk(h, b):
        assert not m & delta and delta.bit_count() <= size(h-b)
        m ^= delta
        new = inst.word(m)
        loss.append(inst.test(m))
        jumps.append(len(set(zip(old, old[1:])) - set(zip(new, new[1:]))))
        old = new
    assert m == (1 << inst.k) - 1 and max(loss) == b
    # When only individual leaves fit (b=h), moving a non-root internal
    # label breaks four arcs, even though a leaf itself breaks only three.
    assert max(jumps) == max(2*size(h-b)+(1 if b else -1), 4 if h >= 2 else 0)
    return len(loss), max(jumps)


def update(tab, k, d, n):
    entry = tab.get(k)
    if entry is None or d < entry[0]:
        tab[k] = (d, n)
    elif d == entry[0]:
        tab[k] = (d, n + entry[1])


def pair_counts(height):
    # Independent two-word generating series, truncated above 8 seams.
    # At each coefficient keep just the smallest exponent of the variable
    # counting changed nodes and the integer coefficient at that exponent.
    colors = list(product(range(2), repeat=2))
    table = {(x, y, x, y, 0, 0): (int(x != y), 1) for x, y in colors}
    yield table
    for _ in range(height):
        new = {}
        for root, other in colors:
            pairs = {(root, other, 0, 0, 0, 0): (int(root != other), 1)}
            for _ in range(3):
                out = {}
                for (a, c, v, w, p, q), (d0, t0) in pairs.items():
                    for (u, z, x, y, s, t), (d1, t1) in table.items():
                        i = p+s+(a != u)
                        if i > 2 * height:
                            continue
                        j = q+t+(c != z)
                        if j <= 2*height:
                            update(out, (u, z, v+x, w+y, i, j), d0+d1, t0*t1)
                pairs = out
            for (a, c, v, w, p, q), (d, cnt) in pairs.items():
                i, j = p+(a != root), q+(c != other)
                if max(i, j) <= 2*height:
                    update(new, (root, other, int(v >= 2), int(w >= 2), i, j), d, cnt)
        table = new
        yield new


def layers(h):
    poly = [2]
    for _ in range((size(h)-1)//3):
        dst = [0]*(len(poly)+2)
        for j, val in enumerate(poly):
            dst[j] += val
            dst[j+1] += 6*val
            dst[j+2] += val
        poly = dst
    return poly


def run():
    summary = []
    for h, table in enumerate(pair_counts(4)):
        inst = Instance(h)
        counted = Counter()
        for (_, _, _, _, i, j), (d, n) in table.items():
            if d == 0:
                assert i == j
                counted[i//2] += n
        hist = layers(h)
        assert all(x == counted[i] for i, x in enumerate(hist[:h+1]))
        if h <= 2:
            assert inst.count_by_windows() == 2**inst.k
            actual = Counter(inst.test(m) for m in range(2**inst.k))
            assert list(map(actual.__getitem__, range(len(hist)))) == hist
        for b in range(h+1):
            cross = [(d, n) for (_, _, x, y, i, j), (d, n) in table.items()
                     if (x, y) == (0, 1) and max(i,j) <= 2*b]
            threshold = min(d for d, _ in cross)
            ways = sum(n for d, n in cross if d == threshold)
            assert threshold == size(h-b)
            assert ways == (8*28**(b-1) if b else 1)
            total = sum(hist[:b+1])
            if h <= 2:
                assert transitions(h, b, inst) == [total, ways]
            count, broken = walk_profile(h, b, inst)
            summary.append(dict(h=h, n=inst.n, sha256=sha256(inst.input()).hexdigest(),
                                cap_seams=2*b, min_pairs=threshold, min_lost_arcs=broken,
                                steps=count, permitted=total, critical_pairs=ways,
                                loss=str(inst.points(0)-inst.points(b))))
        print('h', h, 'ok')
    (ROOT/"ternary.json").write_bytes((json.dumps(summary, indent=2)+"\n").encode())


if __name__ == "__main__":
    run()
