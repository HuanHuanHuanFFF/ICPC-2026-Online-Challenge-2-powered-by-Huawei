"""Third occupied position law, exact sign variations and retention-rate peaks."""

from collections import defaultdict
from fractions import Fraction as F
from math import comb,factorial
from json import dumps,loads

from menu import menus,HERE,K,UNIT
from basis import choose,curve


def pascal(c):
    y=list(c)
    for lower in range(len(y)-1):
        for i in range(len(y)-2,lower-1,-1):
            y[i]+=y[i+1]
    return y


def variation(seq):
    signs=[int(x>0) for x in seq if x]
    return sum(a!=b for a,b in zip(signs,signs[1:]))


def delta(c):
    n=len(c)-1
    return [(k+1)*c[k+1]-(n-k)*c[k] for k in range(n)]


def stage_profile(n,series,h):
    C=[]
    running=0
    for r in range(n-2):
        running+=series.get((2,n-2-r),(0,0))[0]
        C.append(running+series.get((3,n-3-r),(0,0))[0])
        assert 0<=C[-1]<=comb(r+2,2)
    if h is not None and h<=n-3:
        assert C[h]==1 and not any(C[:h])
    return C


def extrema(seq):
    peaks,valleys=[],[]
    last=0
    for k,v in enumerate(seq):
        if not v:
            continue
        if last>0 and v<0:
            peaks.append(k)
        if last<0 and v>0:
            valleys.append(k)
        last=v
    return peaks,valleys


def stage_check(n,series,h):
    C=stage_profile(n,series,h)
    counts,values=curve(n,series)
    assert pascal(reversed(C))==counts[3:]
    A=[F(x,comb(r+2,2)) for r,x in enumerate(C)]
    steps=[b-a for a,b in zip(A,A[1:])]
    coeff=[0]*(n-2)
    for r,d in enumerate(steps):
        v=-3*comb(r+3,3)*d
        assert v.denominator==1
        coeff[n-r-3]=int(v)
    slopes=delta(counts)
    assert pascal(coeff)[1:]==slopes[3:]
    assert variation(slopes[3:])<=variation(steps)
    mean=pascal(reversed([r*x for r,x in enumerate(C)]))
    square=pascal(reversed([r*r*x for r,x in enumerate(C)]))
    peaks,valleys=extrema(slopes)
    highlights={}
    for k in range(3,n):
        f=counts[k]
        if not f:
            continue
        mu=F(mean[k-3],f)
        var=F(square[k-3],f)-mu*mu
        threshold=F(3*(n-k),k+1)
        assert (k-2)*counts[k+1]==(n-k-mu)*f
        assert (slopes[k]>0)==(mu<threshold)
        if counts[k+1]:
            assert F(mean[k-2],counts[k+1])==mu-var/(n-k-mu)
        if k in set(peaks+valleys+[x-1 for x in valleys]):
            grouped=sorted(((c*choose(w,k-q),q,n-q-w,c) for (q,w),(c,y) in series.items()),reverse=True)
            highlights[k]=dict(p=float(F(f,comb(n,k))),loss=float(F(values[k],comb(n,k)*UNIT)),
                               mean_veto=float(mu),variance=float(var),threshold=float(threshold),
                               largest=[dict(q=q,r=r,buckets=c,share=float(F(x,f)))
                                        for x,q,r,c in grouped[:4] if x])
    return dict(stage=C,variations=variation(steps),peaks=peaks,valleys=valleys,detail=highlights)


