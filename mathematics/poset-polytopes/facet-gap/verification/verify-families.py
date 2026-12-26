#!/usr/bin/env python3
"""Check the finite instances used to test the extremal proofs (stdlib only).

Derive covers by transitive reduction, then enumerate all maximal chains.
Width uses Dilworth's theorem via an independent bipartite matching.
These tests illustrate the infinite families; they do not prove sharpness.
"""
from math import isqrt


def analyze(edges, marked):
    """Return invariants without assuming that the declared order edges are covers."""
    points = sorted(set(marked).union(x for edge in edges for x in edge))
    idx = {x: i for i, x in enumerate(points)}
    n = len(points)
    succ = [0] * n
    for x, y in edges:
        succ[idx[x]] |= 1 << idx[y]
    for k in range(n):
        bit = 1 << k
        for i in range(n):
            if succ[i] & bit:
                succ[i] |= succ[k]
    assert all(not succ[i] >> i & 1 for i in range(n)), "not a poset"
    pred = [sum(1 << i for i in range(n) if succ[i] >> j & 1)
            for j in range(n)]
    abits = sum(1 << idx[a] for a in marked)
    assert all(not succ[idx[a]] & abits for a in marked), "not an antichain"
    assert all((succ[i] | pred[i] | (1 << i)) & abits for i in range(n)), "not maximal"

    covers = [[j for j in range(n)
               if succ[i] >> j & 1 and not succ[i] & pred[j]]
              for i in range(n)]
    e = sum(map(len, covers))
    assert e == len(set(edges)), "a purported cover is redundant"

    # Explicitly expand every maximal chain. Collect distinct marked prefixes
    # and suffixes: d(a) and u(a) do not rely on the cut formula.
    paths = []
    def dfs(path):
        if not covers[path[-1]]:
            paths.append(tuple(path))
        for y in covers[path[-1]]:
            dfs(path + [y])
    for y in range(n):
        if not pred[y]:
            dfs([y])
    profile = []
    marked_idx = {idx[a] for a in marked}
    for a in marked_idx:
        occ = [(path, path.index(a)) for path in paths if a in path]
        profile.append((len({path[:k + 1] for path, k in occ}),
                        len({path[k:] for path, k in occ})))
    profile.sort()
    miss = sum(marked_idx.isdisjoint(path) for path in paths)
    u = sum(d * v - 1 for d, v in profile)
    K = e + pred.count(0) + succ.count(0) - n
    delta = len(paths) - K
    assert delta - u == miss + len(marked) - K

    right = [-1] * n
    def augment(i, seen):
        for j in range(n):
            if succ[i] >> j & 1 and j not in seen:
                seen.add(j)
                if right[j] < 0 or augment(right[j], seen):
                    right[j] = i
                    return True
        return False
    width = n - sum(augment(i, set()) for i in range(n))
    return dict(n=n, e=e, K=K, chains=len(paths), lengths=sorted(set(map(len, paths))),
                M=miss, U=u, delta=delta, D=delta-u, profile=profile, width=width)


def rectangle(t, widths, pure=False):
    """Lower sources l1,...,lt and a private rail of length w for each b."""
    edges = [('p', 'l1'), ('q', 'l1')]
    edges.extend((f'l{i}', f'l{i+1}') for i in range(1, t))
    edges.append((f'l{t}', 'x'))
    marked = ['x']
    for j, w in enumerate(widths, 1):
        b = f'b{j}'
        marked.append(b)
        if pure:
            assert w == t
            edges.append(('p' if j == 1 else 'q', b))
        prev = b
        for i in range(1, w + 1):
            h = f'h{i}:{j}'
            edges.extend([(prev, h), (f'l{i}', h)])
            prev = h
    return edges, marked


def optimal_rectangle(T):
    m = isqrt(4*T)
    m += int(m*m != 4*T)
    t = m//2
    r = m - t
    widths = [t] + [1] * (r-1)
    remaining = T - sum(widths)
    for j in range(1, r):
        add = min(t-1, remaining)
        widths[j] += add
        remaining -= add
    assert sum(widths) == T
    return m, t, widths


def prefixed_seed(k, pad):
    edges = [('144','1'), ('8','1'), ('1','11'), ('1','110'), ('1','86'),
             ('144','3'), ('3','110'), ('8','7'), ('7','86')]
    bottom = ['144', '8']
    for i in range(k):
        new = [f'b{i}:{j}' for j in range(3)]
        edges.extend((a, b) for a in new for b in bottom)
        bottom = new
    top = ['110', '86', '11']
    for i in range(pad):
        z = f'top{i}'
        edges.extend((v, z) for v in top)
        top = [z]
    return edges, ['3','11','7']


def main():
    for T in range(1, 65):
        m, t, widths = optimal_rectangle(T)
        r = analyze(*rectangle(t, widths))
        assert [r['D'], r['U'], r['n']] == [T-1, 1, T+m+3], T
        assert r['profile'] == [(1, 1)] * len(widths) + [(2, 1)]
    for t in range(1, 17):
        r = analyze(*rectangle(t, [t], pure=True))
        assert (r['width'], r['lengths'], r['profile'], r['delta']) == (
            2, [t+2], [(1, 1), (2, 1)], t)
    for t in range(1, 6):
        for w in range(1, 6):
            r = analyze(*rectangle(t, [t]*w, pure=True))
            assert (r['width'], r['lengths'], r['U'], r['D']) == (
                w+1, [t+2], 1, t*w-1)
    for k in range(6):
        for pad in range(3):
            r = analyze(*prefixed_seed(k, pad))
            assert (r['width'], r['lengths'], r['n'], r['M'],
                    r['K'], r['D']) == (
                3, [3+k+pad], 8+3*k+pad, 4*3**k, 6*k+4 if k else 6,
                4*3**k-6*k-1 if k else 1)
    print("PASS: 64 extremal rectangles, 16 fixed-profile width-two cases, "
          "25 pure full rectangles, 18 ordinal sums / paddings.")


if __name__ == '__main__':
    main()
