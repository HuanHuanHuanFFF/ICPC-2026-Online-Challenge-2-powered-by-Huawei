#!/usr/bin/env python3
"""UNRUN. Independent finite checks for T177–192 and the T195 pressure rule.

Tasks are bits 0..n-1, positions 1..n. Each manufactured instance admits the
identity. Enumerate every permutation before testing any formula. No files,
network, contestant code, nonpublic instances, scoring or solver timings.
Keep assertions enabled. The default is intentionally tiny, not coverage.
"""
from argparse import ArgumentParser
from collections import defaultdict, deque
from itertools import combinations, permutations
from math import comb, gcd, prod
from random import Random


def bits(a):
    while a:
        b = a & -a
        yield b.bit_length() - 1
        a ^= b


def pack(it):
    w = 0
    for i in it:
        w |= 1 << i
    return w


def und(i, j):
    assert i != j
    return (min(i, j), max(i, j))


def components(mask, edges):
    # Return component masks, including isolates.
    blocks = [1 << i for i in bits(mask)]
    for i, j in edges:
        assert mask >> i & mask >> j & 1
        a = next(z for z in blocks if z >> i & 1)
        b = next(z for z in blocks if z >> j & 1)
        if a != b:
            blocks.remove(a)
            blocks.remove(b)
            blocks.append(a | b)
    return sorted(blocks)


