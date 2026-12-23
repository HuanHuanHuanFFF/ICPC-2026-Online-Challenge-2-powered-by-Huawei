"""Integer-grid examples with direct and factored scoring, all permutations."""
from collections import Counter
from dataclasses import asdict, dataclass, replace
from decimal import Decimal, localcontext
from fractions import Fraction as F
from itertools import combinations, permutations
import json
import sys


@dataclass(frozen=True)
class Input:
    n: int
    L: int
    B: int
    Q: tuple     # Q, S and R in thousandths
    O: tuple
    p: tuple
    q: tuple
    S: tuple
    R: tuple
    # All examples have empty precedence, windows [1,n].


def matrix(n, f):
    return tuple(tuple(f(i, j) if i != j else 0 for j in range(n)) for i in range(n))


def base(n, Q=0):
    return Input(n, 1, 500000, (Q,) + (0,) * (n-1), (0,)*n, (1,)*n, (1,)*n,
                 matrix(n, lambda i, j: 0), matrix(n, lambda i, j: 500))


def shift(x, f):
    return matrix(x.n, lambda i, j: x.R[i][j] + f(i, j))


def mask(n, marks):
    return replace(base(n), S=matrix(n, lambda i, j: 1000 * int((i, j) in marks)))


def cases():
    x = replace(base(1), B=1)
    yield "n1", x, replace(x, Q=(100000,)), "equal"

    x = base(3)
    yield "all_zero", x, replace(x, O=(10, 0, 0)), "equal"

    x = base(2, 1000)
    yield "n2", x, replace(x, O=(1, 0), R=shift(x, lambda i, j: -2+i)), "equal"
    x = base(3, 1000)
    y = replace(x, O=(2, 0, 0), R=shift(x, lambda i, j: -2 - 2*((i == 0) - (j == 0))))
    yield "n3", x, y, "equal"

    s = matrix(4, lambda i, j: 20000 + 4000*(4*i+j))
    x = replace(base(4, 100000), S=s, O=(2, 6, 4, 8), p=(1, 3, 2, 1))
    y = replace(x, Q=(50000,)*4, S=matrix(4, lambda i, j: 5*s[i][j]//4 - 25000),
                O=tuple(a+b for a, b in zip(x.O, x.p)), R=shift(x, lambda i, j: -8))
    yield "normalized", x, y, "equal"
    x = replace(x, Q=(5000,)*4, S=matrix(4, lambda i, j: s[i][j]//2))
    y = replace(x, Q=(10000,)*4, S=s, q=(2,)*4)
    yield "scaled", x, y, "ratio"
    labels = dict(zip(permutations(range(3), 2), (1000 << t for t in range(6))))
    x = replace(base(3, 10000), S=matrix(3, lambda i, j: labels[i, j]))
    y = replace(x, S=matrix(3, lambda i, j: labels[i, j]+1000))
    yield "order", x, y, "order"

    x = replace(base(4), S=matrix(4, lambda i, j: 1000*int(abs(i-j) != 1)),
                q=(1, 2, 1, 1), O=(7, 1, 5, 1))
    w = dict(zip(combinations(range(4), 2), (1, -1, 1, -1, -1, 1)))
    y = replace(x, O=(4, 2, 4, 0), p=(1, 2, 2, 1),
                R=shift(x, lambda i, j: w[i, j] if i < j else -w[j, i]))
    yield "mask4", x, y, "equal"

    x = replace(mask(5, {(0, 1)}), O=(0, 1, 0, 0, 0))
    y = replace(x, O=(1, 0, 0, 0, 0), R=shift(x, lambda i, j: -int((i, j) == (0, 1))))
    yield "single", x, y, "equal"
    x = replace(mask(5, {(0, 1), (1, 2), (2, 0)}), p=(2,)*5,
                O=(4, 0, 2, 2, 2), q=(1, 1, 2, 1, 1))
    y = replace(x, O=(4, 1, 1, 2, 2), p=(2, 3, 1, 2, 2))
    yield "triangle", x, y, "equal"
    x = replace(x, S=mask(5, {(0, 1), (1, 0), (2, 3), (3, 2)}).S)
    y = replace(x, O=(4, 0, 3, 1, 2), p=(2, 2, 3, 1, 2))
    yield "disjoint", x, y, "equal"

    f = {(0, i) for i in range(2, 5)} | {(i, 1) for i in range(2, 5)} | {(1, 0)}
    x = mask(5, f)
    yield "extremal", x, replace(x, R=shift(x, lambda i, j: int((i, j) == (0, 1)))), "equal"

    x = replace(base(2, 100000), O=(1, 0), B=10**15, R=matrix(2, lambda i, j: 0))
    yield "rounding", x, replace(x, B=10**14), "order"
    x = replace(base(2, 1000), O=(1, 0), p=(1, 4), L=99999)
    y = replace(x, q=(2, 1), R=shift(x, lambda i, j: -1))
    yield "budget", x, y, "budget"


def check_input(x):
    def valid(seq, lo, hi):
        assert len(seq) == x.n and all(type(t) is int and lo <= t <= hi for t in seq)

    assert 1 <= x.n <= 500 and 1 <= x.B <= 10**15 and 1 <= x.L <= 200000
    for v in (x.n, x.B, x.L):
        assert type(v) is int
    valid(x.Q, 0, 100000)
    valid(x.O, 0, 50000)
    valid(x.p, 1, 10000)
    valid(x.q, 1, 10000)
    for array, limit in [(x.S, 100000), (x.R, 1000)]:
        assert len(array) == x.n
        for i, row in enumerate(array):
            valid(row, 0, limit)
            assert row[i] == 0


def direct(x, path):
    assert sorted(path) == list(range(x.n))
    length, cost, gain, risk = x.L, 0, 0, 0
    for k, i in enumerate(path):
        assert 1 <= k+1 <= x.n
        cost += length*x.p[i] + x.O[i]*x.q[i]
        length += x.O[i]
        if k:
            gain += x.S[path[k-1]][i]
            risk += x.R[path[k-1]][i]
    U = sum(x.Q) + 100000*(x.n-1)
    X = F(sum(x.Q)+gain, U) if U else F(1)
    return X, F(cost, x.B)+F(risk, 500000), cost


def factored(x, path):
    U = sum(x.Q) + 100000*(x.n-1)
    C0 = x.L*sum(x.p) + sum(o*q for o, q in zip(x.O, x.q))
    mean2 = 2*C0 + sum(x.O)*sum(x.p) - sum(o*p for o, p in zip(x.O, x.p))
    skew = sum(x.O[u]*x.p[v]-x.O[v]*x.p[u] for u, v in combinations(path, 2))
    z = sum(F(sum(x.Q)+(x.n-1)*x.S[u][v], (x.n-1)*U) for u, v in zip(path, path[1:]))
    adjacency = sum(F(x.R[u][v], 500000) for u, v in zip(path, path[1:]))
    return z if x.n > 1 else F(1), F(mean2+skew, 2*x.B)+adjacency, F(mean2+skew, 2)


def compare(a, b):
    """Sign of X exp(-T) difference via rational Taylor tail bounds."""
    x, s, _ = a
    y, t, _ = b
    if not x or not y or s == t:
        return int(x > y) - int(x < y)
    if s < t:
        return -compare(b, a)
    z = s-t
    term = total = F(1)
    for j in range(1, 100):
        term *= z/j
        total += term
        if x <= y*total:
            return -1
        if z < j+2 and x >= y*(total + term*z/(j+1)/(1-z/(j+2))):
            return 1
    raise ArithmeticError("unresolved comparison")


def display(a):
    x, t, _ = a
    with localcontext() as c:
        c.prec = 80
        d = lambda f: Decimal(f.numerator)/Decimal(f.denominator)
        return format(100*d(x)*(-d(t)).exp(), ".10f")


def check(name, x, y, expected):
    assert x.n == y.n
    for z in (x, y):
        check_input(z)
    table = []
    ratios = set()
    counts = Counter()
    for path in permutations(range(x.n)):
        a, b = (direct(z, path) for z in (x, y))
        assert a == factored(x, path) and b == factored(y, path)
        ok_a, ok_b = a[2] <= x.B, b[2] <= y.B
        assert ok_a and (ok_b or (name == "budget" and path == (0, 1)))
        assert bool(a[0]) == bool(b[0])
        if a[0]:
            ratios.add((b[0]/a[0], b[1]-a[1]))
        same = compare(a, b) == 0
        assert same == (a[0] == b[0] and (not a[0] or a[1] == b[1]))
        counts.update(dict(routes=1, valid_y=ok_b, pos=bool(a[0]), dT=a[1] != b[1],
                           equal=same, rounded=display(a) == display(b)))
        if name == "mask4":
            assert (a[1] != b[1]) == (path in ((0, 1, 2, 3), (3, 2, 1, 0)))
        if name == "rounding":
            assert display(a) == display(b) == "50.0000000000"
        if name == "budget" and not ok_b:
            assert a[0] > 0 and a[2] == 500000 and b[2] == 500001
        table.append((a, b))
    assert counts["valid_y"] > 0
    assert (counts["equal"] == len(table)) == (expected in ("equal", "budget"))
    assert (len(ratios) <= 1) == (expected != "order")
    if name in {"single", "disjoint", "triangle", "extremal"}:
        assert 0 < counts["dT"] <= len(table) - counts["pos"]
    # Equal or proportional vectors have identical weak order automatically.
    if expected in ("order", "ratio"):
        for (a, b), (u, v) in combinations(table, 2):
            assert compare(a, u) == compare(b, v)
    return {k: int(v) for k, v in counts.items()}


if __name__ == "__main__":
    assert __debug__
    for name, x, y, expected in cases():
        result = check(name, x, y, expected)
        if "--data" in sys.argv:
            print(json.dumps(dict(name=name, x=asdict(x), y=asdict(y), expected=expected),
                             separators=(",", ":")))
        else:
            print(name, expected, " ".join(f"{k}={v}" for k, v in result.items()))
