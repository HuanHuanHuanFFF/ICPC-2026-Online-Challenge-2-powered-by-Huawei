"""Exact arithmetic check of the prefix geometry with arbitrary nonnegative DAG prices."""
from fractions import Fraction as F
from random import Random
rng=Random(487)
def check(n):
    order=list(range(n));rng.shuffle(order)
    tau=rng.randrange(1,17)
    O=[rng.randrange(0,50001) for i in order]
    P=[rng.randrange(1,10001) for i in order]
    w=[o+tau*p for o,p in zip(O,P)]
    total=sum(w)
    a=O[:]
    edge=[]
    for j,y in enumerate(order):
        for x in order[:j]:
            if rng.randrange(8)==0:
                z=rng.randrange(1,30000);edge.append((x,y,z));a[x]-=z;a[y]+=z
    alpha=[F(c,t) for c,t in zip(a,w)]
    ideal=sorted(order,key=alpha.__getitem__)
    def prefix(s):
        v=[0]*n;t=0
        for i in s:v[i]=t;t+=w[i]
        return v
    x=prefix(order);ref=prefix(ideal)
    b=[0]*n;t=0
    for i in ideal:b[i]=t-alpha[i]*ref[i];t+=a[i]
    K=sum(O[i]*(total-w[i]) for i in order)-sum(O[i]*O[j] for i in order for j in order if i<j)
    constant=K-sum(a[i]*ref[i] for i in order)+sum(z*w[i] for i,j,z in edge)
    slack=sum(z*(x[j]-x[i]-w[i]) for i,j,z in edge)
    regret=F(0)
    for i in order:
        q=F(0)
        for j in ideal:
            lo=max(x[i],ref[j]);hi=min(x[i]+w[i],ref[j]+w[j])
            if lo<hi:q+=(b[j]-b[i])*(hi-lo)+(alpha[j]-alpha[i])*F(hi*hi-lo*lo,2)
        assert q>=0;regret+=q
    assert regret==sum(a[i]*(ref[i]-x[i]) for i in order)
    bill=sum(O[i]*P[k] for j,k in enumerate(order) for i in order[:j])
    assert tau*bill==constant+regret+slack
for _ in range(250):check(rng.randrange(1,24))
print('verified exact prefix geometry in 250 deterministic random instances')
