"""T414: private, UNRUN at H28 drafting. Python 3.10+, no inputs/files/network.
Tiny deterministic synthetic checker; not a solver, score test, or benchmark.
P is 1..n. Check T400's four ledgers + shifted windows against rebuilding;
check T405-407's whole-orbit combinatorics against enumerating every subset.
Uses small dense query tables, not an implementation test of T401 compression.
"""
from itertools import combinations, product
from random import Random


def inv(a):
    r = [0] * len(a)
    for i, x in enumerate(a):
        r[x] = i
    return tuple(r)


def compose(*perms):
    # rightmost first
    v = tuple(range(len(perms[0])))
    for p in reversed(perms):
        v = tuple(p[i] for i in v)
    return v


def succ(order):
    q = (0,) + tuple(order)
    a = [None] * len(q)
    for i, x in enumerate(q):
        a[x] = q[(i + 1) % len(q)]
    return tuple(a)


def split_orbits(d):
    seen = set()
    cycles = []
    for i, v in enumerate(d):
        if i in seen or i == v:
            continue
        cycle = []
        j = i
        while j not in seen:
            seen.add(j)
            cycle.append(j)
            j = d[j]
        assert j == i and len(cycle) > 1
        cycles.append(tuple(cycle))
    return cycles


def add(x, y, sign=1):
    return tuple(a + sign*b for a, b in zip(x, y))


