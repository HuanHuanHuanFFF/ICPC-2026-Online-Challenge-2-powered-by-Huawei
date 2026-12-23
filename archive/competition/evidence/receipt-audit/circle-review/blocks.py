"""Conditional counts for a fixed number of contiguous relative triples."""
from collections import Counter
from itertools import permutations
from math import comb, factorial
from fractions import Fraction as F

from pairs import components, cyclic
from tally import accepted


def drop(shape, j):
    if not j:
        return shape
    i = shape.index(3)
    return shape[:i] + shape[i+j:]


def specified(shape, j, table):
    """Count the event containing j specified triples, without excluding others."""
    r = drop(shape, j)
    n = sum(r)
    if n == 0:
        if j == 1:  # three rotations were the same circular order
            return 1, F(1), F(1)
        return factorial(j-1)*3**j, F(2*j, 3), F(j, 3) + (F(1, 9) if j == 2 else 0)
    assert n >= 3
    ways = accepted(r) * 3**j * factorial(n+j-1) // factorial(n-1)
    skip = F(n-1, n+j-1)
    once = skip * j / (n+j-2)
    both = skip * (n-2) / (n+j-2)
    m1, m2 = F(table[r]["e_one"]), F(table[r]["e_two"])
    return ways, F(2*j, 3) + m1*skip, F(j, 3) + m1*once/3 + m2*both


def exact(shape, table):
    """Apply inclusion-exclusion. Output [count, sum of one-cycles, sum of two-cycles]."""
    t = shape.count(3)
    data = [specified(shape, j, table) for j in range(t+1)]
    out = []
    for m in range(t+1):
        sums = [F(0)]*3
        for h in range(t-m+1):
            ways, a, b = data[m+h]
            weight = (-1)**h * comb(t, m) * comb(t-m, h) * ways
            for i, stat in enumerate((1, a, b)):
                sums[i] += weight * stat
        assert all(v>=0 and v.denominator == 1 for v in sums)
        out.append(tuple(map(int, sums)))
    n, a, b = map(sum, zip(*out))
    assert n == accepted(shape)
    assert (F(a,n), F(b,n)) == (F(table[shape]["e_one"]), F(table[shape]["e_two"]))
    return out


def brute(s):
    """Check the conditional formula only on the small stored endpoint types."""
    n = sum(s)
    groups = []
    a, b = {}, {}
    offset = 0
    for m in s:
        labels = tuple(range(offset, offset+m))
        groups.append(labels)
        for i, x in enumerate(labels):
            a[x] = labels[-i]
            b[x] = labels[(1-i) % m]
        offset += m
    result = [[0]*3 for _ in range(s.count(3)+1)]
    for tail in permutations(range(1, n)):
        p = cyclic((0,)+tail)
        q = {x: p[b[a[x]]] for x in range(n)}
        if len(list(components(q))) != 1:
            continue
        blocks = sum(len(c)==3 and sum(p[x] in c for x in c)>=2 for c in groups)
        mid = Counter(map(len, components({x: p[b[x]] for x in range(n)})))
        result[blocks][0] += 1
        result[blocks][1] += mid[1]
        result[blocks][2] += mid[2]
    return list(map(tuple, result))


def analyze(old, new, table):
    small = {}
    types = {}
    for s in sorted({row["shape"] for row in old+new}):
        types[s] = exact(s, table)
        if sum(s)<=9 and 3 in s:
            direct = brute(s)
            assert types[s] == direct
            small[str(s)] = direct
    for row in old+new:
        k, x, y = types[row["shape"]][row["blocks"]]
        assert k > 0
        row["adjusted_one"] = str(F(x,k))
        row["adjusted_two"] = str(F(y,k))
        row["expected_blocks"] = str(F(sum(i*c[0] for i,c in enumerate(types[row["shape"]])),
                                          accepted(row["shape"])))
    return small
