"""Ordinary-polynomial check in y=x/(1-x), directly from the (q,r) counts."""

from collections import Counter
from hashlib import sha256
from fractions import Fraction as F
from itertools import combinations
from json import loads,dumps
from math import lcm

from menu import HERE


def polynomials(rows):
    width=max(t['n'] for t in rows.values())
    blocks=[Counter() for _ in range(4)]
    for t in rows.values():
        n,h=t['n'],t['safe']
        if n<50 or h is None:
            continue
        no=sum(h<=limit for limit in (10,5,1))
        for q,w,c,_ in t['series']:
            blocks[no][q,n-q-w]+=c
    for group in blocks:
        result=[0]*width
        for (q,r),c in group.items():
            # q*y^(q-1) - r*y^q, times (1+y)^(width-q-r).
            b=c
            for j in range(width-q-r+1):
                result[q-1+j]+=q*b
                result[q+j]-=r*b
                b=b*(width-q-r-j)//(j+1)
        yield result


def product(u,v):
    c=[0]*(len(u)+len(v)-3)
    for i in range(len(u)):
        for j in range(i+1,len(v)):
            c[i+j-1]+=(j-i)*(u[i]*v[j]-u[j]*v[i])
    return [a+b for a,b in zip(c+[0],[0]+c)]


def value(c,x):
    y=x/(1-x)
    a,b=y.numerator,y.denominator
    z=0
    power=1
    for v in reversed(c):
        z=a*z+power*v
        power*=b
    return z


def enclose(c,lo,hi):
    x,y=lo/(1-lo),hi/(1-hi)
    b=lcm(x.denominator,y.denominator)
    a,d=int(x*b),int(y*b)
    z=Z=0
    m=M=1
    for t in c:
        if t>=0:
            z=z*b+t*m
            Z=Z*b+t*M
        else:
            z=z*b+t*M
            Z=Z*b+t*m
        m*=a
        M*=d
    return z,Z


def run():
    rows=loads((HERE/'basis.json').read_bytes())
    target=loads((HERE/'mixture.json').read_bytes())
    pol=list(polynomials(rows))
    size=target['size']
    ws=[]
    steps=Counter()
    for i,j in combinations(range(4),2):
        guard=target['pairs'][f'{i}-{j}']
        W=product(pol[i],pol[j])
        assert sha256((' '.join(map(str,W))+'\n').encode()).hexdigest()==guard['coefficient_sha']
        old=0
        changes=[]
        for k,w in enumerate(W):
            if w and old*w<=0:
                changes.append([k,'+' if w>0 else '-'])
                old=w
        assert changes==guard['changes']
        steps.update(pairs=1,coefficients=len(W))
        for t,direction in guard['marks']:
            assert value(W,F(t,100))*(1 if direction=='+' else -1)>0
        for root in guard.get('weight_limits',[]):
            x,y=map(F,root['x_interval'])
            assert value(W,x)*value(W,y)<0
            low,high=enclose(pol[i],x,y)
            u,v=enclose(pol[j],x,y)
            assert low<=high<0<u<=v
            z=target['weight_scale']
            assert root['prob_floor']*(v*size[i]-high*size[j])<=-high*size[j]*z
            assert root['prob_ceil']*(u*size[i]-low*size[j])>=-low*size[j]*z
            steps['critical_intervals']+=1
        if j==3:
            ws.append(W)
    a,b,d=ws
    ratios=[]
    for k in range(183,838):
        dx=a[k]*d[k+1]-a[k+1]*d[k]
        dy=b[k]*d[k+1]-b[k+1]*d[k]
        assert dx*(1 if k<294 else -1)>0
        assert dy*(1 if k<571 else -1)>0
        if dx*dy<0:
            if ratios:
                y,x=ratios[-1]
                assert dy*x<y*(-dx)
            ratios.append((dy,-dx))
        steps['ratio_differences']+=1
    for case in target['examples']:
        normal=lcm(*size)
        derivative=[sum(c*w*(normal//n) for c,w,n in zip(v,case['masses'],size)) for v in zip(*pol)]
        for j,item in enumerate(case['roots']):
            x,y=F(item['left']),F(item['right'])
            assert (-1)**j*value(derivative,x)>0>(-1)**j*value(derivative,y)
            steps['example_intervals']+=1
    return steps


if __name__=='__main__':
    print(dumps(run(),indent=2))
