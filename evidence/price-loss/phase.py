"""Outward rational constants for the limit in knowledge/finite-prices.md."""
from fractions import Fraction as F
import json

from bounds import continuous,down,nexp,show,up


def ln_bigger(x):
    assert 1<x<5
    y=(x-1)/(x+1)
    assert 0<y<F(2,3)
    n=100
    term=y
    acc=F(0)
    for i in range(n):
        acc+=2*term/(2*i+1)
        term*=y*y
    return down(acc),up(acc+2*term/((2*n+1)*(1-y*y)))


def evaluate(t):
    gain,weights=continuous(F(0),t)
    a,b=down(t*weights[0]),up(t*weights[1])
    e0,e1=nexp(t)
    U,V=1/e1,1/e0
    u,v=1/nexp(a)[1],1/nexp(b)[0]
    m0,m1=down((U-v)/(t-a)),up((V-u)/(t-b))
    c0,c1=down((u-1)/b),up((v-1)/a)
    p0,p1=down(((U-1)/t-v)/(t-a)),up(((V-1)/t-u)/(t-b))
    assert m1>=m0>c1>=c0>p1>=p0>0
    l0=ln_bigger(down(m0/c1))[0]
    l1=ln_bigger(up(m1/c0))[1]
    r0=ln_bigger(down(c0/p1))[0]
    r1=ln_bigger(up(c1/p0))[1]
    assert l1<r0 or r1<l0
    g0=down(l0*r0/(l0+r0))
    g1=up(l1*r1/(l1+r1))
    return {'t':str(t),'d0_times_100':show(*gain),'b_minus':show(m0,m1),'c':show(c0,c1),'b_plus':show(p0,p1),
            'lambda':show(l0,l1),'mu':show(r0,r1),'gamma':show(g0,g1),
            'growth_per_price':show(nexp(g1)[0],nexp(g0)[1]),
            'phase_step':show(r0/(l1+r0),r1/(l0+r1))}


def first():
    x=F('0.471995077403827084550973660300879490')
    y=F('0.471995077403827084550973660300879491')
    inv0,inv1=nexp(F(1))
    assert nexp(F('1.998'))[1]<x<y<1
    assert 1-x-x*ln_bigger(1/x)[1]>x*inv1
    assert 1-y-y*ln_bigger(1/y)[0]<y*inv0
    return {'price':show(x,y),'worst_loss':show(x*inv0,y*inv1)}


if __name__=='__main__':
    print(json.dumps({'one_at_1.998':first(),'limits':[evaluate(F(x)) for x in ('.998','1.998')]},indent=2))
