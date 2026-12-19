#!/usr/bin/env python3
"""Rational projection and certified near-face rounding for independent physical menus."""
from dataclasses import dataclass
from fractions import Fraction as F
from itertools import product
from math import log,log1p

@dataclass(frozen=True)
class Option:
    h: int
    c: int
    r: int
    w: tuple = ()

class Rooms:
    def __init__(self,opts,limit,base=(0,0,0)):
        self.opts=tuple(tuple(x) for x in opts)
        assert all(self.opts)
        self.B=int(limit)
        self.base=base                    # actual H_milli, C, R_milli constants
        self._min=sum(min(j.c for j in a) for a in self.opts)+base[1]
        self._oracle_calls=0
        if self._min>self.B:raise ValueError('all real words are over budget')
    def val(self,xx):
        hs,cs,rs=map(F,self.base)
        for i,x in enumerate(xx):
            for k,f in x.items():
                a=self.opts[i][k]
                hs+=f*a.h;cs+=f*a.c;rs+=f*a.r
        return hs,cs,rs
    def t(self,y):return F(y[1],self.B)+F(y[2],500000)
    def choose(self,xx):return self.val([{j:F(1)} for j in xx])

    def greedy(self,u,v,shadow=False):
        """Lexicographic max of two linear functionals of (H,T), C<=B."""
        self._oracle_calls+=1
        pris=[];entries=[];remaining=F(self.B-self.base[1])
        for i,row in enumerate(self.opts):
            byfee={}
            for j,a in enumerate(row):
                t=F(a.c,self.B)+F(a.r,500000)
                x=(u[0]*a.h+u[1]*t,v[0]*a.h+v[1]*t)
                if a.c not in byfee or x>byfee[a.c][0]:byfee[a.c]=(x,j)
            hull=[]
            def slope(x,y):
                c,z,_=x;d,w,_=y
                return ((w[0]-z[0])/(d-c),(w[1]-z[1])/(d-c))
            for c,(x,j) in sorted(byfee.items()):
                if hull and x<=hull[-1][1]:continue
                b=(c,x,j)
                while len(hull)>=2 and slope(hull[-2],hull[-1])<=slope(hull[-1],b):
                    hull.pop()
                hull.append(b)
            mn,_,j=hull[0];remaining-=mn
            pris.append({j:F(1)})
            for a,b in zip(hull,hull[1:]):entries.append((slope(a,b),i,a,b))
        entries.sort(key=lambda x:x[0],reverse=True)
        assert remaining>=0
        price=F(0)
        for p,i,a,b in entries:
            if p<=(0,0):break
            if remaining==0:
                price=max(F(0),p[0])
                break
            q=min(F(1),remaining/(b[0]-a[0]))
            remaining-=q*(b[0]-a[0])
            pris[i]={a[2]:1-q,b[2]:q} if q<1 else {b[2]:F(1)}
            if q<1:
                price=p[0]
                assert remaining==0
                break
        ans=self.val(pris)
        if shadow:
            assert price>=0 and price*(self.B-ans[1])==0
            return ans,pris,price
        return ans,pris

    def project(self):
        """Lower convex boundary of physically conditioned (H,T), rational exact."""
        edge0=self.greedy((-1,0),(0,-1))
        edge1=self.greedy((1,0),(0,-1))
        if edge0[0][0]==edge1[0][0]:return [edge0]
        stack=[(edge0,edge1)];out=[edge0]
        while stack:
            a,b=stack.pop()
            ha,hb=a[0][0],b[0][0];ta,tb=self.t(a[0]),self.t(b[0])
            slope=(tb-ta)/(hb-ha)
            u=self.greedy((slope,-1),(1,0))
            hu,tu=u[0][0],self.t(u[0])
            ds=ta+slope*(hu-ha)-tu
            assert ds>=0
            if ds:
                assert ha<hu<hb
                stack.append((u,b));stack.append((a,u))
            else:
                out.append(b)
        return out

    def exposed(self,H,nu):
        """Exact option-level loss against admissible price H>0 and nu>=0."""
        tau=F(1,self.B)+nu
        out=[]
        for row in self.opts:
            p=[F(o.h,H)-tau*o.c-F(o.r,500000) for o in row]
            m=max(p)
            out.append([m-x for x in p])
        return out

    def optimize(self):
        front=self.project()
        if front[-1][0][0]<=0:raise ValueError('no positive quality in relaxed feasible region')
        def dr(v,lam):
            return 1-v[0]*lam
        if len(front)==1:
            q=front[0][1]
        else:
            q=front[-1][1]
            for ta,tb in zip(front,front[1:]):
                a,ap=ta;b,bp=tb
                lam=(self.t(b)-self.t(a))/(b[0]-a[0])
                if dr(a,lam)<=0:
                    q=ap;break
                if dr(b,lam)<0:
                    z=(1/lam-a[0])/(b[0]-a[0])
                    q=mix(ap,bp,z);break
        y=self.val(q);h,c,r=y;assert h>0
        opt,x,nu=self.greedy((1/h,-1),(1,0),shadow=True)
        # The nonlinear common-H optimum must be optimal for its derivative LP.
        assert opt[0]/h-self.t(opt)==1-self.t(y)
        ell=self.exposed(h,nu)
        assert all(ell[i][j]==0 for i,p in enumerate(q) for j,d in p.items() if d)
        assert nu*(self.B-c)==0
        before=tuple(len(x) for x in q)
        q=compress(q,self.opts,keep_fee=bool(nu))
        yz=self.val(q)
        assert yz[0]==y[0] and yz[1]<=y[1] and self.t(yz)==self.t(y)
        if nu:assert yz==y
        y=yz
        assert sum(len(x)-1 for x in q)<=1+bool(nu)
        good=[]
        for choices in product(*(x.keys() for x in q)):
            x=self.choose(choices)
            if x[1]<=self.B:
                d=self.gap(h,nu,ell,choices,x)
                good.append((d,choices,x))
        assert good
        best=min(good)
        return dict(opt=y,ν=nu,support=q,front=[x[0] for x in front],gaps=ell,best=best,
                    feasible_rounds=len(good),prepositive=before,oracle=self._oracle_calls)

    def gap(self,H,nu,ell,choices,y=None):
        if y is None:y=self.choose(choices)
        h,c,r=y
        if c>self.B or h<=0:return float('inf')
        x=float(h/H-1)
        if x<=-1:return float('inf')
        # Below extremely small |x| the series avoids subtracting equal floats.
        rv=(x*x)*(0.5+x*(-1/3+x*(0.25-x/5))) if abs(x)<1e-6 else x-log1p(x)
        return float(sum(ell[i][j] for i,j in enumerate(choices))+nu*(self.B-c))+rv

