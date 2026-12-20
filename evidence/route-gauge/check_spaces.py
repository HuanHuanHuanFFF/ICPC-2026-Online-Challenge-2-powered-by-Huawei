"""Exact labelled-permutation checks for the route gauge note, standard Python."""
from collections import Counter
from itertools import combinations, permutations
from math import gcd
from random import Random


def basis(rows):
    """Integer, fraction-free elimination. The rows span a Q-vector space."""
    pivots = {}
    for row in rows:
        while True:
            j = next((i for i, x in enumerate(row) if x), None)
            if j is None:
                break
            if j not in pivots:
                g = gcd(*row)
                if row[j] < 0:
                    g = -g
                pivots[j] = tuple(x // g for x in row)
                break
            old = pivots[j]
            a, b = old[j], row[j]
            row = tuple(a * x - b * y for x, y in zip(row, old))
    return tuple(pivots.values())


def rank(rows):
    return len(basis(rows))


class Readings:
    def __init__(self, n):
        self.n = n
        self.edges = list(permutations(range(n), 2))
        self.pairs = list(combinations(range(n), 2))
        self.a = len(self.edges)
        self.m = len(self.pairs)
        self.cols = 1 + self.a + self.m
        # Direct route equations, unrelated to the block calculation below.
        self.routes = []
        for p in permutations(range(n)):
            adj = set(zip(p, p[1:]))
            mask = sum(1 << self.edges.index(e) for e in adj)
            signed = tuple(1 if p.index(i) < p.index(j) else -1 for i, j in self.pairs)
            row = (1,) + tuple(int(e in adj) for e in self.edges) + signed
            self.routes.append((mask, row))

    def rows(self, marks):
        return (row for used, row in self.routes if marks & used)

    def mask(self, edges):
        return sum(1 << self.edges.index(e) for e in edges)

    def block(self, edge):
        # The equation in this check is c + sum W + sum D = 0, D skew.
        i, j = edge
        units = [tuple(int(a == b) for a in range(self.cols)) for b in range(self.cols)]

        def W(e):
            return units[1 + self.edges.index(e)]

        def D(a, b):
            v = units[1 + self.a + self.pairs.index((min(a, b), max(a, b)))]
            return v if a < b else tuple(-x for x in v)

        def add(*vectors):
            return tuple(map(sum, zip(*vectors)))

        def times(k, v):
            return tuple(k * x for x in v)

        const = add(units[0], W(edge), D(i, j))
        nodes = [(i, j)] + [(v,) for v in range(self.n) if v != i and v != j]

        def arc(u, v):
            return W((u[-1], v[0]))

        def fee(u, v):
            return add(*(D(a, b) for a in u for b in v))

        if self.n == 4:
            for u, v, w in permutations(nodes):
                yield add(const, times(2, arc(u, v)), times(3, fee(u, v)),
                          times(-1, fee(v, w)), times(-1, fee(w, u)))
        else:
            assert self.n >= 5
            for u, v in permutations(nodes, 2):
                yield add(const, times(self.n - 2, arc(u, v)))
            for u, v in combinations(nodes, 2):
                yield fee(u, v)

    def check_blocks(self):
        # Equality of both row spaces for each singleton implies equality for
        # their sums, hence for EVERY marked set on these labelled vertices.
        for k, edge in enumerate(self.edges):
            direct, pred = basis(self.rows(1 << k)), basis(self.block(edge))
            assert len(direct) == len(pred) == rank(direct + pred), (self.n, edge)
        print(f"n={self.n} singleton block spaces equal {self.a}/{self.a}")

    def small(self, full):
        hist = Counter()
        min_full = self.a
        max_bad = 0
        if self.n == 4:
            paths = {self.mask(arc for i, j in zip(p, p[1:]) for arc in [(i, j), (j, i)])
                     for p in permutations(range(4))}
        for mask in range(1 << self.a):
            r = rank(self.rows(mask))
            k = mask.bit_count()
            if self.n == 4 and k == 6:
                assert (r < full) == (((1 << self.a) - 1) ^ mask in paths)
            hist[k, r] += 1
            if r == full:
                min_full = min(min_full, k)
            else:
                max_bad = max(max_bad, k)
        print(f"n={self.n} masks={sum(hist.values())} min_full={min_full} max_bad={max_bad}")
        for k in range(self.a + 1):
            print(" ", k, " ".join(f"r{r}={hist[k,r]}" for r in range(full+1) if hist[k,r]))

    def triples(self, full):
        def orbit(arcs):
            return {self.mask((p[i], p[j]) for i, j in arcs) for p in permutations(range(self.n))}

        good = orbit([(0, 1), (2, 1), (2, 3)]) | orbit([(0, 1), (1, 2), (3, 4)])
        if self.n >= 6:
            good |= orbit([(0, 1), (2, 3), (4, 5)])
        ranks = {}
        classes = 0
        for arcs in combinations(self.edges, 3):
            mask = self.mask(arcs)
            if mask not in ranks:
                actual = rank(self.rows(mask))
                ranks.update(dict.fromkeys(orbit(arcs), actual))
                classes += 1
            assert ranks[mask] == self.cols - self.dimension(mask)
            assert (ranks[mask] == full) == (mask in good), (self.n, arcs)
        print(f"n={self.n} three marks: {len(good)}/{len(ranks)} full, {classes} labelled-orbit checks")

    def dimension(self, marks):
        # Independent graph-only prediction, no matrix ranks or permutations.
        F = [e for k, e in enumerate(self.edges) if marks & (1 << k)]
        if not F:
            return self.cols
        seen = {(u, v) for i, j in F for u, v in self.edges
                if u != i and v != j and (u, v) != (j, i)}
        free = set(self.edges) - seen - set(F)
        overlap = sorted(seen.intersection(F))
        components = [{i} for i in range(self.n)]
        for i, j in F:
            x, y = (next(block for block in components if x in block) for x in (i, j))
            if x != y:
                components.remove(y)
                x.update(y)
        r = self.n - len(components)
        d = self.n - 1 if r == 1 else int(r == 2)
        if r == 2 and overlap:
            tri = next((sorted(c) for c in components if len(c) == 3), None)
            if tri:
                plus = set(zip(tri, tri[1:] + tri[:1]))
                if len({e in plus for e in overlap}) == 2:
                    d = 0
        return 1 + len(free) + int(not overlap) + d

    def sample(self, full):
        rng = Random(2291 + self.n)
        bags = {self.mask(e) for k in (1, 2) for e in combinations(self.edges, k)}
        for k in (3, 4, 5, 6, 2 * self.n - 3, 2 * self.n - 2, self.a):
            for _ in range(12):
                bags.add(self.mask(rng.sample(self.edges, k)))
        for edges in (
            [(0, 1), (1, 2), (2, 0)],
            [(0, 1), (1, 2), (2, 1), (1, 0)],
            [(0, 1), (2, 3), (1, 0), (3, 2)],
        ):
            bags.add(self.mask(edges))
        if self.n >= 6:
            matching = self.mask([(0, 1), (2, 3), (4, 5)])
            assert rank(self.rows(matching)) == full
            bags.add(matching)
        extremal = [(0, i) for i in range(2, self.n)] + [(i, 1) for i in range(2, self.n)] + [(1, 0)]
        bad = self.mask(extremal)
        assert rank(self.rows(bad)) == full - 1
        bags.add(bad)
        for e in self.edges:
            if e not in extremal:
                bags.add(bad | self.mask([e]))
        for mask in sorted(bags):
            actual = rank(self.rows(mask))
            assert actual == self.cols - self.dimension(mask), (self.n, mask, actual)
            assert mask.bit_count() < 2*self.n-2 or actual == full, (self.n, mask)
        print(f"n={self.n} graph dimension agreement {len(bags)} masks, extremal rank={full-1}")


def check_grid():
    count = 0
    for n in range(2, 8):
        for k in range(1, n):
            for cap in range(1, 5):
                M, K = cap * (2*n-1), cap * k
                values = {(c + x, c + y) for c in range(M-K+1)
                          for x in range(K+1) for y in range(K+1) if c+x and c+y}
                predicted = {(u, v) for u in range(1, M+1)
                             for v in range(1, M+1) if abs(u-v) <= K}
                assert values == predicted
                count += 1
    print(f"positive numerator pairs: {count} (n,k,cap) grids exact")


def main():
    for n in range(2, 8):
        a = Readings(n)
        mask = (1 << a.a) - 1
        ar = rank(row[1:a.a+1] for row in a.rows(mask))
        pr = rank(row[a.a+1:] for row in a.rows(mask))
        full = rank(a.rows(mask))
        print(f"n={n} permutations={len(a.routes)} ranks A={ar} P={pr} joint={full}")
        assert ar == a.a and pr == a.m and full == (a.a if n <= 3 else 3*a.m)
        if n <= 4:
            a.small(full)
        if 4 <= n <= 6:
            a.check_blocks()
        if 5 <= n <= 6:
            a.sample(full)
            a.triples(full)
    check_grid()


if __name__ == "__main__":
    main()
