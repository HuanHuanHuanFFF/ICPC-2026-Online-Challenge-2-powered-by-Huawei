#!/usr/bin/env python3
"""Deterministically regenerate and exactly verify the native five-job full-pivot fractional witness."""
from recovered_invoice import Case,sha
from fractions import Fraction
from itertools import permutations
from pathlib import Path
from scipy.optimize import linprog
from scipy.sparse import coo_matrix
import argparse,json,random,numpy as np
def regenerate():
    n=5;N=n+1
    pairs=[(u,v)for u in range(N)for v in range(N)if u!=v]
    eq=[];le=[];ix={};names=[]
    def tag(k):
        if k not in ix:ix[k]=len(names);names.append(k)
        return ix[k]
    def y(u,v):return tag(('y',u,v))
    def x(u,v):return tag(('x',u,v))
    def f(z,u,v):return tag(('f',z,u,v))
    for u in range(N):
        eq.append(([(y(u,v),1)for v in range(N)if v!=u],1))
        eq.append(([(y(v,u),1)for v in range(N)if v!=u],1))
    for u in range(n):
        for v in range(u):eq.append(([(x(u,v),1),(x(v,u),1)],1))
    for u,v in pairs:
        if u==n or v==n:continue
        le.append(([(y(u,v),1),(x(u,v),-1)],0))
        for z in range(n):
            if z in (u,v):continue
            le.append(([(y(u,v),1),(x(u,z),1),(x(v,z),-1)],1))
            le.append(([(y(u,v),1),(x(u,z),-1),(x(v,z),1)],1))
            le.append(([(x(u,v),1),(x(v,z),1),(x(u,z),-1)],1))
    # Every complete commodity flow, with every edge capacity f<=y. No separation cap.
    for z in range(n):
        E=[(u,v)for u,v in pairs if u!=z and v!=n]
        for u,v in E:le.append(([(f(z,u,v),1),(y(u,v),-1)],0))
        for u in range(N):
            t=[(f(z,a,b),1)for a,b in E if a==u]
            if u<n and u!=z:t.append((x(u,z),-1))
            eq.append((t,int(u==n)))
        for v in range(N):
            t=[(f(z,a,b),1)for a,b in E if b==v]
            if v<n and v!=z:t.append((x(v,z),-1))
            eq.append((t,int(v==z)))
    assert len(eq)==82 and len(le)==305
    # Original explicitly fixed seed for n=5, zero-based draw index 4.
    rng=random.Random(29877211+n)
    for k in range(5):
        S=tuple(tuple(rng.randrange(7)if i!=j else 0 for j in range(n))for i in range(n))
    def arr(rows):
        r=[];c=[];d=[];b=[]
        for i,(v,w) in enumerate(rows):
            b.append(w)
            for j,a in v:r.append(i);c.append(j);d.append(a)
        return coo_matrix((d,(r,c)),shape=(len(rows),len(names))).tocsr(),b
    E,b=arr(eq);A,d=arr(le)
    w=np.zeros(len(names))
    for u,v in pairs:
        if u<n and v<n:w[ix['y',u,v]]=S[u][v]
    p=linprog(-w,A_ub=A,b_ub=d,A_eq=E,b_eq=b,bounds=(0,1),method='highs')
    assert p.success
    a=[Fraction(float(q)).limit_denominator(12000)for q in p.x]
    assert all(0<=v<=1 for v in a)
    dot=lambda L:sum(t*a[j]for j,t in L)
    assert all(dot(l)==b for l,b in eq) and all(dot(l)<=b for l,b in le)
    H=sum(a[ix['y',u,v]]*S[u][v]for u,v in pairs if u<n and v<n)
    c=Case(n,1,n*(n+3)//2,((0,1,1,1),)*n,tuple(tuple(1000*v for v in r)for r in S),((0,)*n,)*n,(),((0,n-1),)*n)
    p=[(c.score(w),w)for w in permutations(range(n))]
    assert all(t['valid'] and t['C']==c.B for t,w in p)
    m,v=max(p,key=lambda t:t[0]['H'])
    assert len(p)==120 and m['H']==18000 and H==Fraction(37,2)
    return c,dict(recovered_verification=True,n=n,S=S,full_eq=len(eq),full_ineq=len(le),words=len(p),C_equals_B=c.B,
      native_H_best_milli=m['H'],best_physical_word=[u+1 for u in v],raw_score=m['points'],
      fractional_H_milli=int(H*1000),rational_witness=[[name,q.numerator,q.denominator]for name,q in zip(names,a)if q],original_input_sha=sha(c.to_bytes()))
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--emit',type=Path);a=ap.parse_args()
    c,r=regenerate()
    if a.emit:
        (a.emit/'native-full-pivot-fraction.recreated.in').write_bytes(c.to_bytes())
        (a.emit/'native-full-pivot-fraction.recovery.json').write_text(json.dumps(r,indent=2)+'\n')
    print(json.dumps({k:x for k,x in r.items()if k!='rational_witness'},indent=2))
if __name__=='__main__':main()