def mix(a,b,z):
    assert 0<z<1
    return [{k:(1-z)*x.get(k,0)+z*y.get(k,0) for k in x.keys()|y.keys()}for x,y in zip(a,b)]

def compress(q,menus,*,keep_fee=True):
    q=[{j:x for j,x in p.items() if x} for p in q]
    while True:
        d=[]
        for i,u in enumerate(q):
            a,*rest=u
            o=menus[i][a]
            for j in rest:
                t=menus[i][j]
                d.append((i,a,j,t.h-o.h,t.c-o.c))
        if len(d)<=1+keep_fee:return q
        d=d[:2+keep_fee]
        _,_,_,x,y=zip(*d)
        if keep_fee:
            k=[x[1]*y[2]-x[2]*y[1],x[2]*y[0]-x[0]*y[2],x[0]*y[1]-x[1]*y[0]]
        else:
            k=[-x[1],x[0]] if any(x) else [1,0]
            if sum(a*b for a,b in zip(k,y))>0:k=[-j for j in k]
        if not any(k):
            z=x if any(x) else y
            if any(z):
                a=next(s for s in range(3)if z[s])
                b=(a+1)%3
                k[a]=-z[b];k[b]=z[a]
            else:k[0]=1
        assert any(k) and sum(a*b for a,b in zip(k,x))==0
        assert (sum(a*b for a,b in zip(k,y))==0 if keep_fee else sum(a*b for a,b in zip(k,y))<=0)
        amt=[{} for i in q]
        for z,(i,a,j,_,_) in zip(k,d):
            e=amt[i]
            e[j]=e.get(j,0)+z;e[a]=e.get(a,0)-z
        f=min(-v/amt[i][j] for i,u in enumerate(q)for j,v in u.items()if amt[i].get(j,0)<0)
        for i,u in enumerate(q):
            q[i]={j:x+f*amt[i].get(j,0) for j,x in u.items() if x+f*amt[i].get(j,0)}
        assert all(sum(x.values())==1 and min(x.values())>0 for x in q)

def direct(y,B):
    h,c,r=y
    if h<=0:return float('-inf')
    return log(float(h))-float(F(c,B)+F(r,500000))
