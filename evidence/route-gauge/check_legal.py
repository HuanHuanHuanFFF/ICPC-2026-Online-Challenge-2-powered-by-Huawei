"""Pure-poset, block and all-insertions checks on explicitly generated orders."""
from collections import Counter
from dataclasses import replace
from itertools import combinations, permutations
from random import Random

from check_cases import base, check_input, direct, shift
from check_spaces import Readings, basis, rank


def is_closed(poset):
    return all((i, k) in poset for i, j in poset for t, k in poset if j == t)


def rows_for(n):
    a = Readings(n)
    table = {p: row for p, (_, row) in zip(permutations(range(n)), a.routes, strict=True)}
    return a, table


def legal(p, order):
    return all(p.index(x) < p.index(y) for x, y in order)


def triangle_witness(x, u, v, pred, succ, neigh, table, a):
    # Take three consecutive members of the incomparable set of x. The
    # neighbour w on either side of u,v is held fixed within the triple.
    before = sorted(neigh[x] & (pred[u] | pred[v]))
    after = sorted(neigh[x] - set(before) - {u, v})
    outer = sorted(pred[x])
    start = len(outer) + len(before) - int(not after)
    star = 3 if after else 0
    diff = []
    for k in range(4):
        words = []
        for i, j in ((u, v), (v, u)):
            p = outer + before + [i, j] + after + sorted(succ[x])
            p.insert(start+k, x)
            words.append(table[tuple(p)])  # lookup itself requires legality
        diff.append(tuple(a0-b0 for a0, b0 in zip(*words)))
    observed = tuple(sum(d)-3*d[star] for d in zip(*diff))
    goal = [0]*a.cols
    for i, j in ((u, v), (u, x), (x, v)):
        t = a.pairs.index((min(i, j), max(i, j)))
        goal[a.a+1+t] += 2 if i < j else -2
    assert observed == tuple(goal)
    return observed[a.a+1:]


def physical(n, terms, price, words):
    def unit(i):
        return tuple(int(u == i) for u in range(n))

    x = base(n, 1000)
    if len(terms) == 1:
        i, j = terms[0]
        x = replace(x, O=unit(i), q=tuple(1+t for t in unit(i)))
        y = replace(x, p=tuple(1+t for t in unit(j)), q=(1,)*n)
    else:
        (i, j), (_, k) = terms
        x = replace(x, O=unit(j), p=(2,)*n)
        y = replace(x, p=tuple(2+(t == k)-(t == i) for t in range(n)),
                    q=tuple(1+t for t in unit(j)))
    y = replace(y, R=shift(x, lambda i, j: -price[i, j]))
    check_input(x)
    check_input(y)
    vals = set()
    for p in words:
        X, T, C = direct(x, p)
        X2, T2, C2 = direct(y, p)
        assert C <= x.B and C2 <= y.B and X == X2 > 0 and T == T2
        assert C2-C == sum(p.index(u) < p.index(v) for u, v in terms)
        vals.add(C2-C)
    assert len(vals) >= 2


def check_poset(a, words, order):
    n = a.n
    pred = [{i for i, j in order if j == t} for t in range(n)]
    succ = [{j for i, j in order if i == t} for t in range(n)]
    neigh = [set(range(n)) - pred[i] - succ[i] - {i} for i in range(n)]
    edges = [e for e in a.pairs if e not in order]
    q = len(edges)
    # Sentinel edges and covers are predicted from the order, then compared
    # to their actual occurrence in linear extensions.
    arcs = {(i, j) for i, j in order if not (succ[i] & pred[j])}
    arcs.update((i, j) for i in range(n) for j in neigh[i])
    arcs.update((n, i) for i in range(n) if not pred[i])
    arcs.update((i, n) for i in range(n) if not succ[i])
    assert arcs == {(i, j) for p in words for i, j in zip((n,)+p, p+(n,))}
    adj = rank(row[:a.a+1] for row in words.values())
    full = rank(words.values())
    assert adj == len(arcs) - 2*n + sum(not nbrs for nbrs in neigh)
    assert rank((1,) + row[a.a+1:] for row in words.values()) == 1+q
    singles = [(i, j) for i, j in edges if not (neigh[i] & neigh[j])]
    low = [j for j in range(n) if len(neigh[j]) == 2 and neigh[min(neigh[j])] & neigh[j]]
    assert full-adj == q - len(singles) - len(low), (order, adj, full)

    constraints = [triangle_witness(x, i, j, pred, succ, neigh, words, a)
                   for x in range(n) if len(neigh[x]) >= 3
                   for i, j in combinations(sorted(neigh[x]), 2) if j in neigh[i]]
    assert rank(constraints) == full-adj

    generators = []
    for i, j in singles:
        U, L = {i} | succ[i], {j} | pred[j]
        W = {(u, v): int(u in U and v in L) - int(u in pred[j] and v in succ[i])
             for u, v in a.edges}
        generators.append(([(i, j)], W))
    for j in low:
        i, k = sorted(neigh[j])
        required = {(i, t) for t in pred[j] | {j}} | {(t, k) for t in succ[j] | {j}} | {(i, k)}
        generators.append(([(i, j), (j, k)], {e: int(e in required) for e in a.edges}))
    visible = []
    for terms, W in generators:
        visible.append([int(e in terms)-int(e[::-1] in terms) for e in a.pairs])
        for p in words:
            assert sum(p.index(i) < p.index(j) for i, j in terms) == sum(W[e] for e in zip(p, p[1:]))
        if n <= 5:
            physical(n, terms, W, words)
    assert rank(visible) == len(generators)
    for x in range(n):
        if n >= 4 and len(neigh[x]) == n-1:
            # x is a free interleaving point. The other labels form the old order.
            assert len(generators) == sum(len(neigh[y]) <= 2 for y in neigh[x])
    q4 = {e for S in combinations(range(n), 4) if order.isdisjoint(combinations(S, 2))
          for e in combinations(S, 2)}
    assert len(q4) <= full-adj
    return adj, full, len(q4), len(constraints), len(generators)


