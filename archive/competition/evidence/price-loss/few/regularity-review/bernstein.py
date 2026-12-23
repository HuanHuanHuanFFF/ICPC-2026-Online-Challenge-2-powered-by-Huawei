"""Seven exact polynomial signs on 0 <= t <= 2. Standard library only."""
from fractions import Fraction as F
from math import comb, factorial
from pathlib import Path
import json

DEGREES = (23, 19, 11, 7, 6, 10, 16)


def polynomials(t):
    assert isinstance(t,F) and 0<t<=2
    l = F(1,2)-t/12+t**3/800
    u = F(1,2)-t/12+t**3/720
    el,eu = 2+23*t*t/250,2+t*t/10
    j=1-t/8
    b=1-u
    s0=lambda x: sum(F(i+1,factorial(i+2))*x**i for i in range(5))
    s1=lambda x: s0(x)+F(8,7)*x**5/840
    d=lambda a,y: y-(1-a)/a-1+a*j+(1-a)*t/(12*a)
    n=1-u*j-b*t/(12*u)
    m=b-F(1,8)-1/(12*u)
    r=F(1,6)-t*t/360
    return (
        (b-u*el*s1(t*u))/t**2,
        (l*eu*s0(t*l)-(1-l))/t**2,
        1-(1+t)*u+t*u*u*(1-t*u)/2,
        l*d(l,el),
        u*(m-t/10),
        u*((1-u/2)*m-t/10-u*n/2+r/2),
        l*u*eu*(b*m+b*b+r-t/10+b*d(l,eu)/eu-u*(b+u/6)*eu),
    )


def coefficients(row,n):
    # Interpolate (1+x)^n P(2x/(1+x)) at x=1,...,n+1 by finite differences.
    vals=[(1+x)**n*polynomials(F(2*x,1+x))[row] for x in range(1,n+2)]
    powers=[F(0)]*(n+1)
    basis=[F(1)]
    for k in range(n+1):
        for i,b in enumerate(basis):
            powers[i]+=b*vals[0]/factorial(k)
        vals=[b-a for a,b in zip(vals,vals[1:])]
        basis=[a-(k+1)*b for a,b in zip([F(0)]+basis,basis+[F(0)])]
    return [a/comb(n,k) for k,a in enumerate(powers)]


def verify(row,n,coeff):
    # Check a disjoint set of n+1 points using the Bernstein basis itself.
    assert len(coeff)==n+1 and min(coeff)>0
    for k in range(1,n+2):
        x=F(k,2*n+4)
        value=sum(comb(n,j)*b*x**j*(1-x)**(n-j) for j,b in enumerate(coeff))
        assert value==polynomials(2*x)[row]
    assert coeff[-1]==polynomials(F(2))[row]


if __name__=="__main__":
    assert __debug__
    result=[]
    for i,n in enumerate(DEGREES):
        cs=coefficients(i,n)
        verify(i,n,cs)
        low=min(cs)
        print(i+1,n,cs.index(low),low,low*10**6//1)
        result.append(dict(row=i+1,degree=n,minimum=str(low),argmin=cs.index(low),
                           coefficients=list(map(str,cs))))
    Path(__file__).with_name("bernstein.json").write_bytes((json.dumps(result,indent=2)+"\n").encode())
