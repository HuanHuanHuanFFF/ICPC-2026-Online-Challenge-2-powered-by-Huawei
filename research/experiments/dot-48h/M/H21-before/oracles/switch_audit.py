"""M: unrun, synthetic one-instance oracle for T197–200 and T203.
Python >=3.10, exact rational arithmetic. No external input or files.
Example future calls: python3 -B switch_audit.py ; ... --n 8 --seed 123 --pins '*0*1'
Do not run with -O. This is NOT a contest solver or timing benchmark.
"""
from argparse import ArgumentParser
from fractions import Fraction as F
from functools import lru_cache
from itertools import combinations, product
from math import prod
from random import Random


def dot(x, y):
    assert len(x) == len(y)
    return sum((a*b for a, b in zip(x, y)), F())


def mv(a, v):
    return [dot(x, v) for x in a]


def vm(v, a):
    return [dot(v, y) for y in zip(*a)]


def mul(a, b):
    return [vm(x, b) for x in a]


def eye(n):
    return [[F(i == j) for j in range(n)] for i in range(n)]


def plus(a, b, k=1):
    assert len(a) == len(b)
    return [[x+k*y for x, y in zip(u, v)] for u, v in zip(a, b)]


def outer(x, y):
    return [[u*v for v in y] for u in x]


def col(a, j):
    return [r[j] for r in a]


def inv(a):
    """Determinant and inverse, including the empty and singular cases."""
    n = len(a)
    b = [list(map(F, r))+u for r, u in zip(a, eye(n))]
    d = F(1)
    for j in range(n):
        t = next((i for i in range(j, n) if b[i][j]), None)
        if t is None:
            return F(), None
        if t != j:
            b[j], b[t] = b[t], b[j]
            d = -d
        row = b[j]
        d *= row[j]
        row = [x/row[j] for x in row]
        b[j] = row
        for i in range(n):
            if i != j and (v := b[i][j]):
                b[i] = [x-v*y for x, y in zip(b[i], row)]
    return d, [r[n:] for r in b]


def switched(base, pairs, bits):
    a = list(base)
    for (u, v), bit in zip(pairs, bits):
        if bit:
            a[u], a[v] = a[v], a[u]
    return a


def cycles(a):
    assert sorted(a) == list(range(len(a)))
    used = set()
    out = []
    for i in range(len(a)):
        if i not in used:
            c = []
            while i not in used:
                c.append(i)
                used.add(i)
                i = a[i]
            assert i == c[0]
            out.append(c)
    return out


def dyad(a, u, v):
    def e(i, j):
        return [F((i == k) - (j == k)) for k in range(1, len(a))]
    return e(u, v), e(a[u], a[v])


def lap(a):
    return [[F((i == j) - (a[i] == j)) for j in range(1, len(a))]
            for i in range(1, len(a))]


def moments(base, pairs, q, op, price, h0, delta):
    n = len(op)
    uv = [dyad(base, *p) for p in pairs]
    a = lap(base)
    for (u, v), w in zip(uv, q):
        a = plus(a, outer(u, v), w)
    d, r = inv(a)
    if not d:
        return d, r, None, None, None
    c = (sum(op)+sum(price) +
         (sum(op)*sum(price) - dot(op, price)
          + dot(op, mv(r, price))-dot(price, mv(r, op)))/2)
    # First-order term in the quality-tilted Laplacian.
    dr = [[F()]*n for i in range(n)]
    mu = h0 + dot(q, delta)
    for i, (u, v) in enumerate(uv):
        inc = q[i]*(1-q[i])*delta[i]
        x, y = mv(r, u), vm(v, r)
        mu += inc*dot(v, x)
        dr = plus(dr, outer(x, y), -inc)
    hc = mu*c + (dot(op, mv(dr, price))-dot(price, mv(dr, op)))/2
    return d, r, c, mu, hc


