"""Independently certify the constructed n=20 full-domain witness."""
import itertools
import sys
from decimal import Decimal
from fractions import Fraction as F

def log_bounds(a,b):
    if a==b: return F(0),F(0)
    if a<b:
        l,u=log_bounds(b,a)
        return -u,-l
    t=F(a-b,a+b); w=t*t
    lower=2*sum(t*w**i/F(2*i+1) for i in range(40))
    return lower, lower+2*t*w**40/(81*(1-w))

def check(path):
    t=iter(open(path).read().split()); get=lambda:int(next(t)); ms=lambda:int(Decimal(next(t))*1000)
    n,L0,B=get(),get(),get()
    data=[(ms(),get(),get(),get()) for _ in range(n)]
    S=[[ms() for _ in range(n)] for _ in range(n)]
    R=[[ms() for _ in range(n)] for _ in range(n)]
    D=[(get()-1,get()-1) for _ in range(get())]
    W=[(get()-1,get()-1) for _ in range(n)]
    assert next(t,None) is None and n==20
    loose=[i for i,(lo,hi) in enumerate(W) if lo!=hi]
    s=dict(D); incoming={y for x,y in D}; chain=[]
    for r in (x for x in loose if x not in incoming):
        a=[]
        while r is not None:
            a.append(r); r=s.get(r)
        chain.append(a)
    assert len(chain)==5 and all(len(a)==2 for a in chain)
    for r in range(1,n,2):
        assert W[r]==(r,r)
    Q=sum(row[0] for row in data)
    vs=set()
    for choice in itertools.permutations(chain):
        arr=list(range(n))
        arr[::2]=list(itertools.chain.from_iterable(choice))
        ix={x:i for i,x in enumerate(arr)}
        L,C=L0,0
        for j,x in enumerate(arr):
            _,o,p,q=data[x]
            assert W[x][0]<=j<=W[x][1]
            C+=L*p+o*q; L+=o
        assert all(ix[x]<ix[y] for x,y in D) and C==B
        G=sum(S[x][y] for x,y in zip(arr,arr[1:]))
        risk=sum(R[x][y] for x,y in zip(arr,arr[1:]))
        vs.add((G,risk))
    target=(203000,4952)
    assert target in vs
    worst=None
    for G,risk in vs-{target}:
        delta=log_bounds(Q+target[0],Q+G)[0]-F(target[1]-risk,500000)
        assert delta>0,(G,risk,delta)
        worst=delta if worst is None else min(worst,delta)
    a,b=(200000,0),(206000,9901)
    assert a in vs and b in vs and 2*target[0]==a[0]+b[0] and 2*target[1]>a[1]+b[1]
    print(f"certified all 120 original legal arrangements using the independently stated chain theorem; {len(vs)} distinct (G,R) pairs; minimum strict log gap > {float(worst):.12g}; no linear support on the low-R hull")
if __name__=='__main__':check(sys.argv[1])
