"""Tiny-instance verification with exact fractions. No float thresholds."""
from fractions import Fraction as Q
from itertools import permutations
import random
def check(p,o,edges,flow,alpha):
    n=len(p)
    w=[x+alpha*y for x,y in zip(p,o)]
    q=list(o)
    for i,j in edges:
        q[i]-=flow[i,j];q[j]+=flow[i,j]
    s=sorted(range(n),key=lambda i:q[i]/w[i])
    start=[0]*n;v=0;t=0
    grid=[]
    for i in s:
        start[i]=t
        grid.append((t,t+w[i],v,q[i]/w[i]))
        v+=q[i];t+=w[i]
    def loss(i,x):
        a=start[i];ri=q[i]/w[i];v0=next(f for j1,j2,f,r in grid if j1==a)
        # Direct integration of F(t)-[F(a)+r_i(t-a)] on every overlap.
        ans=0
        for l,h,f,r in grid:
            lo=max(l,x);hi=min(h,x+w[i])
            if lo>=hi:continue
            m=(lo+hi)/2
            d=f+(m-l)*r-v0-(m-a)*ri
            assert d>=0
            ans+=d*(hi-lo)
        return ans
    base=sum(o[i]*(t-w[i]/2)-q[i]*(start[i]+w[i]/2) for i in range(n))
    base-=alpha*sum(o[i]*o[j] for i in range(n) for j in range(i))
    base+=sum(flow[i,j]*(w[i]+w[j])/2 for i,j in edges)
    minimum=None;count=0
    cache={}
    for a in permutations(range(n)):
        if not all(a.index(i)<a.index(j) for i,j in edges):continue
        c=sum(o[i]*p[j] for h,i in enumerate(a) for j in a[h+1:])
        x=0;z=[0]*n;val=base
        for i in a:
            if (i,x) not in cache:cache[i,x]=loss(i,x)
            val+=cache[i,x];z[i]=x+w[i]/2;x+=w[i]
        for i,j in edges:
            add=flow[i,j]*(z[j]-z[i]-(w[i]+w[j])/2)
            assert add>=0;val+=add
        assert val==c and val>=base
        if minimum is None or c<minimum:minimum=c
        count+=1
    return count,minimum==base
if __name__=='__main__':
    rand=random.Random(231708)
    cases=valid=hits=0
    for k in range(60):
        n=3+k%5
        p=[rand.randint(1,7) for _ in range(n)];o=[rand.randint(0,30) for _ in range(n)]
        if k%11==0:o=[0]*n
        edges=[(i,j) for i in range(n) for j in range(i+1,n) if rand.random()<.22]
        for a in (Q(0),Q(1,5),Q(2,3)):
            for flow in [{e:Q() for e in edges},{e:Q(rand.randrange(60),1+rand.randrange(9)) for e in edges}]:
                num,h=check(p,o,edges,flow,a)
                cases+=1;valid+=num;hits+=h
    print('axes',cases,'valid',valid,'equal',hits)
