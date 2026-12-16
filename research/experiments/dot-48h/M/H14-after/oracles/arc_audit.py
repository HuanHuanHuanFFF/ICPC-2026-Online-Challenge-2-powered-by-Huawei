"""Small exact linear-algebra checker for T139/T140. Written by M; not run by M.
Use normal Python 3.10+ assertions. No file input, no output except stdout.
One synthetic poset per invocation; 1 <= n <= 6; labels 0..n-1 topologically sorted.
"""
from argparse import ArgumentParser
from fractions import Fraction as Q
from itertools import combinations, permutations
from math import gcd


def primitive(row):
    g = gcd(*row)
    return [x//g for x in row] if g > 1 else row


def add(basis, row):
    """Incrementally eliminate a row over Q, using only integers."""
    for i,w in enumerate(row):
        if not w:
            continue
        if i not in basis:
            basis[i] = primitive(row)
            return True
        v = basis[i]
        row = primitive([v[i]*x-w*y for x,y in zip(row,v)])
        # enumerate(row) would refer to the old list: restart after a pivot.
        return add(basis,row)
    return False


def orthogonal(basis, dim):
    for j in range(dim):
        if j in basis:
            continue
        z = [Q(0)]*dim
        z[j] = Q(1)
        for i in sorted(basis, reverse=True):
            row = basis[i]
            z[i] = -sum((row[t]*z[t] for t in range(i+1,dim)),Q(0))/row[i]
        yield z


def test(n, edges):
    ids = range(n)
    le = [[i == j for j in ids] for i in ids]
    for i,j in edges:
        assert 0 <= i < j < n
        le[i][j] = True
    for k in ids:
        for i in ids:
            if le[i][k]:
                for j in ids:
                    le[i][j] |= le[k][j]
    def free(i,j):
        return not le[i][j] and not le[j][i]
    pairs = [(i,j) for i,j in combinations(ids,2) if free(i,j)]
    d = len(pairs)
    def vec(i,j):
        return [int((u,v)==(i,j))-int((u,v)==(j,i)) for u,v in pairs]
    def linear(*terms):
        return [sum(z) for z in zip(*terms)]

    # Exhaustive truth reference. Each path contributes [1, actual arcs, orientations].
    width = 1+n*n
    rows, words = {}, []
    for w in permutations(ids):
        pos = [w.index(i) for i in ids]
        if any(pos[u] > pos[v] for u,v in edges):
            continue
        words.append((w,pos))
        row = [1]+[0]*(n*n)
        for i,j in zip(w,w[1:]):
            row[1+i*n+j] = 1
        row.extend(int(pos[i] < pos[j]) for i,j in pairs)
        add(rows,row)
    assert words
    actual = {k-width:r[width:] for k,r in rows.items() if k >= width}

    # Conditions under test. Use all exterior tasks, not just covers.
    equations, correction = {}, []
    for i,j in pairs:
        both = [k for k in ids if free(i,k) and free(j,k)]
        if len(both) > 1:
            add(equations,vec(i,j))
            for k in both:
                add(equations,linear(vec(k,i),vec(k,j)))
        for k in both:
            eq = linear(vec(i,j),vec(k,j),vec(i,k))
            correction.append((i,j,eq))
            if any(free(k,t) and ((le[t][i] and le[t][j]) or
                                    (le[i][t] and le[j][t])) for t in ids):
                add(equations,eq)
    # In the exterior test t=i or t=j never passes because i and j are incomparable.
    assert len(actual) == len(equations), (len(actual),len(equations))
    for row in equations.values():
        assert not add(actual,row[:]), row

    for price in orthogonal(equations,d):
        # Check the explicit arc formula against the original pair orientation score.
        D = [[Q(0)]*n for _ in ids]
        for (i,j),v in zip(pairs,price):
            D[i][j],D[j][i] = v,-v
        arc = [[Q(0)]*n for _ in ids]
        for a in ids:
            for b in ids:
                for u in ids:
                    for v in ids:
                        if le[u][a] and le[b][v]:
                            arc[a][b] += D[u][v]/2
                        if a != v and b != u and le[a][v] and le[u][b]:
                            arc[a][b] -= D[u][v]/2
        for i,j,eq in correction:
            val = sum(x*y for x,y in zip(eq,price))/Q(4)
            arc[i][j] += val
            arc[j][i] -= val
        residual = {sum(price[k] for k,(i,j) in enumerate(pairs) if pos[i]<pos[j])
                    -sum(arc[i][j] for i,j in zip(w,w[1:])) for w,pos in words}
        assert len(residual)==1, (price,residual)
    print("orders",len(words),"orientation_dim",d,"allowed_dim",d-len(actual),
          "arc_affine_dim",len(rows)-len(actual)-1)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("assertions must be enabled")
    ap = ArgumentParser(description=__doc__)
    ap.add_argument("n",type=int,choices=range(1,7))
    ap.add_argument("edges",nargs="*",help="arcs as i:j with 0<=i<j<n")
    args = ap.parse_args()
    test(args.n,[tuple(map(int,e.split(':'))) for e in args.edges])

