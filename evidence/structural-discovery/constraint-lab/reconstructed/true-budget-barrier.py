#!/usr/bin/env python3
# CF2291A original full-domain barrier; all coordinates zero based internally.
import math, sys

def instance(k):
    n=4*k
    p=[1]*n; o=[125]*n; lo=list(range(n)); hi=lo[:]
    a=list(range(n)); b=a[:]; L=[]; R=[]
    for i in range(k):
        x,y=2*i+1,2*k+2*i; L.append(x); R.append(y)
        lo[x]=lo[y]=x; hi[x]=hi[y]=y
        p[y]=3; o[x]-=(i==k-1); o[y]=375+(i==k-1)
        b[x],b[y]=y,x
    o[n-3]+=3*k-1
    dag=list(zip(R,R[1:]))
    # Derive second physical skeleton from raw dates+chain, not target.
    dock=max(hi[x] for x in a if lo[x]<hi[x])
    x=next(v for v in a if lo[v]<=dock<=hi[v] and v!=a[dock])
    s=dict(dag); head=next(v for v in s if v not in s.values())
    chain=[head]
    while chain[-1] in s: chain.append(s[chain[-1]])
    assert a[dock]==chain[-1]
    c=a[:]
    for t,v in zip(sorted((set(chain)|{x})-{dock}),chain): c[t]=v
    c[dock]=x
    return p,o,lo,hi,dag,a,b,c

def cost(p,o,lo,hi,dag,w):
    n=len(p); assert sorted(w)==list(range(n))
    t=[0]*n; z=0; length=1
    for i,x in enumerate(w):
        assert lo[x]<=i<=hi[x]; t[x]=i
        z+=length*p[x]+o[x]; length+=o[x]
    assert all(t[x]<t[y] for x,y in dag)
    return z

def enumerate_small(k):
    p,o,l,h,d,a,b,c=instance(k); n=len(p)
    B=cost(p,o,l,h,d,a); prev=dict((y,x) for x,y in d)
    allword=paid=oldend=0; nearest=n+1
    def go(w,remaining,C,t):
        nonlocal allword,paid,oldend,nearest
        i=len(w)
        if not remaining:
            allword+=1
            if C<=B:
                paid+=1
                if w[-2]==n-2: oldend+=1
                else: nearest=min(nearest,sum(x!=y for x,y in zip(w,a)))
            return
        if any(h[x]<i for x in remaining): return
        for x in sorted(remaining):
            if l[x]<=i<=h[x] and prev.get(x) not in remaining:
                go(w+[x],remaining-{x},C+t*p[x]+o[x],t+o[x])
    go([],set(a),0,1)
    assert oldend==1 and nearest==k+1
    return k,B,allword,paid,oldend,nearest

def main():
    k=125; p,o,l,h,d,a,b,c=instance(k); n=len(p)
    fees=[cost(p,o,l,h,d,w) for w in (a,b,c)]
    assert fees[0]==fees[1] and fees[2]==fees[0]+3-2*k
    old=set(zip(a,a[1:]))
    print('costs',fees,'novel',[len(set(zip(w,w[1:]))-old) for w in (b,c)])
    for k in range(2,7): print(enumerate_small(k))
    for i in range(21,33):
        x=i
        def rng(v):
            nonlocal x
            x=(1664525*x+1013904223)&0xffffffff
            return (x>>6)%v
        edges=set().union(*(set(zip(w,w[1:])) for w in (a,b,c)))
        tab={}
        for j in range(n*n):
            S,R=rng(101),rng(1001)
            e=divmod(j,n)
            if e in edges: tab[e]=(S,R)
        scores=[]
        for w,C in zip((a,b,c),fees):
            x0=list(map(tab.__getitem__,zip(w,w[1:])))
            G=sum(s for s,r in x0); R=sum(r for s,r in x0)
            scores.append(100*(40*n+G)/(40*n+100*(n-1))*math.exp(-C/fees[0]-.000002*R))
        print(i,*scores)

if __name__=='__main__': main()