def check_all(n):
    a, table = rows_for(n)
    covered = set()
    stats = Counter()
    natural = set()
    for mask in range(1 << a.m):
        order = {e for k, e in enumerate(a.pairs) if mask >> k & 1}
        if not is_closed(order):
            continue
        natural.add(mask)
        if mask in covered:
            continue
        words = {p: row for p, row in table.items() if legal(p, order)}
        # Relabelling by each extension gives precisely its naturally labelled
        # copies, with a possible sign change in the skew columns.
        orbit = {sum(1 << a.pairs.index((p.index(i), p.index(j))) for i, j in order)
                 for p in words}
        assert mask in orbit and orbit.isdisjoint(covered)
        covered.update(orbit)
        adj, full, q4, witnesses, hidden = check_poset(a, words, order)
        stats.update(dict(classes=1, words=len(words), witnesses=witnesses, hidden=hidden,
                          free4_misses=len(orbit)*int(full-adj != q4)))
    assert covered == natural
    if n in (4, 5):
        example = {(0, 1)} if n == 4 else {(0, 1), (2, 3)}
        words = {p: row for p, row in table.items() if legal(p, example)}
        adj, full, q4, _, _ = check_poset(a, words, example)
        print(f"n={n} constraints={sorted(example)} paths={len(words)} A={adj} joint={full} four={q4}")
    print(f"n={n} natural={len(natural)}", " ".join(f"{k}={v}" for k, v in stats.items()))


def blocks(n):
    a, table = rows_for(n)
    for div in range(1 << (n-1)):
        cut = [0] + [i+1 for i in range(n-1) if div >> i & 1] + [n]
        size = [y-x for x, y in zip(cut, cut[1:])]
        rows = [r for p, r in table.items()
                if all(all(x < k for x in p[:k]) for k in cut[1:-1])]
        aj = 1 + sum(max(0, k*(k-1)-1) for k in size)
        aj += sum((k-1)*(l-1) for k, l in zip(size, size[1:]))
        more = sum(k*(k-1)//2 for k in size if k >= 4)
        assert rank(r[:a.a+1] for r in rows) == aj
        assert rank(rows) == aj+more


def insertion(N):
    n = N+1
    a, table = rows_for(n)
    old = list(permutations(range(N)))
    rng = Random(3291+N)
    if N <= 3:
        families = [[w for k, w in enumerate(old) if mask >> k & 1] for mask in range(1, 1 << len(old))]
    else:
        families = [rng.sample(old, rng.randrange(1, 13)) for _ in range(28)]
        families += [old, [p for p in old if p[0] == 0], [p for p in old if p[-1] == 1],
                     [p for p in old if p[0] == 0 and p[-1] == 1]]
    for domain in families:
        all_rows, conditions, first = [], [], {}
        for p in domain:
            for k in range(N+1):
                w = p[:k]+(N,)+p[k:]
                all_rows.append(table[w])
                edge = (p[k-1] if k else -1, p[k] if k < N else -1)
                # 2N times prefix-sum minus P(D+dt), with t_i=D_{i,N}.
                vec = tuple((2*N*int(p.index(i) < k) - (N-1-2*p.index(i))) if j == N else
                            (-1 if p.index(i) < p.index(j) else 1) for i, j in a.pairs)
                ref = first.setdefault(edge, vec)
                conditions.append(tuple(u-v for u, v in zip(vec, ref)))
        via_perm = basis(all_rows)
        via_seam = basis(conditions)
        assert len(via_perm) - rank(r[:a.a+1] for r in via_perm) == len(via_seam)
        assert rank(via_perm + tuple((0,)*(1+a.a)+v for v in via_seam)) == len(via_perm)
    return len(families)


def sharp_row():
    x = replace(base(4, 1000), O=(0, 1, 0, 0), q=(1, 6, 1, 1))
    W = dict(zip(permutations(range(4), 2),
                 (-3, -1, -2, 0, -2, -1, 0, 2, 1, 0, 0, 0), strict=True))
    y = replace(x, p=(1, 1, 6, 1), q=(1,)*4, R=shift(x, lambda u, v: W[u, v]))
    check_input(x)
    check_input(y)
    law = {(0, 1), (0, 2)}
    values = {}
    for p in permutations(range(4)):
        if legal(p, law):
            X, T, C = direct(x, p)
            Y, U, E = direct(y, p)
            assert C <= x.B and E <= y.B and X == Y > 0
            assert E-C == 5*int(p.index(1) < p.index(2))
            values[p] = (U-T)*500000
    assert len(values) == 8 and set(values.values()) == {0, 1}
    u, v = (0, 1, 2), (0, 2, 1)
    diff = [values[u[:k]+(3,)+u[k:]] - values[v[:k]+(3,)+v[k:]] for k in range(4)]
    assert sum(diff)-3*diff[0] == 5
    print("sharp local contrast (scaled):", [int(d) for d in diff], "range=1 twice contrast=5")


if __name__ == "__main__":
    assert __debug__
    for n in range(2, 7):
        check_all(n)
        blocks(n)
    print("consecutive block compositions=62")
    print("all-insertions families", sum(insertion(N) for N in range(1, 6)))
    sharp_row()
