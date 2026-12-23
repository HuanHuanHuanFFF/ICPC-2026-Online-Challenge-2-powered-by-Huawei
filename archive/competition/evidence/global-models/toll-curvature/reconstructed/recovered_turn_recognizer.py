#!/usr/bin/env python3
"""Recover exact O(mz) raw test for a two-open-queue turn law; original solver integration not restored."""
from recovered_invoice import Case
from recover_turn_count import generate
from pathlib import Path
from itertools import combinations
import argparse,json,random

def recognize(Y,Z,w,end):
    m,z=len(Y),len(Z)
    assert m>=2 and z>=2
    a=[0]+[w(Y[i-1],Y[i])for i in range(1,m)]
    b=[0]+[w(Z[j-1],Z[j])for j in range(1,z)]
    U=[[w(x,y)-b[j]for j,y in enumerate(Z)]for x in Y]
    V=[[w(y,x)-a[i]for i,x in enumerate(Y)]for y in Z]
    G=U[-1][0]+end(Z[-1])
    if G!=V[-1][0]+end(Y[-1]):return None
    X=[];T=[]
    for i in range(m):
        L=X if i<m-1 else T
        for j in range(1,z):L.append(U[i][j]-U[i][0]+V[j-1][0])
    for j in range(z):
        L=X if j<z-1 else T
        for i in range(1,m):L.append(V[j][i]-V[j][0]+U[i-1][0])
    if len(set(X))!=1 or len(set(T))!=1:return None
    beta=X[0];singularity=beta-T[0]
    return sum(a)+sum(b)+G-singularity,beta,singularity

def fee_grid(c,Y,Z):
    m,z=len(Y),len(Z);p=[v[2]for v in c.V]
    def pref(seq):
        r=[0]
        for v in seq:r.append(r[-1]+c.V[v][1])
        return r
    py,pz=pref(Y),pref(Z)
    lo=[[10**30]*(z+1)for _ in range(m+1)];hi=[[-1]*(z+1)for _ in range(m+1)]
    lo[0][0]=hi[0][0]=c.C0
    for i in range(m+1):
        for j in range(z+1):
            t=py[i]+pz[j]
            if i<m:
                d=t*p[Y[i]];lo[i+1][j]=min(lo[i+1][j],lo[i][j]+d);hi[i+1][j]=max(hi[i+1][j],hi[i][j]+d)
            if j<z:
                d=t*p[Z[j]];lo[i][j+1]=min(lo[i][j+1],lo[i][j]+d);hi[i][j+1]=max(hi[i][j+1],hi[i][j]+d)
    return lo[m][z],hi[m][z]

def invoice_law(c,Y,Z):
    m,z=len(Y),len(Z)
    # Validate complete open queues rather than applying the characterization to a restricted or repriced domain.
    assert set(Y).isdisjoint(Z) and set(Y)|set(Z)==set(range(c.n))
    assert set(c.D)==set([*zip(Y,Y[1:]),*zip(Z,Z[1:])]) and c.W==((0,c.n-1),)*c.n
    lo,hi=fee_grid(c,Y,Z);assert hi<=c.B
    YY={u:i+1 for i,u in enumerate(Y)};ZZ={u:i+1 for i,u in enumerate(Z)}
    def prefix(q):
        A=[0];B=[0]
        for u in q:A.append(A[-1]+c.V[u][1]);B.append(B[-1]+c.V[u][2])
        return A,B
    OY,PY=prefix(Y);OZ,PZ=prefix(Z)
    F=lambda i,j:OY[i]*PZ[j]-PY[i]*OZ[j]
    def raw(x,y):
        E=0
        if x in YY and y in ZZ:E=-F(YY[x],ZZ[y]-1)
        if x in ZZ and y in YY:E=F(YY[y]-1,ZZ[x])
        return 500000*E+c.B*c.R[x][y]
    end=lambda u:500000*F(m,z)if u in ZZ else 0
    Cref=c.score(Z+Y)['C']
    a=recognize(Y,Z,lambda u,v:c.S[u][v],lambda u:0)
    b=recognize(Y,Z,raw,end)
    if a is not None:a=(a[0]+c.Q,a[1],a[2])
    if b is not None:b=(b[0]+500000*Cref,b[1],b[2])
    return dict(H=a,T=b,fee_min=lo,fee_max=hi,original_hard_unclipped=True)
def checks():
    c,r=generate()
    Y=list(range(250));Z=list(range(250,500))
    out=invoice_law(c,Y,Z)
    assert out['H']==(24951000,1000,0)
    assert out['T']==(162622500000,10000000,70000000)
    R=list(c.R);v=list(R[Y[0]]);v[Z[0]]+=1;R[Y[0]]=tuple(v)
    bad=Case(c.n,c.L,c.B,c.V,c.S,tuple(R),c.D,c.W)
    assert invoice_law(bad,Y,Z)['T']is None
    # Fresh deterministic original raw adjacency tables. Compare recognition with full literal answers.
    rng=random.Random(3457221);tested=words=accept=0
    for m in (2,3,4):
        for z in (2,3,4):
            Y=list(range(m));Z=list(range(m,m+z));n=m+z
            for seed in range(18):
                wt=[[rng.randrange(21)for _ in range(n)]for _ in range(n)]
                if seed%3==0:
                    p=[rng.randrange(-9,10)for _ in range(n)]
                    b=rng.randrange(7)
                    for u in range(n):
                        for v in range(n):wt[u][v]=p[v]-p[u]+b*((u<m)!=(v<m))
                    c=rng.randrange(4)
                    wt[Y[-1]][Z[0]]+=c;wt[Z[-1]][Y[0]]+=c
                    # Equal start contribution of the two possible initial names.
                    # src-free telescoping requires p(Y_1)=p(Z_1). Implement all remaining changes from that gauge.
                    pp=p[Z[0]]-p[Y[0]]
                    wt[Y[0]]=[x-pp for x in wt[Y[0]]]
                    for j in range(n):wt[j][Y[0]]+=pp
                    last=lambda e,p=p,pp=pp,Y=Y:-p[e]-(pp if e==Y[0] else 0)
                else:last=lambda _:0
                tab={}
                for L in combinations(range(n),m):
                    inds=set(L);it=iter(Y);jt=iter(Z)
                    w=[next(it)if i in inds else next(jt)for i in range(n)]
                    k=sum((a<m)!=(b<m)for a,b in zip(w,w[1:]))
                    h=sum(wt[a][b] for a,b in zip(w,w[1:]))+last(w[-1])
                    tab.setdefault(k,set()).add(h);words+=1
                q=recognize(Y,Z,lambda a,b:wt[a][b],last)
                fit=all(len(a)==1 for a in tab.values())
                assert (q is not None)==fit
                if q is not None:
                    A,b,c=q
                    assert all({A+b*(k-1)+c*(k==1)}==w for k,w in tab.items())
                    accept+=1
                tested+=1
    return dict(recovery_verification=True,native500=out,one_unit_mutation_rejected=True,tiny_tables=tested,whole_words=words,recognized=accept,
                note='Toy tables are arbitrary integer adjacency weights, not all native quality values; 500 original format is verified separately.')
if __name__=='__main__':print(json.dumps(checks(),indent=2))
