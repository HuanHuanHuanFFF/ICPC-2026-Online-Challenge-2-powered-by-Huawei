"""Verify the symmetric projection by its normal equations and finite thermal laws."""
from collections import defaultdict
from decimal import Decimal as D, localcontext
from itertools import permutations
from math import comb
from random import Random
from cost import full_range, invoice


def normal(n, balanced):
    rng = Random(661012+n)
    ids = range(n)
    out = [rng.randrange(11) for i in ids]
    p = [rng.randrange(1,8) for i in ids]
    if balanced:
        p, out = [1]*n, [int(i>=n//2) for i in ids]
    d = [[out[i]*p[j]-p[i]*out[j] for j in ids] for i in ids]
    s = list(map(sum,d))
    k = [[d[i][j]**2+s[i]*s[j]+sum(x*y for x,y in zip(d[i],d[j]))
          if i!=j else 0 for j in ids] for i in ids]
    r = list(map(sum,k))
    assert sum(r) == 0
    # K_0 + (n-1)K_u = K + row_i(K)+row_j(K), also zero at n=2.
    w = [[k[i][j]+r[i]+r[j] for j in ids] for i in ids]
    mean2 = invoice(out,p,ids) + invoice(out,p,ids[::-1])
    sigma12 = sum(x*x for x in s)+sum(x*x for row in d for x in row)//2
    eq = defaultdict(int)
    total = proj = 0
    for path in permutations(ids):
        x2 = 2*invoice(out,p,path)-mean2
        centered = 3*x2*x2 - sigma12
        fitted = 2*sum(w[i][j] for i,j in zip(path,path[1:]))
        for pair in zip(path,path[1:]):
            eq[pair] += centered-fitted
        total += centered**2
        proj += fitted**2
    assert not any(eq.values())
    print(f"n={n} balanced={balanced} directed columns={len(eq)} "
          f"normal equations OK X^2 fit={proj/total if total else None}")
    if balanced and total:
        assert abs(D(proj)/total - square_fit(n//2)) < D("1e-42")


def square_fit(m):
    variance = D(m*m*(2*m+1))/12
    k4 = -D(sum((m+i)**4-i**4 for i in range(1,m+1)))/120
    vproj = D(m*(2*m-1))/(m-1)*(D(m*m-1)/6)**2
    return vproj/(2*variance**2 + k4)


def sinh(y):
    return (y.exp()-(-y).exp())/2


def z(m, h):
    value = D(1)
    for i in range(1,m+1):
        value *= sinh((m+i)*h/2)/sinh(i*h/2)
    return value/comb(2*m,m)


def weighted(m, temp):
    sigma = (D(m*m*(2*m+1))/12).sqrt()
    t = D(temp) if temp else sigma/full_range(m)[1]
    h = t/sigma
    q = (-h).exp()
    ab = (1-q**m)/((1+q**m)*(1-q))
    a = ab*(1+q)/m-1
    b = ab*(1-q)/m
    even = D(m*(2*m-1))/(m-1)*a**2
    odd = D(m*(2*m-1))*b**2
    z1, z2 = z(m,h), z(m,2*h)
    fe = even/((z2+1)/(2*z1*z1)-1)
    fo = odd/((z2-1)/(2*z1*z1))
    f = (even+odd)/(z2/(z1*z1)-1)
    n = 2*m
    print(f"n={n} t={t:.9g} n*odd/t^2={n*odd/t**2:.11g} "
          f"n*even/t^4={n*even/t**4:.11g} n*fit={n*f:.11g} "
          f"n*odd_fit={n*fo:.11g} n*even_fit={n*fe:.11g} n*square_fit={n*square_fit(m):.11g}")
    if n>=100 and temp:
        assert (even>odd)==(temp==3)


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec = 52
        for n in range(2,9):
            normal(n,False)
            if n%2==0:
                normal(n,True)
        for m in [10,50,125,250]:
            for temp in [None,1,3]:
                weighted(m,temp)
        for t in [1,3]:
            print(f"limit t={t} n*fit={D(6*t*t+t**4)/((D(t*t)).exp()-1):.11g}")