def anchor(g,h):
    if h is None:
        return None
    n=g.n
    neighbors=range(h+1,n)
    x,t=g.h,g.d
    low=[j for j in neighbors if t[j]<t[h]]
    boundary={j:(x[h]-x[j])*g.b//(t[h]-t[j]) for j in low}
    alone=[j for j,v in boundary.items() if v<x[h]]
    edges=[(i,j) for j,v in boundary.items() if v>=x[h] for i in neighbors if x[i]>v]
    donors={i for i,j in edges}
    cheap={j for i,j in edges}
    star=not alone and (len(cheap)==1 or len(donors)==1)
    mode='binary-star' if star else 'unary-only' if not edges else 'other'
    series=defaultdict(lambda:[0,0])
    top=[]
    for a,i,j,w in g.buckets():
        if a==h:
            q=2+(a!=i)
            u=w.bit_count()
            series[q,u][0]+=1
            if n-u-q==h:
                top.append((a+1,i+1,j+1))
    assert len(top)==1
    counts,_=curve(n,series)
    if star or not edges:
        q=2 if star else 1
        z=len(edges) if star else len(alone)
        for k in range(1,n+1):
            assert counts[k]==choose(n-h-q,k-q)-choose(n-h-q-z,k-q)
        assert len(extrema(delta(counts))[0])==1
        for k in range(2,n):
            assert counts[k]**2*comb(n,k-1)*comb(n,k+1)>=counts[k-1]*counts[k+1]*comb(n,k)**2
    return dict(h=h,kind=mode,one=len(alone),edges=len(edges),donors=len(donors),cheap=len(cheap),
                longest_roles=top[0],counts={k:counts[k] for k in K if k<=n})


def homogeneous(c,x):
    # Sum c[i] x^i (1-x)^(n-i) using integers.
    d=x.denominator
    a,b=x.numerator,d-x.numerator
    y=0
    power=1
    for coef in reversed(c):
        y=a*y+power*coef
        power*=b
    return y


def isolate(counts,scale=1,loss_error=None):
    slopes=delta(counts)
    deg=len(slopes)-1
    if loss_error is not None:
        bound=[(i+1)*loss_error[i+1]+(deg+1-i)*loss_error[i] for i in range(deg+1)]
        assert all(abs(x)>v or x==v==0 for x,v in zip(slopes,bound,strict=True))
    coeff=[x*factorial(i)*factorial(deg-i) for i,x in enumerate(slopes)]
    roots=[]
    def segment(coef,lo,hi):
        turns=variation(coef)
        if not turns:
            return
        pos=next(x>0 for x in coef if x)
        if turns==1:
            for _ in range(37):
                mid=(lo+hi)/2
                v=homogeneous(slopes,mid)
                if not v:
                    lo=hi=mid
                    break
                if (v>0)==pos:
                    lo=mid
                else:
                    hi=mid
            x=(lo+hi)/2
            if loss_error is not None:
                assert homogeneous(slopes,lo)>homogeneous(bound,lo)
                assert homogeneous(slopes,hi)<-homogeneous(bound,hi)
            roots.append(dict(type='max' if pos else 'min',left=str(lo),right=str(hi),
                         x=float(x),p=float(F(homogeneous(counts,x),x.denominator**(deg+1)*scale))))
            return
        assert hi-lo>F(1,10**6)
        left,right=[],[]
        v=coef
        for j in range(deg+1):
            left.append(v[0]<<(deg-j))
            right.append(v[-1]<<(deg-j))
            v=[a+b for a,b in zip(v,v[1:])]
        mid=(lo+hi)/2
        assert left[-1]==right[-1] and left[-1]!=0
        segment(left,lo,mid)
        segment(right[::-1],mid,hi)
    segment(coeff,F(0),F(1))
    return dict(derivative_variations=variation(slopes),roots=roots)


def run():
    basis=loads((HERE/'basis.json').read_bytes())
    per_table={}
    panel=defaultdict(lambda:[0,0])
    width=max(v['n'] for v in basis.values())
    focus=0
    for g in menus():
        r=basis[g.name]
        series={(q,w):(x,y) for q,w,x,y in r['series']}
        check=stage_check(g.n,series,r['safe'])
        assert check['peaks']==r['peaks']
        check['anchor']=anchor(g,r['safe'])
        if len(r['peaks'])>=2:
            check['bernoulli']=isolate(curve(g.n,series)[0])
        per_table[g.name]=check
        if g.n>=50:
            focus+=1
            for (q,w),(x,y) in series.items():
                panel[q,w+width-g.n][0]+=x
                panel[q,w+width-g.n][1]+=y
    prob,points=curve(width,panel)
    return dict(tables=per_table,bernoulli=dict(count=focus,degree=width,error=isolate(prob,focus),
                                               loss=isolate(points,focus*UNIT,prob)))


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
