"""Explicit balanced risk tables on fixed two-layer words. No input or optimizer."""
from collections import Counter
from hashlib import sha256
from itertools import product
from math import gcd
import json
import struct

from family import ring


def subgroups(m):
    # Horizontal kernel, vertical image, then one choice of lift.
    ds = [d for d in range(1, m+1) if m % d == 0]
    for a, b in product(ds, repeat=2):
        for c in range(a):
            if (m // b) * c % a:
                continue
            yield frozenset(((a*i+c*j) % m, b*j)
                            for i in range(m//a) for j in range(m//b))


def admissible(m, group):
    if m % 4:
        return len(group) % 5 != 0
    t = m // (4 * gcd(m, 3))
    return (all(i == j and i % 4 == 0 for i, j in group)
            and gcd(len(group), 4**t - (-1)**t) == 1)


def power_lift(m, k):
    # 4 divides m, k is the order of a subgroup of the diagonal four-step group.
    t = m // (4 * gcd(m, 3))
    modulus = 4**t - (-1)**t
    assert m % (4*k) == 0 and gcd(k, modulus) == 1
    w = m // k
    # Smallest signed representative of the group average in this finite ring.
    val = next((1 + a * modulus)//k for a in range(-k, k+1)
               if (1 + a * modulus) % k == 0 and 2*abs(1 + a * modulus) <= k*modulus)
    digits = []
    for _ in range(t):
        r = min((u for u in range(-2,3) if (val-u) % 4 == 0), key=lambda u: abs(val-u))
        digits.append(r)
        val = (val-r)//(-4)
    assert val == 0
    g = [int(j == 0) - k*a for j, a in enumerate(digits)]
    b = []
    for j in range(t):
        s = sum(g[(j-i) % t] * (-1)**i * 4**(t-1-i) for i in range(t))
        assert s % modulus == 0
        b.append(s//modulus)
    assert all(4*b[j] + b[j-1] == g[j] and abs(b[j]) <= k for j in range(t))
    spread, carry, target = {}, {}, {}
    for j in range(t):
        for h in range(k):
            key = ((-12*j + w*h) % m, w*h)
            cur = (2*(h+1)*b[j]+k)//(2*k)
            before = (2*h*b[j]+k)//(2*k)
            prev = (2*(h+1)*b[j-1]+k)//(2*k)
            e = int(j == 0) - (h+1)*digits[j] - 4*cur - prev
            assert abs(cur-before) <= 1 and -2 <= e <= 3
            assert h < k-1 or e == 0
            if cur != before:
                spread[key] = cur - before
            if e:
                carry[key] = e
            if digits[j]:
                target[key] = digits[j]
    split = {((2+2*i) % m, (2+2*i) % m): (-1)**i for i in range(w//2)}
    return spread, carry, target, split


def edge_coefficients(m, group):
    add, shift, mul = ring(m)
    one = {(0,0): 1}
    h = shift(one, -3)
    z = lambda i: shift(one, i, i)
    neg = lambda a: shift(a, scale=-1)
    u = add(one, mul(h,z(1)), z(-1))
    w = add(one, z(-2))
    l = add(one, shift(one,-1), z(-1))
    k = len(group)
    if m % 4:
        c = 1 if m % 5 else next(r for r in [-2,-1,1,2] if (k*r-3) % 5 == 0)
        target = dict.fromkeys(group, c)
        p = shift(u, 6)
        alt = add(*(shift(z(-2*i),scale=(-1)**i) for i in range(m//gcd(m,2))))
        a = add(one, neg(shift(z(1),3)), neg(shift(z(-1),6)), neg(shift(one,3)))
        q = add(neg(z(2)), neg(shift(one,6)), mul(alt,a))
        assert add(mul(p,u), mul(q,w)) == one
        f = mul(p, add(l,neg(target)))
        g = add(mul(q,l), neg(mul(q,target))) if k != m*m else add(mul(q,l), shift(target,scale=-sum(q.values())))
        assert max(map(abs,f.values()),default=0) <= 9
        assert max(map(abs,g.values()),default=0) <= 26
    else:
        spread, carry, symbol, split = power_lift(m,k)
        target = mul(l, symbol)
        t = add(one,z(1))
        cube = add(mul(h,mul(h,h)), mul(t,mul(h,h)), mul(h,mul(t,t)), mul(t,mul(t,t)))
        p = shift(cube,-1,-1)
        q = add(z(4),shift(z(3),scale=4),shift(z(2),scale=5),neg(mul(t,cube)))
        assert sum(map(abs,q.values())) <= 20
        f = mul(p,mul(l,spread))
        g = add(mul(q,mul(l,spread)),mul(l,mul(split,carry)))
        assert max(map(abs,f.values()),default=0) <= 15
        assert max(map(abs,g.values()),default=0) <= 23
    diff = sum(f.values()) - sum(g.values())
    rem = next(a for a in [0,1,-1,2,-2] if (m*a-diff) % 5 == 0)
    s = (m*rem - diff)//5
    assert abs(s) <= 4*m*m
    quotient, residue = divmod(abs(s),m*m)
    syz = {divmod(i,m): (quotient+(i < residue))*(1 if s>0 else -1)
           for i in range(m*m if quotient else residue)}
    f = add(f,mul(w,syz))
    g = add(g,neg(mul(u,syz)))
    assert add(mul(u,f),mul(w,g)) == add(l,neg(target))
    assert sum(f.values()) - sum(g.values()) == m*rem
    assert max(map(abs,f.values()),default=0) <= 17
    assert max(map(abs,g.values()),default=0) <= 38
    return f, g, target, rem


def fill(table, m, start):
    # Explicit integer completion for the tested tables. The paper proves
    # existence separately, without relying on these particular roundings.
    vertices = list(range(start,start+m))
    rows = {i:-sum(table[i]) for i in vertices}
    cols = {i:-sum(row[i] for row in table) for i in vertices}
    assert sum(rows.values()) == sum(cols.values())
    allow = {i:[j for j in vertices if i != j and (m == 3 or (j-i) % m != 1)] for i in vertices}
    for j in vertices:
        usable = [i for i in vertices if i != j and (m == 3 or (j-i) % m != 1)]
        q, r = divmod(cols[j],len(usable))
        for k, i in enumerate(usable):
            assert table[i][j] == 0
            table[i][j] = q+(k<r)
            rows[i] -= table[i][j]
    plus = [i for i in rows if rows[i] > 0]
    minus = [i for i in rows if rows[i] < 0]
    while plus:
        i, j = plus[-1], minus[-1]
        amount = min(rows[i], -rows[j])
        common = [k for k in allow[i] if j != k and (m == 3 or (k-j) % m != 1)]
        q, r = divmod(amount,len(common))
        for t, k in enumerate(common):
            table[i][k] += q + (t<r)
            table[j][k] -= q + (t<r)
        rows[i] -= amount
        rows[j] += amount
        if rows[i] == 0:
            plus.pop()
        if rows[j] == 0:
            minus.pop()
    assert not any(rows.values())


def materialize(m, group):
    n = 2*m
    d = [[0]*n for _ in range(n)]
    if m in (4,5):
        assert len(group) == 1
        return d, None
    f, g, target, rem = edge_coefficients(m, group)
    t = 3*m//2
    h = [2*m+1] + [2*m-i for i in range(1,m-1)] + [2]
    incoming = [t - h[-i] for i in range(m)]
    out = sum(incoming) + 1 - rem
    assert abs(out) <= m
    outgoing = [(i<abs(out)) * (1 if out>0 else -1) for i in range(m)]
    for i in range(m):
        for j in range(m):
            d[i][j+m] = f.get(((-i) % m,(-j) % m),0) + outgoing[i]
            d[j+m][i] = g.get(((1-i) % m,(-j) % m),0) + incoming[i] + (j==m-1)
        if m>3:
            d[i][(i+1) % m] = outgoing[i] + incoming[(i+1) % m]
            d[i+m][m+(i+1) % m] = int(i==m-1)
    fill(d,m,0)
    fill(d,m,m)
    return d, target


def inspect(m, group, digest):
    assert admissible(m,group)
    d, target = materialize(m,group)
    n = 2*m
    assert all(sum(row) == 0 for row in d)
    assert all(sum(col) == 0 for col in zip(*d))
    assert all(d[i][i] == 0 for i in range(n))
    bound = max(abs(c) for row in d for c in row)
    assert bound <= 500, (m, len(group), bound)
    digest.update(struct.pack('>HH',m,len(group)))
    for row in d:
        digest.update(struct.pack('>'+str(n)+'h',*row))
    # Independent physical layer order and all possible shifted starts.
    word = 'AB' + 'A'*(m-2) + 'B'*(m-2) + 'AB'
    a = [i for i,c in enumerate(word) if c=='A']
    b = [i for i,c in enumerate(word) if c=='B']
    aa = [sum(d[(j-u)%m][(j+1-u)%m] for j in range(m-1) if a[j]+1 == a[j+1])
          for u in range(m)]
    bb = [sum(d[m+(j-v)%m][m+(j+1-v)%m] for j in range(m-1) if b[j]+1 == b[j+1])
          for v in range(m)]
    ab = [(a.index(i),b.index(i+1)) for i in a if i+1 in b]
    ba = [(b.index(i),a.index(i+1)) for i in b if i+1 in a]
    penalty = {}
    actual = 0
    for u,v in product(range(m),repeat=2):
        cost = n+1+n-a[u]+(a[u]<b[v])
        discount = aa[u]+bb[v]
        discount += sum(d[(i-u)%m][m+(j-v)%m] for i,j in ab)
        discount += sum(d[m+(i-v)%m][(j-u)%m] for i,j in ba)
        penalty[u,v] = cost + 500*(n-1) - discount
        if m <= 16 or (u,v) in ((0,0),(0,m-1),(m-1,m-1),(m-1,0),(m//2,m//3)):
            order = [(a.index(i)-u)%m if c=='A' else m+(b.index(i)-v)%m for i,c in enumerate(word)]
            assert sorted(order) == list(range(n))
            fee, tokens, risk = 0, 1, 0
            for j, task in enumerate(order):
                fee += (1+(task==m))*tokens + (task==0)
                tokens += task==0
                if j:
                    risk += 500-d[order[j-1]][task]
            assert fee == cost and fee <= 500000
            assert fee+risk == penalty[u,v]
            actual += 1
    if target is not None:
        assert len({p-target.get(key,0) for key,p in penalty.items()}) == 1
    if m <= 16:
        allowed = set(penalty)
    elif m % 4:
        # A nonconstant two-level table with one level exactly on the given H.
        if len(group) != m*m:
            assert {ij for ij in penalty if penalty[ij]==penalty[0,0]} == group
        else:
            assert len(set(penalty.values())) == 1
        allowed = None
    else:
        # Check the full translate condition on the necessary diagonal group.
        allowed = {(j,j) for j in range(0,m,4)}
    if allowed is not None:
        found = {(i,j) for i,j in allowed if all(penalty[(u+i)%m,(v+j)%m] == p
                                                for (u,v),p in penalty.items())}
        assert found == group, (m, group, found)
    return dict(m=m, group_size=len(group), max_tick_change=bound, direct=actual,
                phases=m*m, scores=len(set(penalty.values())))


def run():
    digest = sha256()
    small = []
    for m in range(3,17):
        groups = list(subgroups(m))
        assert len(set(groups)) == len(groups)
        rows = [inspect(m,h,digest) for h in groups if admissible(m,h)]
        small.append(dict(m=m, total=len(groups), realized=len(rows), direct=sum(r['direct'] for r in rows),
                          max_tick_change=max(r['max_tick_change'] for r in rows),
                          subgroup_orders=dict(sorted(Counter(r['group_size'] for r in rows).items()))))
    large = []
    for m,k in [(20,1),(24,2),(28,7),(44,11),(128,32),(248,62)]:
        h = frozenset((i,i) for i in range(0,m,m//k))
        large.append(inspect(m,h,digest))
    for m,step in [(249,1),(250,125)]:
        large.append(inspect(m,frozenset(product(range(0,m,step),repeat=2)),digest))
    return dict(small=small,large=large,sha256=digest.hexdigest())


if __name__ == '__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))
