"""Integer Taylor brackets on the explicitly stated constants."""
from fractions import Fraction as F
from decimal import Decimal,localcontext

SCALE=10**34


def show(x):
    with localcontext() as ctx:
        ctx.prec=28
        return str(Decimal(x.numerator)/x.denominator)


def neg(x):
    assert 0<=x<=2
    p,q=x.numerator,x.denominator
    a=b=term=1
    for k in range(1,43):
        term *= -p
        a,b = a*q*k+term,b*q*k
    lo=(a*43*q-term*p)*SCALE//(b*43*q)
    hi=-(-a*SCALE//b)
    assert 0<lo<=hi<=lo+2
    return F(lo,SCALE),F(hi,SCALE)


def upper_value(rho):
    d=F(999,500)-rho
    ul,uh=neg(d)
    al,ah=d*ul/(1-ul),d*uh/(1-uh)
    gl=(1-uh)*neg(1-al)[0]/d-uh
    gh=(1-ul)*neg(1-ah)[1]/d-ul
    l,h=neg(rho)
    return 100*l*gl,100*h*gh


def fee_limit():
    # Endpoint reduction leaves only 1000 scalar comparisons.
    best=None
    for a in range(1,501):
        for c in (0,1):
            b=500-a+c
            base=500+9999*b+25000*a*(a+1)
            width=50000*(a*(500-a)+9999*(a*b-c*c))
            ratio=F(base,base+width)
            if best is None or ratio<best[0]:
                best=ratio,(a,b,c,base,base+width)
    rho,params=best
    assert params==(14,487,1,10120013,3408509470013)
    assert 1/rho-1>F(125_000_000_000_000,499_950_000)
    assert 1/neg(F(3,2))[0]<F('4.5') and 1/neg(F(2))[0]<F('7.4')
    assert 1/neg(F(3,2))[1]>F('4.45')
    assert 1/neg(F(499,500))[1]>F('2.7')
    assert neg(F(3,2))[0]**2>F(1,21)
    lo,hi=upper_value(rho)
    assert F('8.21392740949')<lo<hi<F('8.21392740950')
    return dict(endpoint=params,rho=str(rho),upper=[show(lo),show(hi)],
                continuous=[show(x) for x in upper_value(F(0))])
