#!/usr/bin/env python3
# Reproduce the original-input NeedleClock panels. No known answer enters files.
import sys, math

def fixture(mode, seed):
    n,k=(20,2) if mode=="counter" else (500,5)
    m=n//(2*k); o=[0]*n; p=[1]*n; q=[1]*n
    lo=[0]*n; hi=[n-1]*n; D=[]; Q=[40000]*n
    z=seed&0xffffffff
    def rng(n):
        nonlocal z
        z=(1664525*z+1013904223)&0xffffffff
        return (z>>7)%n
    for j in range(1,n,2):
        p[j]=30 if mode=="varied" else 10
        lo[j]=hi[j]=j
    for id in range(m):
        if mode=="varied":
            a=max(0,id-4-rng(18)); b=min(m-1,id+4+rng(18))
        for j in range(k):
            x=2*(id*k+j)
            if j:D.append((x-2,x))
            if mode=="varied":
                p[x]=2+2*rng(6) if j else 100+2*rng(50)
                o[x]=(p[x]+30)//2+(-1 if j else k-1)
                lo[x]=2*(a*k+j); hi[x]=2*(b*k+j)
            else:
                p[x],o[x]=(1,1) if j else (10,9)
    if mode=="counter":
        Q=[100000]+[0]*(n-1); S=[0]*(n*n); R=S[:]
        W={}
        for a in ([0,1,2,3,4],[2,0,1,3,4],[4,1,2,0,3]):
            for j,x in enumerate(a):W[x,j]=(40000,0)
        W[0,0]=(43000,2500); W[1,1]=(40000,2452)
        W[4,0]=(46000,2500); W[0,3]=(40000,2500); W[3,4]=(40000,2449)
        for (i,j),(g,r) in W.items():
            edges=[]
            for t in range(2):
                x=4*i+2*t; y=4*j+2*t
                if y:edges.append((y-1)*n+x)
                if y+1<n:edges.append(x*n+y+1)
            for e in edges:
                S[e]=min(100000,g);g-=S[e];R[e]=min(1000,r);r-=R[e]
            assert not g and not r
    else:
        S=[];R=[]
        for _ in range(n*n):
            S.append(1000*rng(101));R.append(0 if mode=="zero" else rng(1001))
    B=0; t=1
    for x in range(n):B+=p[x]*t+o[x]*q[x];t+=o[x]
    print(n,1,B)
    for x in range(n):print(f"{Q[x]/1000:.3f}",o[x],p[x],q[x])
    for W in (S,R):
        for i in range(n):print(" ".join(f"{v/1000:.3f}" for v in W[i*n:(i+1)*n]))
    print(len(D))
    for a,b in D:print(a+1,b+1)
    for a,b in zip(lo,hi):print(a+1,b+1)

def score(infile,outfile):
    q=iter(open(infile).read().split()); it=lambda:int(next(q))
    milli=lambda:round(float(next(q))*1000)
    n,L,B=it(),it(),it(); p=[];o=[];c=[];Q=0
    for _ in range(n):
        Q+=milli();o.append(it());p.append(it());c.append(it())
    S=[milli() for _ in range(n*n)];R=[milli() for _ in range(n*n)]
    D=[(it()-1,it()-1) for _ in range(it())];W=[(it()-1,it()-1) for _ in range(n)]
    a=[int(x)-1 for x in open(outfile).read().split()]
    assert sorted(a)==list(range(n));pos=[0]*n; C=G=r=0
    for i,x in enumerate(a):
        pos[x]=i;assert W[x][0]<=i<=W[x][1]
        C+=p[x]*L+o[x]*c[x];L+=o[x]
        if i:
            e=a[i-1]*n+x;G+=S[e];r+=R[e]
    assert C<=B and all(pos[x]<pos[y] for x,y in D)
    v=100*(Q+G)/(Q+100000*(n-1))*math.exp(-C/B-.000002*r)
    print(f"n={n} C={C} B={B} G_milli={G} R_milli={r} score={v:.12f}")

if __name__=="__main__":
    mode=(sys.argv[1:]+["varied"])[0]
    if mode=="score":score(*sys.argv[2:4])
    else:
        assert mode in ("varied","risk","zero","counter")
        fixture(mode,int(sys.argv[2]) if len(sys.argv)>2 else 158160465)
