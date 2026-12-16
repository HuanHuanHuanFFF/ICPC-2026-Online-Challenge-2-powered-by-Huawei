"""Synthetic laminar windows with a known optimum cost. No use of hidden cases."""
import argparse, json, hashlib, time
from pathlib import Path
import nestbench as b, numpy as np
def make(K,m,seed,extra,ways):
    n=K*m; assert 1<=n<=500
    z=b.make('loose',seed,n)
    rng=np.random.default_rng(1111+n+seed);ri=rng.integers
    z['quality']=ri(0,100001,n)
    order=rng.permutation(n).tolist()
    windows=[None]*n; edges=set()
    p=[int(x) for x in z['p']];o=[int(x)for x in z['o']]
    L=0;R=n; groups=[];vis=0;layers=[]
    for j in range(m):
        t=int(ri(max(1,K//3),K-K//3+1))
        slots=list(range(L,L+t))+list(range(R-K+t,R))
        ids=[order[h]for h in slots]
        pred=[0]*K
        for x in ids:windows[x]=(L+1,R)
        d=K//2
        assert K==d*2 and 1<=ways<=d-1
        for i in range(d):
            for j in range(d):
                if (j-i)%d>=ways:
                    edges.add((ids[i],ids[d+j]))
                    pred[d+j]|=1<<i
        groups.append([slots,ids,pred])
        L+=t;R-=K-t
    # Verify the projected optimum via a separate suffix recursion in Python.
    # Each node's positions consist of two shores around a fixed interior.
    # For the next job x, add O[x] * all remaining P, not prefix O * P[x].
    from functools import lru_cache
    for slots,ids,pred in groups:
        ctx=set(slots)
        nextP=[sum(p[order[k]]for k in range(i+1,n)if k not in ctx) for i in slots]
        prevO=[sum(o[order[k]]for k in range(i)if k not in ctx) for i in slots]
        masks=(1<<K)-1
        hist=[0]*(K+1);layers.append(hist)
        @lru_cache(None)
        def best(left,weight):
            nonlocal vis
            vis+=1
            hist[left.bit_count()]+=1
            if not left:return 0,-1
            k=K-left.bit_count()
            opt=(10**40,-1);r=left
            while r:
                j=(r&-r).bit_length()-1;r&=r-1
                if pred[j]&left:continue
                x=ids[j]
                cost=o[x]*(weight-p[x]+nextP[k])+p[x]*prevO[k]
                q=(cost+best(left^(1<<j),weight-p[x])[0],j)
                opt=min(opt,q)
            return opt
        t=sum(p[x]for x in ids);left=masks
        for i in slots:
            v,k=best(left,t);assert k>=0
            x=ids[k];order[i]=x;t-=p[x];left^=1<<k
        best.cache_clear()
    if extra:
        for j in range(n):
            if not j:continue
            if rng.random()<.22:edges.add((order[int(ri(j))],order[j]))
    z.update(low=np.array([a for a,c in windows]),high=np.array([c for a,c in windows]),edges=sorted(edges))
    cost=sum(int(z['shift'])*p[x]+int(z['q'][x])*o[x]for x in order);u=0
    for x in order:cost+=u*p[x];u+=o[x]
    z['B']=cost
    return z,order,(vis,max(map(max,layers)))