def one_case(order, rng, stats):
    q = tuple(order)
    n = len(q)
    N = n + 1
    names = range(N)
    root = tuple(range(1, N))
    assert sorted(q) == list(root)
    A, B = succ(root), succ(q)
    I = tuple(names)
    O = [0] + [rng.randrange(8) for _ in root]
    p = [0] + [rng.randrange(1, 7) for _ in root]
    lo = [0] + [rng.randrange(1, i+1) for i in root]
    hi = [0] + [rng.randrange(i, N) for i in root]
    edges = [(i, j) for i, j in combinations(root, 2) if rng.randrange(4) == 0]
    arc = {(i, j): (rng.randrange(101), rng.randrange(1001))
           for i in root for j in root if i != j}
    fixed = sum(p) + sum(O)  # L0=q_i=1
    qual = n   # simple integer quality units in this ledger comparison

    def direct(w):
        assert sorted(w) == list(root)
        pos = {v: i+1 for i, v in enumerate(w)}
        bad = sum(pos[u] > pos[v] for u, v in edges)
        cost, total, g, r = 0, 1, qual, 0
        last = 0
        for v in w:
            cost += p[v]*total + O[v]
            total += O[v]
            dg, dr = arc.get((last, v), (0, 0))
            g, r = g + dg, r + dr
            last = v
        windows = all(lo[v] <= pos[v] <= hi[v] for v in w)
        return (bad, cost, g, r), windows

    base = direct(root)[0]
    assert base[1] == fixed + sum(O[i]*p[j] for i,j in combinations(root, 2))
    budget = base[1] + rng.randrange(4)
    center, center_windows = direct(q)
    stats['centers'] += 1
    stats['badcenters'] += int(bool(center[0]) or center[1] > budget or not center_windows)

    C = sorted(i for i in names if A[i] != B[i])
    t = [0] + C + [n]
    k = len(C)
    ids = list(range(1, k+1))
    f = {i: t[1:-1].index(inv(A)[B[t[i]]])+1 for i in ids}
    pi = [0]
    for _ in ids:
        pi.append(f[pi[-1]+1])
    assert sorted(pi) == list(range(k+1)) and pi[-1] == k
    rho = inv(pi)
    K = {(i,j): int(rho[i-1] > rho[j-1]) - int(rho[i] > rho[j-1])
                  - int(rho[i-1] > rho[j]) + int(rho[i] > rho[j])
         for i, j in combinations(ids, 2)}
    assert all(abs(a) <= 1 for a in K.values())

    def valid(v):
        return all(v[i] < v[i+1] for i in range(1,k))

    def build(v):
        assert valid(v)
        return tuple(u for a in pi for u in range(v[a]+1, v[a+1]+1))
    assert build(t) == q
    PO = [sum(O[:i+1]) for i in names]
    PP = [sum(p[:i+1]) for i in names]
    F = [[sum(u <= x and v <= y for u, v in edges) for y in names] for x in names]

    def J(x, y):
        return (F[x][y]-F[x][x], PP[x]*PO[y]-PO[x]*PP[y])

    def reward(x, y):
        return arc.get((x, A[y]), (0, 0))

    def pair(i, j, s, u):
        d, c = J(s, u)
        sr = (0,0)
        if f[i] == j:
            sr = add(sr, reward(s,u))
        if f[j] == i:
            sr = add(sr, reward(u,s))
        return (K[i,j]*d, K[i,j]*c) + sr

    def formal(v):
        ans = base
        for i in ids:
            ans = add(ans, (0,0)+reward(v[i],v[i]), -1)
            assert f[i] != i
        for i, j in combinations(ids,2):
            ans = add(ans, pair(i,j,v[i],v[j]))
        return ans

    assert formal(t) == center
    single = {}
    for i in ids:
        for s in names:
            v = t.copy()
            v[i] = s
            single[i,s] = add(formal(v), center, -1)

    def bounds(L, R):
        return (max((lo[u]-u for u in range(L+1,R+1)), default=-10*N),
                min((hi[u]-u for u in range(L+1,R+1)), default=10*N))

    # T400: base intervals in Q, relative window bounds at their current shifts.
    start, margins = {}, []
    z = 0
    for a in pi:
        start[a] = z
        low, high = bounds(t[a], t[a+1])
        margins.append((low-z+t[a], high-z+t[a]))
        z += t[a+1]-t[a]
    lookup = {(x,y): (max(b[0] for b in margins[x:y]),
                       min(b[1] for b in margins[x:y]))
              for x in range(k+1) for y in range(x+1,k+2)}

    # T401: check the determinant sign even for a formal single that
    # has crossed another seam and must not be judged a real path.
    for i in ids:
        a = start[i-1]+t[i]-t[i-1]
        b = start[i]
        HO, HP = (sum(z[u] for u in q[:b])-sum(z[u] for u in q[:a])
                  for z in (O,p))
        for s in names:
            assert single[i,s][1] == (PO[s]-PO[t[i]])*HP-(PP[s]-PP[t[i]])*HO

    def windows(v, moved):
        def shift(a):
            return sum((v[i]-t[i])*(int(rho[i-1]<rho[a])-int(rho[i]<rho[a]))
                       for i in moved)
        endpoints = sorted({rho[a] for i in moved for a in (i-1,i)})
        begin = 0
        for end in endpoints+[k+1]:
            if begin < end:
                low, high = lookup[begin,end]
                if not low <= shift(pi[begin]) <= high:
                    return False
            if end <= k:
                a = pi[end]
                low, high = bounds(v[a],v[a+1])
                if not low <= start[a]+shift(a)-v[a] <= high:
                    return False
            begin = end+1
        return True

    for size in range(3):
        for moved in combinations(ids,size):
            for values in product(*[[s for s in names if s != t[i]] for i in moved]):
                v = t.copy()
                for i,s in zip(moved,values):
                    v[i] = s
                if not valid(v):
                    continue
                led = center
                for i in moved:
                    led = add(led,single[i,v[i]])
                if size == 2:
                    i,j = moved
                    for x,y,sgn in ((v[i],v[j],1),(v[i],t[j],-1),
                                    (t[i],v[j],-1),(t[i],t[j],1)):
                        led = add(led,pair(i,j,x,y),sgn)
                    for a in moved:
                        w = t.copy()
                        w[a] = v[a]
                        if not valid(w):
                            stats['coupled_crossings'] += 1
                            break
                actual, ok = direct(build(v))
                assert led == actual and windows(v,moved) == ok, (q,t,moved,v)
                stats['tested'][size] += 1
                stats['legal'] += int(not actual[0] and actual[1] <= budget and ok)

    # T405/406. Derive D from the two *slot* arrays, not from the cuts.
    word = (0,) + q
    donor = tuple(A[word[i-1]] for i in names)
    D = tuple(donor[inv(word)[x]] for x in names)
    assert D == compose(A,inv(B))
    cycles = split_orbits(D)
    labels = {x:i for i,c in enumerate(cycles) for x in c}
    cutweights = {}
    for x in names:
        y = inv(A)[x]
        if y in labels and x in labels and labels[y] != labels[x]:
            u = labels[y],labels[x]
            cutweights[u] = cutweights.get(u,0)+1+int(D[x] == A[inv(D)[y]])

    def reanchor(p):
        out = tuple(p[x] for x in word)
        z = out.index(0)
        return out[z+1:]+out[:z]

    seen = {}
    for bits in product((0,1),repeat=len(cycles)):
        W = tuple(D[x] if x in labels and bits[labels[x]] else x for x in names)
        U = tuple(D[x] if x in labels and not bits[labels[x]] else x for x in names)
        answer = reanchor(W)
        Bnew = succ(answer)
        assert compose(A,inv(Bnew)) == compose(A,W,inv(A),U)
        gain = sum(val for (i,j),val in cutweights.items() if bits[i] and not bits[j])
        assert k-sum(A[x] != Bnew[x] for x in names) == gain
        Wminus = compose(inv(A),inv(U),A)
        assert succ(reanchor(Wminus)) == compose(inv(A),Bnew,A)
        if answer in seen:
            assert k == N and all(a != b for a,b in zip(seen[answer],bits))
        seen[answer] = bits
        stats['slides'] += 1
        stats['zero_moved'] += int(W[0] != 0)
        if W[0] == 0:
            v = [0]+[s+int(W[A[s]] != A[s]) for s in C]+[n]
            if valid(v):
                assert build(v) == answer
                stats['strict'] += 1
            else:
                stats['collisions'] += 1

    # After fixing the sentinel branch, every true order ledger is
    # quadratic in the remaining independent switches. Interpolate from
    # zero, one and two, then compare every switch state by direct scan.
    sentinel = labels.get(0,-1)
    free = [i for i in range(len(cycles)) if i != sentinel]
    for state in range(1+int(sentinel >= 0)):
        def make(sub):
            pmt = tuple(D[x] if x in labels and
                        ((labels[x] == sentinel and state) or labels[x] in sub)
                        else x for x in names)
            return reanchor(pmt)
        def vec(sub):
            w = make(sub)
            l, ok = direct(w)
            count = sum(not lo[v] <= i <= hi[v] for i,v in enumerate(w,1))
            assert ok == (count == 0)
            return l+(count,)
        l0 = vec(set())
        u1 = {i:add(vec({i}),l0,-1) for i in free}
        u2 = {(i,j):add(add(add(vec({i,j}),l0,-1),u1[i],-1),u1[j],-1)
              for i,j in combinations(free,2)}
        for bits in product((0,1),repeat=len(free)):
            sub = [i for i,z in zip(free,bits) if z]
            answer = l0
            for i in sub:
                answer = add(answer,u1[i])
            for pair_ in combinations(sub,2):
                answer = add(answer,u2[pair_])
            assert vec(sub) == answer
            stats['interpolated'] += 1


def main():
    if not __debug__:
        raise RuntimeError('Requires Python assertions enabled')
    rng = Random(2291400)
    stats = dict(centers=0,badcenters=0,coupled_crossings=0,tested=[0,0,0],
                 legal=0,slides=0,zero_moved=0,strict=0,collisions=0,interpolated=0)
    for n in range(1,9):
        roots = list(range(1,n+1))
        cases = [roots,roots[::-1],roots[1:]+roots[:1]]
        for _ in range(3):
            cases.append(rng.sample(roots,n))
        for q in cases:
            one_case(q,rng,stats)
    print('All explicit assertions passed:',stats)


if __name__ == '__main__':
    main()
