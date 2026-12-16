"""Independent rational checks on raw points; uses positive exp, not log."""
from fractions import Fraction as F
from dataclasses import dataclass

@dataclass(frozen=True)
class Amount:
    h: int                 # Q+G in thousandths
    cost: int
    risk: int              # E in thousandths


def exp_interval(x: F, terms: int = 24):
    """Rational enclosure of exp(x), 0<=x<=2, with a geometric upper tail."""
    if not (F(0) <= x <= F(2) and terms >= 1):
        raise ValueError("positive exp interval out of range")
    total = term = F(1)
    for j in range(1, terms+1):
        term = term*x/j
        total += term
    rest = (term*x/(terms+1))/(1-x/(terms+2))
    return total, total+rest


def raw_interval(a: Amount, budget: int, upper_h: int, terms: int = 24):
    """upper_h=1000*(Q+100(n-1)). U=0 is the special n=1, Q=0 case."""
    if not (0 <= a.h <= upper_h and 0 < a.cost <= budget and 0 <= a.risk <= 499000):
        raise ValueError("invalid score components")
    q = F(100*a.h, upper_h) if upper_h else F(100)
    x = F(a.cost, budget) + F(a.risk,500000)
    lo,hi = exp_interval(x,terms)
    return q/hi,q/lo


def cmp(a: Amount,b: Amount,budget: int):
    if not a.h or not b.h:
        return (a.h>0)-(b.h>0)
    d=F(a.cost-b.cost,budget)+F(a.risk-b.risk,500000)
    if d<0:
        return -cmp(b,a,budget)
    if d==0:
        return (a.h>b.h)-(a.h<b.h)
    if a.h<=b.h:
        return -1
    for terms in (3,7,15,31,63,127,255):
        lo,hi=exp_interval(d,terms)
        if a.h>hi*b.h:return 1
        if a.h<lo*b.h:return -1
    raise ArithmeticError("score ordering unresolved")


def floors(x: F, places: int = 10):
    den = 10**places
    v = (x.numerator*den)//x.denominator
    return ("-" if v<0 else "") + f"{abs(v)//den}.{abs(v)%den:0{places}d}"


def ceils(x: F, places: int = 10):
    return floors(F(-((-x.numerator*10**places)//x.denominator),10**places), places)
