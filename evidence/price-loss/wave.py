"""Produce numerical hints for fixed t, K. The independent certificate does not trust this fit."""
from decimal import Decimal as D,localcontext
from pathlib import Path
import json

base=Path(__file__).resolve().parent
samples=[1,2,3,4,5,6,8,10,12,16,20,24,30,40,48,60,64,72,80,96,100,120]
extra=[41,42,43,44,45,46,47,49,50]
one=D(1)
eps=D("1e-54")


def fmt(t):
    return f"{t:.54f}".rstrip("0").rstrip(".")


def fit(t):
    E=t.exp()
    v0=1/E
    p=(1-v0)/t
    a=1-t/(E-1)
    d0=p*(-a).exp()-v0
    ae=a.exp()
    m=(E-ae)/(t-a)
    q=((E-1)/t-ae)/(t-a)
    c=(ae-1)/a
    r=c/m
    s=c/q
    tau=min(one,t)
    ell=tau*(-tau).exp()
    head=d0/ell
    tail=one/2
    for _ in range(12):
        u=min(-tail.ln(),t)
        tail+=(1-(-u).exp()-tail*u-d0)/u
    assert p<tail<1 and head<p

    def gap(lo,hi):
        # Stationarity on the two branches of v*exp(L), parametrized separately.
        b=hi-lo
        assert b>0
        h=(E-1)*hi
        x=a
        for step in range(24):
            ex=x.exp()
            z=(h*(1-x)-lo*t-b*(x+ex-1))/(h+b*(1+ex))
            x+=z
            if abs(z)<eps:break
        else:raise ArithmeticError('lower contact')
        v=(lo*t+b*x)/(E-1)
        u=t
        side='l'
        if v>v0:
            v=v0
            x=(1-v+lo*v.ln())/b
            assert lo>v0
            if (lo/v-1)*(hi*(1-x)-v)<=b*(x.exp()-1):
                side='j'
            else:
                side='r'
                for step in range(32):
                    s0=lo/v-1
                    y=x.exp()
                    sigma=hi*(1-x)-v
                    d=s0*sigma-b*(y-1)
                    slope=(-lo/(v*v))*sigma-s0*(1+hi*s0/b+y)
                    delta=-d/slope
                    if v+delta>=lo:
                        delta=(lo-v)/2
                    v+=delta
                    u=-v.ln()
                    newx=(1-v-lo*u)/b
                    if abs(x-newx)<eps:
                        x=newx
                        break
                    x=newx
                else:raise ArithmeticError('upper contact')
        em=(-x).exp()
        h=v+hi*x
        assert 0<x<u and lo<h<hi, (lo,hi,x,u,v,h,side)
        left=em*(hi-h)*(u-x)/b
        right=em*(h-lo)*x/b
        return (h*em-v,-left,right,(x,v,side))

    def solve(k):
        if k==1:
            P=[D('.472')]
        else:
            P=[p-(p-head)*r**i+(tail-p)/s**(k-1-i) for i in range(k)]
        for step in range(34):
            d=ell*P[0]
            rows=[gap(i,j) for i,j in zip(P,P[1:])]
            u=min(t,-P[-1].ln())
            y=1-u*P[-1]-(-u).exp()
            if max([abs(d-y)]+[abs(v[0]-d) for v in rows])<D('1e-43'):
                break
            # Linearized equal-height equations with the first price as free variable.
            A,B=[one],[D(0)]
            for v,lft,rgt,_ in rows:
                A.append((ell-lft*A[-1])/rgt)
                B.append((d-v-lft*B[-1])/rgt)
            dx=(y-d-u*B[-1])/(ell+u*A[-1])
            moves=[i*dx+j for i,j in zip(A,B)]
            damp=one
            while True:
                zz=[i+damp*j for i,j in zip(P,moves)]
                if 0<zz[0] and zz[-1]<1 and all(i<j for i,j in zip(zz,zz[1:])):break
                damp/=2
                assert damp>D('1e-6')
            P=zz
        else:raise ArithmeticError('Newton')
        return {'K':k,'d':fmt(d),'prices':[fmt(v) for v in P],
                'contacts':[[fmt(u),fmt(v),kind] for _,_,_,(u,v,kind) in rows]}
    return {'t':fmt(t),'d0':fmt(d0),'r':fmt(r),'s':fmt(s),'entries':[solve(k) for k in sorted(samples+(extra if t>1 else []))]}


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=112
        print(json.dumps([fit(D(t)) for t in ('0.998','1.998')],indent=1))
