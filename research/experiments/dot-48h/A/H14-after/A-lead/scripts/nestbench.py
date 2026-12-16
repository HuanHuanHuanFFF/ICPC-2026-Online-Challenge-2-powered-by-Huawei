#!/usr/bin/env python3
"""Stand-alone synthetic regression generation, replay, and scoring. No network."""
import os,sys,json,time,subprocess,math,resource,itertools,hashlib
from pathlib import Path
for var in ('OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS'):
    os.environ[var]='1'
import numpy as np

families='loose chain dense narrow fixed mixed local sparse structured rnd'.split()
def make(kind,seed,n):
    rng=np.random.default_rng(seed)
    ri=rng.integers
    n=int(n)
    x=np.arange(n); shift=ri(1,200001)
    p=ri(1,10001,n);o=ri(0,50001,n);q=ri(1,10001,n); quality=ri(0,100001,n)
    if kind=='loose': quality[:]=0
    s=ri(0,100001,(n,n));r=ri(0,1001,(n,n))
    if kind in ('structured','local'):
        group=max(4,n//30)
        topic=ri(0,group,n) if kind=='structured' else (x//group)
        align=(topic[:,None]==topic[None,:])
        s=(s*(2+2*align)+600000*align)//10
        r=(r*(6-3*align)+4000*(~align))//10
    if kind=='sparse':
        s[rng.random((n,n))>.08]=0
        r=r//4
    if kind=='mixed':
        reps=ri(0,8,n)
        s=(s*6+400000*(reps[:,None]==reps[None,:]))//10
        r=r//2
    if kind=='rnd':
        s=(ri(0,101,(n,n))*1000)
        o=(o+65000)//3
        p=(p+13000)//3
        q=ri(1,1001,n); r[:]=0
    np.fill_diagonal(s,0);np.fill_diagonal(r,0)
    edges=set()
    if kind in ('chain','local','fixed','mixed'):
        pred={}
        for i,c in enumerate(ri(0,9 if kind=='chain' else 18,n)):
            if c in pred: edges.add((pred[c],i))
            pred[c]=i
    m={'dense':5*n,'narrow':2*n,'structured':n//2,'sparse':n//6,'mixed':n,'rnd':n*2}.get(kind,0)
    m=min(n*(n-1)//2,5000,m)
    while len(edges)<m:
        for a,b in ri(0,n,(m-len(edges),2)):
            if a!=b: edges.add((min(a,b),max(a,b)))
    low,high=np.ones(n,dtype=int),np.full(n,n)
    w={'narrow':18,'mixed':150,'local':65,'fixed':90,'sparse':70}.get(kind,0)
    if w:
        low=np.maximum(low,x+1-ri(0,w,n));high=np.minimum(high,x+1+ri(0,w,n))
    if kind=='fixed':
        flag=rng.random(n)<.12
        low[flag]=x[flag]+1;high[flag]=x[flag]+1
    cost=(shift*p+q*o+(o.cumsum()-o)*p).sum()
    B=int(cost*(1.45 if kind=='rnd' else 1.00 if seed%4!=1 else 1.05))
    ids=rng.permutation(n);iv=ids.argsort()
    edges=[(int(ids[i]),int(ids[j])) for i,j in sorted(edges)]
    return dict(n=n,shift=int(shift),B=B,quality=quality[iv],o=o[iv],p=p[iv],q=q[iv],s=s[np.ix_(iv,iv)],r=r[np.ix_(iv,iv)],low=low[iv],high=high[iv],edges=edges)
def dump(z,path):
    n=z['n']
    with open(path,'w') as f:
        print(n,z['shift'],z['B'],file=f)
        for i in range(n):
            print(f"{z['quality'][i]/1000:.3f}",z['o'][i],z['p'][i],z['q'][i],file=f)
        for key in ('s','r'):
            np.savetxt(f,z[key]/1000,fmt='%.3f')
        print(len(z['edges']),file=f)
        for i,j in z['edges']:print(i+1,j+1,file=f)
        np.savetxt(f,np.stack([z['low'],z['high']],axis=1),fmt='%d')
