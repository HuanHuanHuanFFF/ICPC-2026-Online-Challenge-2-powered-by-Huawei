"""Positive exponential series with a geometric remainder, outward rational bounds."""
from fractions import Fraction as F
from functools import lru_cache


def floor(x,d=50):
    return F((x.numerator*10**d)//x.denominator,10**d)


def ceil(x,d=50):
    return -floor(-x,d)


@lru_cache(maxsize=None)
def exp_bounds(x):
    x=F(x)
    assert abs(x)<=3
    a,b=abs(x.numerator),x.denominator
    total=den=p=1
    for j in range(1,46):
        p*=a
        total=total*(b*j)+p
        den*=b*j
    low=F(total,den)
    high=low+F(p*a,den*b*46)/(1-F(a,47*b))
    if x<0:
        return floor(1/high),ceil(1/low)
    return floor(low),ceil(high)


def lo(x):
    return exp_bounds(x)[0]


def hi(x):
    return exp_bounds(x)[1]


def dec(x,d=25):
    nr=x.numerator*10**d//x.denominator
    n=abs(nr)
    return ('-' if nr<0 else '')+f'{n//10**d}.{n%10**d:0{d}}'


def interval(x,d=25):
    assert x[0]<=x[1]
    return [dec(floor(x[0],d),d),dec(ceil(x[1],d),d)]


def score(h,u,c,b,r):
    a=F(100*h,u)
    t=-F(c,b)-F(r,500000)
    return (a*lo(t),a*hi(t))


def difference(y,x):
    return y[0]-x[1],y[1]-x[0]
