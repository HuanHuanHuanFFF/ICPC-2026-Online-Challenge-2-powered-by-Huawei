"""Independent physical readout of the specified complete ternary family."""
from functools import cache
from itertools import combinations, product


def size(h):
    return (3**(h+1)-1)//2


class Tree:
    def __init__(self, h):
        self.h = h
        self.keys = sorted(p for i in range(h+1) for p in product(range(3), repeat=i))
        self.bit = {p: 1 << i for i, p in enumerate(self.keys)}
        self.sub = {p: sum(self.bit[u] for u in self.keys if u[:len(p)] == p) for p in self.keys}
        self.all = self.sub[()]
        slots = []

        def build(node):
            slots.append(self.bit[node].bit_length()-1)
            if len(node) < h:
                for i in range(3):
                    build(node+(i,))
            slots.append(self.bit[node].bit_length()-1)

        build(())
        self.k = len(self.keys)
        self.n = len(slots)
        assert self.k == size(h) and self.n == 2*self.k
        self.slots = slots
        self.pairs = list(zip(slots, slots[1:]))
        assert len(set(self.pairs)) == self.n-1
        self.lo = [slots.index(i) for i in range(self.k)]
        self.hi = [self.n-1-slots[::-1].index(i) for i in range(self.k)]
        self.endpoints = set()
        for state in (0, self.all):
            order = self.order(state)
            self.endpoints.update(zip(order, order[1:]))
        self.ring = {}
        for p in self.keys:
            if len(p) < h:
                points = (p, p+(0,), p+(1,), p+(2,), p)
                ids = [self.bit[q].bit_length()-1 for q in points]
                self.ring[p] = [self.pairs.index(x) for x in zip(ids, ids[1:])]

    def order(self, state):
        # Physical ids are zero-based internally. Each label has slots lo[i], hi[i].
        return [2*i+(((state >> i) & 1) ^ (j == self.hi[i])) for j, i in enumerate(self.slots)]

    @cache
    def read(self, state):
        order = self.order(state)
        assert sorted(order) == list(range(self.n))
        fee, tokens = 0, 1
        actual = 0
        for j, task in enumerate(order):
            assert self.lo[task//2] <= j <= self.hi[task//2]
            fee += tokens
            if task & 1 and j == self.lo[task//2]:
                actual |= 1 << (task//2)
        assert fee == self.n <= 10**15 and actual == state
        bad = 0
        gain = risk = 0
        for i, edge in enumerate(zip(order, order[1:])):
            if edge in self.endpoints:
                gain += 100
            else:
                bad |= 1 << i
                risk += 1
        assert risk % 2 == 0 and gain == 100*(self.n-1-risk)
        votes = {}
        for p in reversed(self.keys):
            if len(p) == self.h:
                votes[p] = int(bool(actual & self.bit[p]))
            else:
                votes[p] = int(sum(votes[p+(i,)] for i in range(3)) >= 2)
        return risk//2, votes[()], bad

    def sweep(self, p, b):
        """A fixed prescribed order, bundling depth b into atomic subtrees."""
        if len(p) == b:
            return [self.sub[p]]
        return [self.bit[p]]+[piece for j in range(3) for piece in self.sweep(p+(j,), b)]

    def local_pivots(self, p, focus):
        """Pairs of bad physical seams that certify opposite sibling votes at unit cost."""
        sides = [j for j in range(3) if j != focus]
        terms = []
        for root in [p]+[p+(j,) for j in sides]:
            if root not in self.ring:
                continue
            for i, j in combinations(range(4), 2):
                # One ring is the only nonconstant one in the package.
                colors = [int(i <= slot < j) for slot in range(3)]
                if root == p:
                    pivot = colors[sides[0]] != colors[sides[1]]
                else:
                    pivot = sum(colors) >= 2
                if pivot:
                    terms.append((1 << self.ring[root][i]) | (1 << self.ring[root][j]))
        return terms

    def witness(self, path, exact_shell=False):
        """Return the degree certificate for a known uniform subtree flip."""
        b = len(path)
        upper = [self.local_pivots(path[:i], path[i]) for i in range(b-1)]
        ring = self.ring[path[:-1]]
        last = path[-1]
        if last == 1:
            bottom = None if exact_shell else (1 << ring[0]) | (1 << ring[3])
        else:
            bottom = 1 << ring[2 if last == 0 else 1]

        def evaluate(bad):
            value = 1 if bottom is None else (bottom & bad).bit_count()
            for table in upper:
                value *= sum(mask & bad == mask for mask in table)
            return value

        return evaluate

    def proposed(self, path):
        """A proposed directed 0-to-1 subtree flip, without conditioning on the outcome."""
        upper = [self.local_pivots(path[:i], path[i]) for i in range(len(path)-1)]
        low = self.ring[path[:-1]]
        last = path[-1]
        if upper:
            # On a unit-cost package the label before its first bad seam has the
            # parent's orientation. The active child may lie between the two cuts.
            q = path[:-2]
            active = path[-2]
            root_ring = self.ring[q]
            sign_table = {}
            for pair in upper[-1]:
                first = (pair & -pair).bit_length()-1
                second = pair.bit_length()-1
                left_label = self.pairs[first][0]
                negate = (first in root_ring and
                          root_ring.index(first) <= active < root_ring.index(second))
                sign_table[pair] = (left_label, int(negate))

        def evaluate(state, bad):
            prefix = 1
            for table in upper[:-1]:
                prefix *= sum(mask & bad == mask for mask in table)
            if last == 1:
                bits = int(bool(bad & (1 << low[0]))) ^ int(bool(bad & (1 << low[3])))
                return prefix*bits*(sum(mask & bad == mask for mask in upper[-1]) if upper else 1)
            adjacent = low[2 if last == 0 else 1]
            if not (bad & (1 << adjacent)):
                return 0
            lateral = path[:-1]+(2-last,)
            outer_color = int(bool(state & self.bit[lateral]))
            if not upper:
                return int(outer_color == int(bool(state & self.bit[()])))
            total = 0
            for mask, (index, negate) in sign_table.items():
                if mask & bad == mask:
                    total += ((state >> index & 1) ^ negate) == outer_color
            return prefix*total

        return evaluate
