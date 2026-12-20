"""Rational enclosures and exhaustive scalar fee ratio. No arbitrary problem instances."""
from fractions import Fraction as F
import json

DEN = 10**46


def up(z,d=DEN):
    return F(-(-z*d//1),d)


def down(z,d=DEN):
    return F(z*d//1,d)


def nexp(x):
    """Return lower and upper bounds on exp(-x) for 0 <= x <= 3."""
    assert isinstance(x,F) and 0 <= x <= 3
    # For the last remainder the terms strictly decrease unless x is zero.
    a,b = x.numerator,x.denominator
    top = bot = term = 1
    for k in range(1,60):
        top = top*b*k+term*(-a)
        term *= -a
        bot *= b*k
        if k==58:
            right = up(F(top,bot))
    return down(F(top,bot)),right


def show(lo,hi,n=26):
    """Round outwards. Only nonnegative quantities."""
    assert 0<=lo<=hi
    d=10**n
    return [f"{x//d}.{x%d:0{n}d}" for x in (lo*d//1,-(-hi*d//1))]


def scale(y,A):
    assert y>=0
    return y*A[0],y*A[1]


def mul(A,B):
    assert min(*A,*B)>=0
    return A[0]*B[0],A[1]*B[1]


def diff(A,B):
    return A[0]-B[1],A[1]-B[0]


def continuous(u,t):
    # a=1-t/(exp(t)-1), w=a/t, f*=exp(-a)*(1-exp(-t))/t-exp(-t)
    assert 0<t<=2 and u>=0
    l,h = nexp(t)
    left,right = 1-t*h/(1-h),1-t*l/(1-l)
    al = nexp(down(left))[1]
    ar = nexp(up(right))[0]
    raw = ar*(1-h)/t-h, al*(1-l)/t-l
    return scale(100,mul(nexp(u),raw)),(left/t,right/t)


def fees():
    n,U,H=500,50000,10000
    ranked=[]
    for h in range(1,501):
        for c in range(h+1):
            cheap = ((n-h)*H+h+(H-1)*c
                     +U*(h*(h+1)+(H-1)*c*(c-1))//2)
            move = U*((n-h)*H*h+(H-1)*c*(h-c))
            # Independent construction on the four task classes using group sums.
            blocks=[(n-h,0,H),(c,U,H),(h-c,U,1)]
            def total(bs):
                k=1
                total=0
                for count,O,p in bs:
                    total+=count*(k*p+O)+O*p*(count*(count-1)//2)
                    k+=count*O
                return total
            assert (cheap,cheap+move)==(total(blocks),total(reversed(blocks)))
            ranked.append((F(cheap,cheap+move),h,c,cheap,cheap+move))
    best,runner=sorted(ranked)[:2]
    assert best[0]<runner[0]
    assert best[1:]==(14,1,10120013,3408509470013)
    return len(ranked),best,runner


def report():
    size,best,runner=fees()
    rho=best[0]
    labels = {'unrestricted_total':(F(0),F('1.998')),
              'fixed_fee':(F(0),F('.998')),
              'native':(rho,F('1.998')-rho),
              'one_common_arc_or_smaller_n':(rho,F('1.996')-rho),
              'one_missing_millirisk':(rho,F('1.997998')-rho),
              '99800_hidden':(F(0),F(99800,99799)),
              'high_cost_budget_fraction_99999':(rho*F('0.99999'),F('.998')+(1-rho)*F('0.99999'))}
    rows={}
    for name,(u,t) in labels.items():
        y,w=continuous(u,t)
        rows[name]={'u':str(u),'t':str(t),'loss':show(*y),'w':show(*w)}
    return {'fee_pairs':size,'unique_fee_min':list(best[1:]),'runner':list(runner[1:]),
            'rho':show(rho,rho),'bounds':rows}


if __name__=='__main__':
    print(json.dumps(report(),indent=2))
