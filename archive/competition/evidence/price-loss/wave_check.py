"""Rational primal/dual bounds for given finite-price constants. No optimizer is imported."""
from decimal import Decimal,localcontext
from fractions import Fraction as F
from functools import lru_cache
from hashlib import sha256
import json
from pathlib import Path

from bounds import continuous,nexp,show,down,up

BASE=Path(__file__).resolve().parent
ETA=F('1e-35')


class Bracket:
    def __init__(self,x,y=None):
        self.lo=down(F(x))
        self.hi=up(F(y if y is not None else x))
        assert self.lo<=self.hi

    def __neg__(self):
        return Bracket(-self.hi,-self.lo)

    def __add__(self,x):
        b=as_bracket(x)
        return Bracket(self.lo+b.lo,self.hi+b.hi)

    __radd__=__add__

    def __sub__(self,x):
        return self+-as_bracket(x)

    def __rsub__(self,x):
        return as_bracket(x)-self

    def __mul__(self,x):
        b=as_bracket(x)
        values=[a*v for a in (self.lo,self.hi) for v in (b.lo,b.hi)]
        return Bracket(min(values),max(values))

    __rmul__=__mul__

    def __truediv__(self,x):
        b=as_bracket(x)
        assert b.lo>0
        return self*Bracket(1/b.hi,1/b.lo)

    def __rtruediv__(self,x):
        return as_bracket(x)/self

    def size(self):
        return max(abs(self.lo),abs(self.hi))


def as_bracket(v):
    return v if isinstance(v,Bracket) else Bracket(v)


@lru_cache(maxsize=None)
def exp(x):
    assert isinstance(x,F)
    if x>0:
        return 1/exp(-x)
    return Bracket(*nexp(-x))


def length_hint(value):
    # A number for an affine bound, never trusted to be an actual logarithm.
    with localcontext() as ctx:
        ctx.prec=52
        return -F(Decimal(value).ln())


def active(a,b,x,t,d,ref,branch):
    assert 0<x<t and 0<a<b<1
    A=exp(t)-1
    if branch=='l':
        # Low side of the exponential cap, with a line of slope A.
        v=as_bracket(ref)
        assert 0<v.lo<=v.hi<exp(-t).lo
        L=t
        cap=v*exp(t)
        slope=A
    elif branch=='r':
        # High side: the selected point of tangency is exp(-L), not ref.
        L=length_hint(ref)
        assert x<L<t
        v=exp(-L)
        cap=Bracket(1)
        slope=a*exp(L)-1
    else:
        assert branch=='j'
        L=t
        v=exp(-t)
        cap=Bracket(1)
    # Primal: this table obliges an observed price in (a,b).
    h=(v+(d-ETA))*exp(x)
    assert h.hi<=1 and h.lo>=0
    assert (h-a*x).hi<(cap-a*L).lo
    assert (h-b*x).hi<v.lo
    # Dual: no table at this price gap can have loss > d+ETA.
    point=(b*x-d*exp(x))/(exp(x)-1)
    derivative=(b*(1-x)-point)/(exp(x)-1)
    assert derivative.lo>0
    if branch=='j':
        slope=(b-a)/derivative
        assert slope.lo>=(a*exp(t)-1).hi and slope.hi<=A.lo
    assert slope.lo>0
    intercept=cap-v-a*L
    tangent=intercept+slope*(point-v-ETA)-(b-a)*x
    error=(slope*derivative-(b-a)).size()
    assert tangent.hi+t*error<0
    return branch


def inspect(row,t):
    d=F(row['d'])
    prices=list(map(F,row['prices']))
    k=row['K']
    assert k==len(prices)==len(row['contacts'])+1 and 0<prices[0]<=prices[-1]<1
    tau=min(t,F(1))
    first=prices[0]*tau*exp(-tau)
    assert d-ETA<first.lo<=first.hi<d+ETA and prices[0]*tau<=1
    L=length_hint(row['prices'][-1])
    assert 0<L<=t
    nominal=1-exp(-L)-prices[-1]*L
    assert nominal.lo>d-ETA and nominal.hi+t*(exp(-L)-prices[-1]).size()<d+ETA
    marks=''
    for a,b,(x,u,branch) in zip(prices,prices[1:],row['contacts']):
        marks+=active(a,b,F(x),t,d,u,branch)
    assert len(marks)==k-1
    limit=continuous(F(0),t)[0]
    gap=100*(d-ETA)-limit[1],100*(d+ETA)-limit[0]
    assert gap[0]>0
    return {'k':k,'branches':marks,'d':show(d-ETA,d+ETA,36),
            'raw_extra_over_continuous_limit':show(*gap,33)}


if __name__=='__main__':
    inputs=(BASE/'wave.json').read_bytes()
    reports={r['t']:[inspect(row,F(r['t'])) for row in r['entries']] for r in json.loads(inputs)}
    print(json.dumps({'wave_sha256':sha256(inputs).hexdigest(),'results':reports},indent=2))
