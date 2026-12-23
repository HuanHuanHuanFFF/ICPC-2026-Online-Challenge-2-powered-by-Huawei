"""Lift every rank obstruction to legal fee and risk data."""
from dataclasses import replace
from itertools import permutations

from check_cases import base, check_input, direct, mask, shift
from check_spaces import Readings, rank


# n=4, labels 0..3. Row-major directed order excluding diagonal, then
# skew upper triangle. A nonzero D row gives coefficients in units of 3/B.
CLASSES = (
    ("01 02 03", (-2,-2,-2, 1,1,1, 1,1,1, 1,1,1), (), ()),
    ("01 02 12 20", (-1,5,-1, -1,-1,-1, -1,-1,-1, -1,-1,-1),
     (1,-1,0,1,0,0), (0,1,2,1)),
    ("03 12 13 20", (2,2,2, 2,2,8, -4,-4,2, -4,-4,2),
     (-1,0,0,0,-2,1), (0,1,0,1)),
    ("01 03 12 20 30", (-2,4,-2, 4,4,4, -2,-2,-2, -2,-2,4),
     (0,0,0,0,-1,1), (0,0,0,1)),
    ("01 12 13 20 30", (0,0,0, 1,0,0, 0,0,0, 0,0,0), (), ()),
    ("01 03 10 12 21 30", (-3,-3,3, 3,-3,3, 3,3,3, -3,-3,-3),
     (1,0,-1,1,0,0), (0,0,1,1)),
    ("01 02 13 21 30", (-5,-5,1, 7,1,1, 1,-5,1, 1,1,1),
     (1,1,-1,-1,1,0), (0,1,0,2)),
)


def check_pair(x, y):
    check_input(x)
    check_input(y)
    assert x.Q == y.Q and x.S == y.S and x.n == y.n
    hidden = 0
    for p in permutations(range(x.n)):
        a, b = direct(x, p), direct(y, p)
        assert a[2] <= x.B and b[2] <= y.B and a[0] == b[0]
        if a[1] != b[1]:
            hidden += 1
            assert not a[0], (p, a, b)
    assert hidden
    return hidden


def lift4(x, D, w, a):
    if not D:
        return x, x
    q = dict(zip(a.pairs, (6*v for v in D)))

    def delta(i, j):
        return q[i, j] if i < j else -q[j, i] if i > j else 0

    j = w.index(1)
    V = [delta(0, i)+delta(i, j)-delta(0, j) for i in range(4)]
    pp = tuple(1+v for v in w)
    old = [v+delta(0, i) for i, v in enumerate(V)]
    o = tuple(v+1-min(old) for v in old)

    def mean2(O, p):
        return 2*(sum(O)+sum(p)) + sum(O)*sum(p)-sum(v*u for v, u in zip(O, p))

    for k in range(100):
        oo = tuple(v+k*p for v, p in zip(V, pp))
        diff = mean2(oo, pp)-mean2(o, x.p)
        if min(oo) >= 0 and diff >= 0:
            break
    else:
        raise AssertionError("no positive lift")
    assert diff % 2 == 0
    prices = [1]*4
    prices[o.index(1)] += diff//2
    for i, j in a.pairs:
        assert oo[i]*pp[j] - oo[j]*pp[i] - o[i]+o[j] == q[i, j]
    return replace(x, O=o, q=tuple(prices)), replace(x, p=pp, O=oo)


def all_four():
    a = Readings(4)
    bad = {m for m in range(1 << a.a) if rank(a.rows(m)) < 18}
    maximal = {m for m in bad if all((m | (1 << i)) not in bad
                                     for i in range(a.a) if not (m >> i & 1))}
    generated = set()
    for tags, values, D, w in CLASSES:
        arcs = [tuple(map(int, t)) for t in tags.split()]
        W = dict(zip(a.edges, values, strict=True))
        group = set()
        for rev in (False, True):
            marks = [(j, i) if rev else (i, j) for i, j in arcs]
            x, y = lift4(mask(4, marks), D, w, a)
            y = replace(y, R=shift(y, lambda i, j: -W[j, i] if rev else W[i, j]))
            hidden = check_pair(x, y)
            group.update(a.mask((p[i], p[j]) for i, j in marks) for p in permutations(range(4)))
            if not rev:
                print(tags, "O", x.O, "q", x.q, "O'", y.O, "p'", y.p, "hidden", hidden)
        assert generated.isdisjoint(group)
        generated.update(group)
        print(f"  orbit={len(group)} rank={rank(a.rows(a.mask(arcs)))}")
    assert maximal == generated
    assert all(any(m & t == m for t in maximal) for m in bad)
    print(f"n=4 deficient={len(bad)} maximal={len(maximal)} orbits={len(CLASSES)}")


def small():
    for n in (2, 3):
        a = Readings(n)
        checked = 0
        for m in range(1 << a.a):
            missed = next((p for p in permutations(range(n))
                           if not (a.mask(zip(p, p[1:])) & m)), None)
            if missed is None:
                assert rank(a.rows(m)) == a.a
                continue
            x = mask(n, [e for i, e in enumerate(a.edges) if m >> i & 1])
            w = dict.fromkeys(zip(missed, missed[1:]), 1)
            if n == 3:
                w[missed[-1], missed[0]] = -1
            assert check_pair(x, replace(x, R=shift(x, lambda i, j: w.get((i, j), 0)))) == 1
            checked += 1
        print(f"n={n} deficient={checked} all lifted")


def five():
    n = 5
    a = Readings(n)
    for f in (set(), {(0, j) for j in range(1, n)},
              {(0, j) for j in range(2, n)} | {(j, 1) for j in range(2, n)} | {(1, 0)}):
        x = mask(n, f)
        if (0, 1) not in f:
            W = lambda i, j: int((i, j) == (0, 1))
        else:
            W = lambda i, j: -(n-2) if (i, j) in f else 1
        check_pair(x, replace(x, R=shift(x, W)))
    plus = {(0, 1), (1, 2), (2, 0)}
    for tri in (True, False):
        universe = list(permutations(range(3), 2)) if tri else [(0, 1), (1, 0), (2, 3), (3, 2)]
        checked = 0
        for m in range(1 << len(universe)):
            f = {e for j, e in enumerate(universe) if m >> j & 1}
            overlap = {(i, j) for i, j in f for u, v in f if i != u and j != v and (i, j) != (v, u)}
            if not overlap:
                continue
            if tri and not overlap <= plus:
                if overlap & plus:
                    continue
                f = {(j, i) for i, j in f}
            assert rank(a.rows(a.mask(f))) < 3*a.m
            x = replace(mask(n, f), p=(2,)*5, q=(1, 1, 2, 1, 1), O=(4, 0, 2, 2, 2), B=1000000)
            if tri:
                y = replace(x, O=(4, 1, 1, 2, 2), p=(2, 3, 1, 2, 2),
                            R=shift(x, lambda i, j: int((i, j) in f-plus)))
            else:
                y = replace(x, O=(4, 0, 3, 1, 2), p=(2, 2, 3, 1, 2))
            check_pair(x, y)
            checked += 1
        print(f"n=5 {'triangle' if tri else 'disjoint'} compact support cases={checked}")


if __name__ == "__main__":
    assert __debug__
    small()
    all_four()
    five()
