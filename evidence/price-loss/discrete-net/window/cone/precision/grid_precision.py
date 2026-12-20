"""Dyadic and decimal counts in the explicitly given price triangles."""
from pathlib import Path
from fractions import Fraction as F
from math import lcm
import sys
import json

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from region import A,m,N,a,W,HI,D,CH,d,t0,box,low,show


def sumfloors(n,a0,b,c):
    # Sum floor((a0*i+b)/c) for i=0..n-1. Integer transposition.
    assert n>=0 and c>0
    acc = 0
    while True:
        q,a0 = divmod(a0,c)
        s,b = divmod(b,c)
        acc += q*n*(n-1)//2+s*n
        k,r = divmod(a0*n+b,c)
        if k==0:
            return acc
        n,a0,b,c = k,c,r,a0


def edge(start,stop,affine,sign,ceil_minus_one):
    s,z = (sign*x for x in affine)
    h = lcm(s.denominator,z.denominator)
    u,v = int(h*s),int(h*z)
    return sumfloors(stop-start,u,v+u*start-int(ceil_minus_one),h)


def pieces(k,S,T,strict):
    # lambda=i/S, mu=j/T. t=j*dt.
    risk,tau,tm = box(k)
    dt = F(N,500000*T)
    y = F(S*CH,N*D)
    first = max(1,tm//dt+1 if strict else -(-tm//dt))
    last = -(-t0//dt)-1 if strict else t0//dt
    mid = tau//dt
    left = (y*(m-HI)*dt/(1-a),y*(W-A)/(1-a))
    right = (y*(risk-m)*dt/a,y*(A-risk*tau)/a)
    above = (-y*m*dt/a,y*A/a)
    for l,h,top in ((first,min(last,mid),right),(max(first,mid+1),last,above)):
        if l<=h:
            yield l,h+1,left,top


def cells(p,q,left,top,strict):
    return edge(p,q,top,1,strict)+edge(p,q,left,-1,strict)+(q-p)


def count(k,S,T,strict):
    result = [cells(*seg,strict) for seg in pieces(k,S,T,strict)]
    assert all(x>=0 for x in result)
    return sum(result)


def margin(k,x,y):
    risk,tau,_ = box(k)
    t = N*y/500000
    u = N*x*D/CH
    lhs = A-m*t-a*u-max(0,risk*(tau-t))
    rhs = A-W+(HI-m)*t+(1-a)*u
    return min(lhs,rhs)/N


def firsthit(k,base,strict):
    def npoints(b):
        return count(k,base**b,base**b,strict)
    hi = 60 if base==2 else 20
    lo = 0
    assert npoints(lo)==0 and npoints(hi)>0
    while hi-lo>1:
        b = (hi+lo)//2
        if npoints(b):
            hi = b
        else:
            lo = b
    den = base**hi
    for p,q,L,H in pieces(k,den,den,strict):
        if not cells(p,q,L,H,strict):
            continue
        while q-p>1:
            j = (p+q)//2
            if cells(p,j,L,H,strict):
                q = j
            else:
                p = j
        x = L[0]*p+L[1]
        i = x//1+1 if strict else -(-x//1)
        delta = margin(k,F(i,den),F(p,den))
        assert delta>0 if strict else delta>=0
        return hi,npoints(hi),i,p
    raise AssertionError


def box_radius(k):
    risk,tau,_ = box(k)
    left = a*D/CH+F(m,500000)
    right = (1-a)*D/CH+F(HI-m,500000)
    side = a*D/CH+F(abs(m-risk),500000)
    Z = (1-a)*left+a*right
    if k:
        r = d*(t0-tau)/(Z-d*(left-side)/risk)
        t = tau-r*(left-side)/risk
    else:
        r = d*t0/(Z+d/500000)
        t = r/500000
    u = (A-m*t-left*r)/a
    assert A-W+(HI-m)*t+(1-a)*u==r*right
    if k:
        assert A-m*t-a*u-risk*(tau-t)==side*r
    rho = r/N
    x,y = u*CH/(N*D),t*500000/N
    assert x>rho and y>=rho and (k==0)==(y==rho)
    for i in (-1,1):
        for j in (-1,1):
            assert margin(k,x+i*rho,y+j*rho)>=0
    return rho,x,y


def nearest(k,base):
    _,tau,_ = box(k)
    assert k
    lam,mu = (W-HI*tau)*CH/(D*N),tau*500000/N
    def delta(n):
        den = base**n
        return margin(k,F(round(lam*den),den),F(round(mu*den),den))
    first = next(i for i in range(62) if delta(i)>0)
    full = min(j for j in range(62) if 2*base**j*d*(t0-tau)/N>2)
    return first,full,[i for i in range(first,full) if delta(i)<=0]


def table(k):
    radius,x,y = box_radius(k)
    rates = {}
    for base in (2,10):
        w = firsthit(k,base,True)
        assert w==firsthit(k,base,False)
        j = next(i for i in range(61) if 2*radius*base**i>1)
        u = nearest(k,base) if k else None
        rates[base] = dict(first=w,box=j,nearest=u)
    return dict(cap=k,rates=rates,radius=show(radius,radius,31),center=[str(x),str(y)])


def verify_floors():
    for q in range(1,18):
        for a0 in range(-22,23):
            for b in range(-20,21,2):
                n = (q+2*a0-b)%21
                assert sumfloors(n,a0,b,q)==sum((a0*j+b)//q for j in range(n))
    for k in (0,1,170,216):
        S,T = 123457,23459
        for strict in (False,True):
            for x,y,L,H in pieces(k,S,T,strict):
                def n(j):
                    a0,b0 = L[0]*j+L[1],H[0]*j+H[1]
                    return (-(-b0//1)-a0//1-1 if strict else b0//1+(-a0//1)+1)
                assert cells(x,y,L,H,strict)==sum(n(j) for j in range(x,y))


def example():
    _,tau,_ = box(1)
    lam,mu = (W-HI*tau)*CH/(D*N),tau*500000/N
    counts = []
    for n in range(44,52):
        z = 2**n
        i,j = round(lam*z),round(mu*z)
        gap = margin(1,F(i,z),F(j,z))
        assert (gap>0)==(n in (45,46,48,49,50,51))
        counts.append([n,i,j,str(gap)])
    return counts



def run():
    verify_floors()
    entries = []
    for k in (0,1,*range(167,217)):
        row = table(k)
        binary,decimal = row["rates"][2],row["rates"][10]
        assert binary["first"][0]==(22 if not k else 29 if k<180 else 30)
        assert decimal["first"][0]==(7 if not k else 9 if k<212 else 10)
        assert binary["box"]==(43 if not k else 50 if k<199 else 51)
        assert decimal["box"]==(13 if not k else 15 if k<194 else 16)
        entries.append(row)
    return dict(example=example(),rows=entries)


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