def compact(base, pairs, q):
    # Store the signed reverse of each merge, without assuming disjoint merge rows.
    a, terms = list(base), []
    for cyc in cycles(a)[1:]:
        i = cyc[0]
        u, v = dyad(a, 0, i)
        terms.append((u, [-x for x in v]))
        a[0], a[i] = a[i], a[0]
    assert len(cycles(a)) == 1
    k = len(terms)
    terms += [dyad(base, *p) for p in pairs]
    w = [F(1)]*k+list(q)
    r = len(w)
    order = cycles(a)[0]
    g = [[F(order.index(i) <= order.index(j)) for j in range(1, len(a))]
         for i in range(1, len(a))]
    left = [mv(g, u) for u, v in terms]       # transpose of G U
    right = [vm(v, g) for u, v in terms]
    m = [[dot(v, x) for x in left] for _, v in terms]
    d, invk = inv(plus(eye(r), [[v*w[i] for v in row] for i, row in enumerate(m)]))
    if not d:
        return d, None
    z = [[v*w[j] for j, v in enumerate(row)] for row in invk]
    h = plus(m, mul(m, mul(z, m)), -1)
    aa = plus(eye(r), mul(z, m), -1)
    bb = plus(eye(r), mul(m, z), -1)
    correction = [[F()]*len(g) for _ in g]
    for i, j in product(range(r), repeat=2):
        correction = plus(correction, outer(left[i], right[j]), z[i][j])
    return d, (plus(g, correction, -1), z, h, aa, bb, k)


def update(data, j, amount):
    _, z, h, a, b, k = data
    i = j+k
    ratio = 1+amount*h[i][i]
    if not ratio:
        return ratio, None
    gain = amount/ratio
    return ratio, (plus(z, outer(col(a,i), b[i]), gain),
                   plus(h, outer(col(h,i), h[i]), -gain),
                   plus(a, outer(col(a,i), h[i]), -gain),
                   plus(b, outer(col(h,i), b[i]), -gain))


def exact_mst(base, pairs, delta, valid):
    fav = [int(x > 0) for x in delta]
    a = switched(base, pairs, fav)
    parent = list(range(len(a)))

    def root(i):
        while parent[i] != i:
            i = parent[i]
        return i

    def join(i, j):
        i, j = root(i), root(j)
        if i == j:
            return False
        parent[i] = j
        return True

    for i, j in enumerate(a):
        join(i, j)
    for i in sorted(range(len(delta)), key=lambda k: abs(delta[k])):
        if join(*pairs[i]):
            fav[i] ^= 1
    possible = all(root(0) == root(i) for i in range(len(a)))
    assert possible == bool(valid)
    if not possible:
        return
    key = tuple(fav)
    score, _, pos = valid[key]
    assert score == max(row[0] for row in valid.values())
    gains = [d*(1-2*x) for d, x in zip(delta, fav)]
    for i, (a,b) in enumerate(pairs):
        lo, hi = sorted((pos[a], pos[b]))
        vals = [score+gains[i]+gains[j] for j, (u,v) in enumerate(pairs)
                if i != j and (lo < pos[u] < hi) != (lo < pos[v] < hi)]
        direct = [v[0] for k, v in valid.items() if k[i] != fav[i]]
        assert max(vals, default=None) == max(direct, default=None)


def parity(r, terms, mass):
    # Each T uses ascending reference order, odd T is augmented with 0.
    @lru_cache(maxsize=None)
    def pf(t):
        if not t:
            return F(1)
        i = t[0]
        total = F()
        for k in range(1, len(t)):
            j = t[k]
            z = F(1) if i == 0 else r[i-1][j-1]-r[j-1][i-1]
            total += (-1)**(k-1)*z*pf(t[1:k]+t[k+1:])
        return total

    for length in range(len(r)+1):
        for t in combinations(range(1, len(r)+1), length):
            brute = sum(w*(-1)**sum(p[i] > p[j] for i,j in combinations(t,2))
                        for w, _, _, p in terms)
            assert mass*pf(((0,) if length%2 else ())+t) == brute, t


