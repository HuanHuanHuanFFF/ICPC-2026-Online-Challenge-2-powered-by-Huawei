"""Convex-order checks and a rigorous four-task interaction sign certificate."""
from bisect import bisect_left
from collections import Counter, defaultdict
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
from itertools import combinations, permutations
from math import cosh, exp, factorial, fsum
from cost import invoice


def positive_part(words):
    a, s = sorted(words), [0]
    for x in a:
        s.append(s[-1]+x)
    def at(y):
        pos = bisect_left(a, y)
        return s[-1]-s[pos]-y*(len(a)-pos)
    return at


def forests(kind):
    directed = kind == "overlap-same"
    sign = -1 if kind == "matching-extreme" else 1
    p = [1, 3, 7, 1, 5, 11]
    ratios = ([0, 0, 0, 2, 2, 2] if sign < 0 else
              [0, 0, 0, 2, 2, 3] if directed else [0, 0, 1, 1, 3, 3])
    out = [x*y for x, y in zip(p, ratios)]
    ids = range(6)
    kernel = [[out[i]*p[j]-out[j]*p[i] for j in ids] for i in ids]
    row = list(map(sum, kernel))
    def K(i,j):
        return kernel[i][j]**2 + row[i]*row[j]+sum(a*b for a,b in zip(kernel[i],kernel[j]))
    def cross(e, f):
        i, j = e
        a, b = f
        return kernel[i][a]*kernel[j][b]+kernel[i][b]*kernel[j][a]
    support = ({(i,j) for i,j in permutations(ids,2) if ratios[i]==ratios[j]}
               if directed else {(0,3),(1,4),(2,5)} if sign < 0 else {(0,1),(2,3),(4,5)})
    frozen = defaultdict(list)
    data = []
    for path in permutations(ids):
        c = invoice(out, p, path)
        pairs = {(i, j) if directed or i<j else (j,i) for i,j in zip(path,path[1:])}
        present = sorted(pairs & support)
        for k in range(len(present)+1):
            for marks in combinations(present, k):
                frozen[marks].append(c)
        G = sum(3*i+j+1 for i,j in present)
        E = 5000-sum(100+10*i+5*j for i,j in present)
        data.append((c,G,E))
    all_words = frozen[()]
    N = len(all_words)
    mu2 = min(all_words)+max(all_words)
    V4 = sum((2*c-mu2)**2 for c in all_words)
    ref = positive_part(all_words)
    cuts = sorted(set(all_words))
    for marks, words in frozen.items():
        assert Counter(words)==Counter(mu2-c for c in words)
        fn = positive_part(words)
        assert all(sign*(N*fn(y)-len(words)*ref(y)) >= 0 for y in cuts)
        if not directed:
            delta6 = sum(K(*e) for e in marks)+sum(cross(e,f) for e,f in combinations(marks,2))
            assert 3*(N*sum((2*c-mu2)**2 for c in words)-V4*len(words))==2*delta6*N*len(words)
            assert len(words)==factorial(6-len(marks))*2**len(marks)
    B = max(all_words)
    print(f"{kind} forests={len(frozen)} knots={len(cuts)} stoploss checks={len(cuts)*len(frozen)}")
    for lam in (0,.002,2):
        weights = [(300+g)*exp(-lam*e/1000) for c,g,e in data]
        W = fsum(weights)
        z = fsum((2*c-mu2)**2*(w/W-1/N) for c,w in zip(all_words,weights))/(8*B**2)
        y = fsum(exp((mu2-2*c)/(2*B))*(w/W-1/N) for c,w in zip(all_words,weights))
        assert sign*z > 0 and 1-1e-9 <= y/z <= cosh((max(cuts)-min(cuts))/(2*B))+1e-9
        print(f"  lambda={lam} centered exponential difference={y:.9g} ratio={y/z:.9g}")


def bounds(x, even):
    # Positive arguments only. Taylor up to degree 18 with a geometric tail.
    assert 0 <= x <= 1
    k = 2 if even else 1
    lo = sum(x**i/factorial(i) for i in range(0, 19, k))
    j = 18+k
    return lo, lo+x**j/factorial(j)/(1-x**k/(j+1)**k)


