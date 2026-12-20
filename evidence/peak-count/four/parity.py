"""Closed coefficient checks for the specified four-leaf parity family."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
from functools import lru_cache
from math import comb,exp,pi,sqrt


@lru_cache(None)
def coefficient(g,y,z,omit0,omit1):
    # Given the g center bits, remove the designated balanced leaf states
    # by inclusion-exclusion. The remaining Y is a sum of independent bits.
    bad=(g-z)*omit0+z*omit1
    count=0
    for j in range(bad+1):
        left=y-2*j
        if 0<=left<=4*(g-j):
            count+=(-6)**j*comb(bad,j)*comb(4*(g-j),left)
    assert count>=0
    return comb(g,z)*count


@lru_cache(None)
def raw_cmp(r,d,h):
    if h<0:return -raw_cmp(r,d+h,-h)
    x=F(h,1000*r)
    u=total=F(1)
    for j in range(1,8):
        u*=x/j
        total+=u
    upper=total+u*x/8/(1-x/9)
    low=(1000*r+d)*total-(1000*r+d+h)
    high=(1000*r+d)*upper-(1000*r+d+h)
    assert low*high>0
    return 1 if low>0 else -1


@lru_cache(None)
def score(g,r,d):
    with localcontext() as ctx:
        ctx.prec=65
        v=D(d)/(r or 1)
        mid=D(2*g)+(D(g)/(2*r) if r else 0)
        x=250+v/4
        Q=250-mid/4
        return 100*x/(Q+100*(11*g-1))*(-1-(mid+v)/1000).exp()


@lru_cache(None)
def recorded(g,r,d):
    # Bound exp(-a/b) between Taylor polynomials of degrees 31 and 32.
    # Both numbers are represented with common denominator 32! * b^32.
    b=1000*(r or 1)
    v=2*g*(r or 1)+(g//2 if r else 0)
    a=b+v+d
    assert 0<a<2*b
    num=den=power=1
    for k in range(1,33):
        power*=-a
        num=num*(b*k)+power
        den*=b*k
    bottom=den*(b-v+400*(r or 1)*(11*g-1))
    def nearest(top):
        return (2*10**12*(b+d)*top+bottom)//(2*bottom)
    z=nearest(num)
    assert z==nearest(num-power)
    assert not ((2*10**12*(b+d)*(num-power)+bottom)%(2*bottom)==0)
    assert z==int(score(g,r,d).quantize(D("1e-10"))*10**10)
    return z


def exact(g,r):
    assert g%2==0 and 0<=r<=250 and (not r or 250%r==0)
    if not r:
        num=2**g*coefficient(g,2*g,0,1,1)
        assert all(recorded(g,0,0)>recorded(g,0,d) for d in [-1,1])
        return num,num,None
    total=rounded=central=0
    for d in range(1-r,r):
        def good(h):
            real=raw_cmp(r,d,h)
            a,b=score(g,r,d),score(g,r,d+h)
            assert (a>b)-(a<b)==real
            return real>0,recorded(g,r,d)>recorded(g,r,d+h)
        left,right,up,down=(good(h) for h in (-r,r,1,-1))
        for j in range(2):
            if not left[j] or not right[j]: continue
            subtotal=0
            for z in range((d+g//2)%r,g+1,r):
                y=2*g+(d+g//2-z)//r
                assert 0<y<4*g
                subtotal+=coefficient(g,y,z,not up[j],not down[j])
            if j: rounded+=subtotal
            else:
                total+=subtotal
                if d==0: central=subtotal
    assert central<=total<=central+2*26**g and rounded<=total
    return total,rounded,central


def center(g,r):
    return sum(comb(4*g,2*g+j)*comb(g,g//2-r*j) for j in range(-(g//(2*r)),g//(2*r)+1))


def theta(g,r):
    return (1+2*sum(exp(-(0.5+2*r*r)*j*j/g) for j in range(1,1+int(10*sqrt(g)/r))))/(pi*g)


if __name__=="__main__":
    for g in [2,4,8,20,44]:
        print(f"g={g} n={11*g} denominator={32**g}")
        for r in [0,1,2,5,10,25,50,125,250]:
            total,rounded,mid=exact(g,r)
            if r:
                assert mid==center(g,r)
                theory=theta(g,r)
            else:
                theory=(5/8)**g*sqrt(5)/(4*sqrt(pi*g))
            print(f"r={r} real={total} recorded={rounded} central={mid} "
                  f"proportion={total/32**g:.12g} kept={rounded/total:.12g} "
                  f"asymptotic={theory:.12g}")