def audit(base, pairs, q, rng):
    n, c = len(base)-1, len(pairs)
    assert all(0 <= u <= n for pair in pairs for u in pair)
    assert len(set(sum((list(pair) for pair in pairs), []))) == 2*c
    op = [rng.randrange(0, 13) for _ in range(n)]
    price = [rng.randrange(1, 17) for _ in range(n)]
    s = [[rng.randrange(101) if i*j and i != j else 0
          for j in range(n+1)] for i in range(n+1)]
    h0 = 1+sum(s[i][j] for i,j in enumerate(base))
    delta = [s[a][base[b]]+s[b][base[a]]-s[a][base[a]]-s[b][base[b]]
             for a,b in pairs]
    valid = {}
    for bits in product((0,1), repeat=c):
        a = switched(base, pairs, bits)
        circles = cycles(a)
        if len(circles) != 1:
            continue
        route = circles[0]
        val = 1+sum(s[i][j] for i,j in zip(route,route[1:]))
        assert val == h0+dot(delta,bits)
        length, cost = 1, 0
        for node in route[1:]:
            i = node-1
            cost += length*price[i]+op[i]
            length += op[i]
        valid[bits] = val, cost, {i:j for j,i in enumerate(route)}
    exact_mst(base,pairs,delta,valid)
    num = 0

    def check(probs, full=False):
        nonlocal num
        num += 1
        terms = [(prod(x if bit else 1-x for x,bit in zip(probs,bits)),h,cost,pos)
                 for bits,(h,cost,pos) in valid.items()]
        mass = sum((t[0] for t in terms), F())
        d,r,mc,mh,mhc = moments(base,pairs,probs,op,price,h0,delta)
        d2, data = compact(base,pairs,probs)
        assert d == d2 == mass
        if mass:
            assert data[0] == r
            assert mass*mc == sum(w*cost for w,h,cost,pos in terms)
            assert mass*mh == sum(w*h for w,h,cost,pos in terms)
            assert mass*mhc == sum(w*h*cost for w,h,cost,pos in terms)
            if full:
                parity(r,terms,mass)
        return mass, data, mh, mhc

    mass, data, mh, mhc = check(q, True)
    initial = mass
    if mass:
        # Risk zero, B chosen to admit every route. Verify rational tangent certificate.
        budget = 1+max(v[1] for v in valid.values())
        slope = mhc/(budget*mh)
        ticket = mh
        for i in range(c):
            if q[i] in (0,1):
                continue
            winners = []
            for bit in (0,1):
                child = q[:]
                child[i] = F(bit)
                m2, d2, h2, hc2 = check(child)
                mult, prediction = update(data, i, child[i]-q[i])
                assert mass*mult == m2
                if m2:
                    assert d2[1:5] == prediction
                    winners.append(((1+slope)*h2-hc2/budget, child, m2, d2))
            v, q, mass, data = max(winners, key=lambda t: t[0])
            assert v >= ticket
            ticket = v
        assert tuple(q) in valid and mass == 1
    print('OK', 'base',base,'pairs',pairs,'all_connected',len(valid),
          'initial_mass',str(initial),'moment_queries',num)


if __name__ == '__main__':
    assert __debug__
    ap = ArgumentParser()
    ap.add_argument('--n',type=int,default=7)
    ap.add_argument('--seed',type=int,default=41)
    ap.add_argument('--pins',default='')
    ap.add_argument('--shuffle',action='store_true',
                    help='arbitrary disconnected base, otherwise a split known tour')
    args = ap.parse_args()
    n = args.n
    assert 1 <= n <= 10
    rng = Random(args.seed)
    order = rng.sample(range(n+1), n+1)
    pairs = list(zip(order[::2], order[1::2]))
    base = list(range(1,n+1))+[0]
    if args.shuffle:
        rng.shuffle(base)
    else:
        u, v = pairs[0]
        base[u], base[v] = base[v], base[u]
    mask = args.pins.ljust(len(pairs),'*')
    assert len(mask) == len(pairs) and set(mask) <= set('*01')
    q = [F(rng.randrange(1,7),7) if x == '*' else F(int(x)) for x in mask]
    print('synthetic',vars(args),'q',q,flush=True)
    audit(base,pairs,q,rng)