def signs(L, B, scale):
    t = [scale*(x-1) for x in bounds(F(1,500), False)]
    a, b, c, d = [bounds(F(x,B), True) for x in (L,1,L+1,L-1)]
    lo = (5*a[0]-2*c[1]-d[1]-b[1]-1)/6
    hi = (5*a[1]-2*c[0]-d[0]-b[0]-1)/6
    products = [x*y for x in t for y in (lo,hi)]
    obj = (a[0]-c[1]+min(products), a[1]-c[0]+max(products))
    v = [x*(L*L-L-2)-3*(2*L+1) for x in t]
    def sign(pair):
        assert min(pair)>0 or max(pair)<0
        return 1 if min(pair)>0 else -1
    return sign(v), sign(obj)


def points(L, B, scale):
    Q, gain = ((400, 0) if scale == 1 else (0, 100))
    out, price, lam = [0,0,1,L], [1,1,1,L], D(".002")
    X, H = [], []
    for path in permutations(range(4)):
        bill = invoice(out, price, path)
        assert 3*L+4 <= bill <= 5*L+6 <= B
        edges = list(zip(path,path[1:]))
        hits = sum(int((u in (0,1) and v==2) or (v in (0,1) and u==2)) for u,v in edges)
        X.append((-D(bill)/B).exp())
        H.append((Q+gain*hits)*(-lam*(3-hits)).exp())
    observed = D(100)/(Q+300)*(sum(x*h for x,h in zip(X,H))/24 - sum(X)*sum(H)/(24*24))
    t = lam.exp()-1
    a,b,c,d = [(x.exp()+(-x).exp())/2 for x in [D(v)/B for v in (L,1,L+1,L-1)]]
    m = (2*c+d+a+b+1)/6
    w = (400*t if scale == 1 else 100*(1+t))
    predicted = D(100)/(Q+300)*(-3*lam-D(4*L+5)/B).exp()*w*(a-c+scale*t*(a-m))/6
    assert abs(observed-predicted) < D("1e-56")
    return observed


def thresholds(scale, V, J, gates):
    assert signs(V-1, 5*(V-1)+6, scale)[0] == -1
    assert signs(V, 5*V+6, scale)[0] == 1
    assert signs(J-1, 5*(J-1)+6, scale)[1] == -1
    assert signs(J, 5*J+6, scale)[1] == 1
    print(f"scale={scale} first positive variance L={V} first positive interaction at min full B L={J}")
    assert len(gates)==J-V
    for L,B in enumerate(gates,V):
        assert signs(L,B-1,scale)==(1,-1) and signs(L,B,scale)==(1,1)
        assert points(L,B-1,scale)<0<points(L,B,scale)
        print(f"  L={L} first positive B={B} score effects at min full B "
              f"and triple that B={points(L,5*L+6,scale):.10g}, {points(L,15*L+18,scale):.10g}")
    for L in [1, 10, J, 10000]:
        print(f"  L={L} score effect={points(L,5*L+6,scale):.10g}")


if __name__ == "__main__":
    for name in ("overlap-same", "matching-same", "matching-extreme"):
        forests(name)
    with localcontext() as ctx:
        ctx.prec = 64
        for scale, V, J in [(1,2999,3009),(2,1501,1505)]:
            # Bracket using the proved monotonicity, then certify both signs by fractions.
            gates=[]
            for L in range(V,J):
                lo, hi = 5*L+6, 10**7
                while hi-lo>1:
                    mid=(lo+hi)//2
                    if signs(L,mid,scale)[1]<0:
                        lo=mid
                    else:
                        hi=mid
                gates.append(hi)
            thresholds(scale,V,J,gates)
        # Same-ratio pair preferred by H. A hard cut reverses the sign.
        for B in [5,6]:
            g = [(-D(c)/B).exp() if c<=B else 0 for c in [4,5,6]]
            delta = (g[0]+g[2])/2-sum(g)/3
            assert (B==5)==(delta<0)
            print(f"same-ratio pair n=3 B={B} gated factor change={delta:.10g}")