def rankq(rows):
    # Fraction-free elimination, well suited to very small 0/1 matrices.
    basis = {}
    for row in rows:
        a = list(row)
        for i in range(len(a)):
            if a[i] == 0:
                continue
            if i not in basis:
                basis[i] = a
                break
            b = basis[i]
            a = [x * b[i] - y * a[i] for x, y in zip(a, b)]
            g = gcd(*a)
            if g > 1:
                a = [x // g for x in a]
    return len(basis)


def tight_windows(L, R, edges):
    l, r = list(L), list(R)
    for i, j in sorted(edges):
        l[j] = max(l[j], l[i] + 1)
    for i, j in sorted(edges, reverse=True):
        r[i] = min(r[i], r[j] - 1)
    return l, r


def frontiers(module, orders, l, r, edges, G_by_t):
    slots = [i + 1 for i in bits(module)]
    m = len(slots)
    bounds = {i: [q for q, u in enumerate(slots, 1) if l[i] <= u <= r[i]]
              for i in bits(module)}
    pred = {j: pack(i for i, z in edges if z == j) & module for j in bits(module)}
    projected = {tuple(i for i in w if module >> i & 1) for w in orders}
    for s in range(m):
        nxt = defaultdict(set)
        for w in projected:
            nxt[pack(w[:s])].add(w[s])
        for I, actual in nxt.items():
            rest = list(bits(module ^ I))
            h = next(k for k in range(s + 1, m + 1)
                     if sum(bounds[i][-1] <= k for i in rest) == k - s)
            calc = {i for i in rest if not (pred[i] & ~I)
                    and bounds[i][0] <= s + 1 <= bounds[i][-1] <= h}
            assert calc == actual, ("deadline", module, s, I, actual, calc)
            for i, j in combinations(actual, 2):
                assert und(i, j) in G_by_t[slots[s]]
    slot_checks(module, projected, slots, G_by_t)
    return len(projected)


def k4(mask, edges):
    return any(all(und(x, y) in edges for x, y in combinations(q, 2))
               for q in combinations(bits(mask), 4))


def slot_checks(module, projected, slots, G_by_t):
    """T187–188, T190–192: comparison to full local sequences."""
    m = len(slots)
    cuts = [set()] + [{e for e in G_by_t[v] if module >> e[0] & 1}
                       for v in slots[:-1]] + [set()]
    reversible = {(i, j) for i, j in combinations(bits(module), 2)
                  if len({w.index(i) < w.index(j) for w in projected}) == 2}
    has_four = any(k4(module, g) for g in cuts)
    assert has_four == k4(module, reversible), ("width threshold", module, cuts)
    if has_four:
        return
    for i in bits(module):
        locations = {w.index(i) for w in projected}
        for seam in (min(locations) + 1, max(locations)):
            other = [v for v in bits(module) if v != i and und(v, i) in cuts[seam]]
            assert not any(all(und(x, y) in reversible for x, y in combinations(tri, 2))
                           for tri in combinations(other, 3))
    fronts = [{pack(w[:s]) for w in projected} for s in range(m + 1)]
    for s in range(m):
        for i in bits(module):
            words = [w for w in projected if w[s] == i]
            if not words:
                continue
            U = {pack(w[:s]) for w in words}
            g = {a: set() for a in U}
            used = 0
            for a, b in combinations(U, 2):
                diff = a ^ b
                if diff.bit_count() != 2:
                    continue
                assert not (used & diff)
                used |= diff
                g[a].add(b)
                g[b].add(a)
                bit = 1 << i
                assert ((a & b) | bit) in fronts[s] or (a | b) in fronts[s + 1]
            assert 1 + used.bit_count() // 2 == len(U)
            assert max(map(len, g.values())) <= 2
            prev, cur = None, next(x for x in U if len(g[x]) < 2)
            path = []
            while cur is not None:
                path.append(cur)
                prev, cur = cur, next(iter(g[cur] - {prev}), None)
            assert set(path) == U
            for q in [s - 1, s + 1]:
                if not 0 <= q < m:
                    continue
                labels = defaultdict(set)
                for w in words:
                    labels[w[q]].add(pack(w[:s]))
                for cases in labels.values():
                    inds = [path.index(u) for u in cases]
                    assert len(inds) == max(inds) - min(inds) + 1
                for u in U:
                    repeated = [j for j, c in labels.items() if u in c and len(c) > 1]
                    assert len(repeated) <= 1, (i, s, u, repeated)


def cube_checks(states, G, pairs=()):
    """T185–186, recursively remove labels from actual adjacent states."""
    head = next(iter(states))
    live = 0
    neigh = {u: [] for u in states}
    sub = defaultdict(set)
    for u in states:
        live |= u ^ head
    anchors = pack(k for e in pairs for k in e)
    assert not live & anchors
    assert all(und(x, y) in G for x, y in combinations(bits(anchors), 2))
    assert all(und(x, y) in G for x in bits(anchors) for y in bits(live))
    for a, b in combinations(states, 2):
        if (a ^ b).bit_count() == 2:
            neigh[a].append(b)
            neigh[b].append(a)
            e = tuple(bits(a ^ b))
            assert e in G
            sub[e].add(a & b)
    for s in states:
        queue = deque([s])
        dist = {s: 0}
        while queue:
            u = queue.popleft()
            for v in neigh[u]:
                if v not in dist:
                    dist[v] = dist[u] + 1
                    queue.append(v)
        assert all(dist[u] == (u & ~s).bit_count() for u in states)
    for e, row in sub.items():
        i, j = e
        if any(((u >> i) ^ (u >> j)) & 1 == 0 for u in states):
            assert any(z != i and z != j and und(i, z) in G and und(j, z) in G
                       for z in bits(live))
        if not pairs or e > pairs[-1]:
            cube_checks(row, G, pairs + (e,))


def check_bands(orders, G_by_t, n):
    """T189: recover true slots, directions, modules only from permutations."""
    pos = [[w.index(i) + 1 for i in range(n)] for w in orders]
    l, r = list(map(min, zip(*pos))), list(map(max, zip(*pos)))
    before = {(i, j) for i, j in permutations(range(n), 2)
              if all(p[i] < p[j] for p in pos)}
    support = {und(i, p[i] - 1) for p in pos for i in range(n) if p[i] != i + 1}
    mod = components((1 << n) - 1, support)
    home = {i: z for z in mod for i in bits(z)}
    forces = defaultdict(lambda: [set(), set()])
    slack = {(a, b): b - a + 1 - sum(l[i] >= a and r[i] <= b for i in range(n))
             for a in range(1, n + 1) for b in range(a, n + 1)}
    for x, y in combinations(range(n), 2):
        true = [s for s in range(1, n) if (x, y) in G_by_t[s]]
        if (x, y) in before or (y, x) in before or home[x] != home[y]:
            assert not true
            continue
        L, R = max(l[x], l[y]), min(r[x], r[y])
        P = {i for i in range(n) if (i, x) in before or (i, y) in before}
        D = {i for i in range(n) if (x, i) in before or (y, i) in before}
        lo, hi = L, R - 1
        for (a, b), gap in slack.items():
            if a <= L <= b < R and sum(l[i] >= a and r[i] > b for i in P) >= gap:
                lo = max(lo, b + 1)
                assert all(max(p[x], p[y]) > b + 1 for p in pos)
                for v, u in ((x, y), (y, x)):
                    forces[v][0].add((u, b + 1))
            if L < a <= R <= b and sum(l[i] < a and r[i] <= b for i in D) >= gap:
                hi = min(hi, a - 2)
                assert all(min(p[x], p[y]) <= a - 2 for p in pos)
                for v, u in ((x, y), (y, x)):
                    forces[v][1].add((u, a - 2))
        assert lo <= hi and true == list(range(lo, hi + 1)), (x, y, true, lo, hi)
    for low, high in forces.values():
        for x, a in low:
            for z, b in high:
                if x == z or und(x, z) not in before:
                    assert a <= b and (a < b or x == z)


def check_module(module, prefix, G, four, colors, plain, edges):
    states = {I & module for I in prefix}
    cs = [c for c in colors if c & module]
    v = sum(cs)
    cube_checks(states, G)
    assert all(c & ~module == 0 for c in cs)
    pred_size = 1 + sum(len({I & c for I in states}) - 1 for c in cs)
    assert pred_size == len(states), ("additive count", module, states, cs)
    for c in cs:
        B = set()
        for I, J in combinations(states, 2):
            w = I ^ J
            if w.bit_count() == 2 and w & c:
                assert w & ~c == 0
                B.update([I, J])
        assert len({I & ~c for I in B}) == 1
        assert {I & c for I in states} == {I & c for I in B}
        if plain:
            q = (next(iter(states)) & c).bit_count()
            ideals = {pack(z) for z in combinations(bits(c), q)
                      if all(not ((c >> i) & (c >> j) & 1)
                             or j not in z or i in z for i, j in edges)}
            assert ideals == {I & c for I in states}
    K = {(x, y) for x, y in four if (module >> x) & (module >> y) & 1}
    assert K <= G
    adj = {i: set() for i in bits(v)}
    for x, y in K:
        adj[x].add(y)
        adj[y].add(x)
    ks = []
    remain = set(adj)
    while remain:
        u = min(remain, key=lambda x: (len(adj[x] & remain), x))
        ks.append(len(adj[u] & remain))
        remain.remove(u)
    assert len(states) <= 1 - len(cs) + sum(comb(d, d // 2) for d in ks)
    cols = sorted(states)
    degree = max(ks, default=0) // 2 + 1
    rows = [[1 for _ in cols]]
    for d in range(1, degree + 1):
        for term in combinations(bits(v), d):
            if all(und(x, y) in K for x, y in combinations(term, 2)):
                z = pack(term)
                rows.append([int(I & z == z) for I in cols])
        if d == 1:
            assert rankq(rows) == 1 + v.bit_count() - len(cs)
    assert rankq(rows) == len(cols), ("degree", states, degree)
    incidence = [[int(i in edge) for edge in sorted(K)] for i in bits(v)]
    if rankq(incidence) == len(K):
        assert len(states) == 1 + v.bit_count() - len(cs)
    return len(states)


def check(L, R, edges):
    n = len(L)
    allv = (1 << n) - 1
    assert all(1 <= L[i] <= i + 1 <= R[i] <= n for i in range(n))
    assert all(0 <= i < j < n for i, j in edges)
    l, r = tight_windows(L, R, edges)
    # Independently recover assignment modules: join tasks to all the slots
    # they ever occupy in an actual permutation of the propagated windows.
    orders, support = set(), set()
    reach = set(edges)
    for k in range(n):
        reach.update([(i, j) for i in range(k) for j in range(k + 1, n)
                      if (i, k) in reach and (k, j) in reach])
    for w in permutations(range(n)):
        pos = {x: s for s, x in enumerate(w, 1)}
        if not all(L[i] <= pos[i] <= R[i] for i in range(n)):
            continue
        fits = all(l[i] <= pos[i] <= r[i] for i in range(n))
        if fits:
            support.update(und(x, s) for s, x in enumerate(w) if x != s)
        if all(pos[i] < pos[j] for i, j in edges):
            assert fits
            orders.add(w)
    modules = components(allv, support)
    home = {i: c for c in modules for i in bits(c)}
    plain = min(R) == n and max(L) == 1
    assert orders
    G_by_t = {0: set(), n: set()}
    total = 0
    for t in range(1, n):
        prefix = {pack(w[:t]) for w in orders}
        total += len(prefix)
        graph = {x: [] for x in prefix}
        G = G_by_t[t] = set()
        for I, J in combinations(prefix, 2):
            if (I ^ J).bit_count() == 2:
                graph[I].append(J)
                graph[J].append(I)
                G.add(tuple(bits(I ^ J)))
        # Stronger than merely comparing the two aggregate G edge sets:
        # every individual side-changing pair of prefixes has a swap witness.
        actual = set()
        for w in orders:
            I = pack(w[:t])
            for a in range(t):
                for b in range(t, n):
                    u = list(w)
                    u[a], u[b] = u[b], u[a]
                    if tuple(u) in orders:
                        actual.add((I, pack(u[:t])))
        assert actual == {(I, J) for I in prefix for J in graph[I]}
        for I in prefix:
            d = {I: 0}
            queue = deque([I])
            while queue:
                v = queue.popleft()
                for z in graph[v]:
                    if z not in d:
                        d[z] = d[v] + 1
                        queue.append(z)
            assert all(d[X] == (X & ~I).bit_count() for X in prefix)
        active = pack(x for pair in G for x in pair)
        colors = components(active, G)
        col = {i: c for c in colors for i in bits(c)}
        for i in range(n):
            assert (len({I >> i & 1 for I in prefix}) == 2) == (i in col)
        for c in colors:
            assert len({(I & c).bit_count() for I in prefix}) == 1
        squares, four = set(), set()
        for I in prefix:
            for U, W in combinations(graph[I], 2):
                a, b = I ^ U, I ^ W
                if a & b or I ^ a ^ b not in prefix:
                    continue
                x, y = bits(a)
                z, w = bits(b)
                if col[x] == col[z]:
                    continue
                squares.add(und(col[x], col[z]))
                assert all(und(i, j) not in reach
                           for i, j in combinations([x, y, z, w], 2))
                def outer(p, q, u, v):
                    return max(l[p], l[q]) < min(l[u], l[v]) and \
                           min(r[p], r[q]) > max(r[u], r[v])
                assert outer(x, y, z, w) or outer(z, w, x, y)
        expect = {und(c, d) for c, d in combinations(colors, 2)
                  if home[next(bits(c))] != home[next(bits(d))]}
        assert squares == expect
        for x, y in permutations(range(n), 2):
            ij = {(I >> x & 1, I >> y & 1) for I in prefix}
            same = home[x] == home[y]
            linked = und(x, y) in G
            if len(ij) == 4:
                four.add(und(x, y))
                assert linked == same
            if (0, 0) not in ij or (1, 1) not in ij or und(x, y) in reach:
                continue
            if l[x] <= l[y] and r[x] <= r[y] and (0, 1) in ij:
                assert linked
            if l[x] <= l[y] and r[x] >= r[y] and same:
                assert linked
        sizes = [check_module(a, prefix, G, four, colors, plain, reach)
                 for a in modules]
        assert prod(sizes) == len(prefix)
    check_bands(orders, G_by_t, n)
    assert prod(frontiers(a, orders, l, r, edges, G_by_t) for a in modules) == len(orders)
    return len(orders), total


def cases(rnd, count, limit):
    for n in range(1, limit + 1):
        yield [1] * n, [n] * n, []
        yield [1] * n, [n] * n, [(i, i + 2) for i in range(n - 2)]
        yield [1 + min(i, n - 1 - i) for i in range(n)], \
              [n - min(i, n - 1 - i) for i in range(n)], []
        for _ in range(count):
            density = rnd.choice((0.0, 0.08, 0.25, 0.55, 0.8))
            L = [rnd.randint(1, i + 1) for i in range(n)]
            R = [rnd.randint(i + 1, n) for i in range(n)]
            E = [(i, j) for i, j in combinations(range(n), 2) if rnd.random() < density]
            yield L, R, E
            yield [1] * n, [n] * n, E
    if limit >= 4:
        yield [1, 1, 2, 2], [3, 4, 3, 4], []
        yield [1, 2, 2, 1], [4, 3, 3, 4], []
    if limit >= 6:
        yield [1, 1, 1, 2, 2, 2], [6] * 6, []
    if limit >= 8:
        # T192: y,p1,p2,p3,a1,a2,a3,a4. Width five; maximum G clique four.
        yield [1] * 8, [4] + [8] * 7, [(p, a) for p in (1, 2, 3)
                                      for a in (p + 3, p + 4)]


def main():
    parser = ArgumentParser()
    parser.add_argument("--limit", type=int, default=5, choices=range(1, 9))
    parser.add_argument("--count", type=int, default=2)
    parser.add_argument("--seed", type=int, default=2291184)
    args = parser.parse_args()
    if not __debug__ or args.count < 0:
        raise ValueError("require assertions enabled and count >= 0")
    num = orders = states = 0
    for sample in cases(Random(args.seed), args.count, args.limit):
        try:
            a, b = check(*sample)
        except AssertionError:
            print("failing instance", sample)
            raise
        num, orders, states = num + 1, orders + a, states + b
    print("cases", num, "legal orders", orders, "internal-cut prefixes", states)


if __name__ == "__main__":
    main()
