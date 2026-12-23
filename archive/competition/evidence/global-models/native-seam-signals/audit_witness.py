#!/usr/bin/env python3
"""Independent proof-by-exhaustion of the designed 18-name/two-chain subclass, not general search."""
import argparse,sys,json,itertools,math,hashlib
from decimal import Decimal
from pathlib import Path
H=Path(__file__).resolve().parent;sys.path.insert(0,str(H.parents[1]/'validation/paired-continuations'));from checker import Instance
p=argparse.ArgumentParser();p.add_argument('input',type=Path);p.add_argument('blind',type=Path);p.add_argument('--best-out',type=Path);a=p.parse_args()
I=Instance.read(a.input);n=I.n
cols=[p for p,(l,r)in enumerate(I.W)if l!=r];setc=set(cols);ix={p:i for i,p in enumerate(cols)}
assert len(cols)==18 and len(cols)%2==0 and all(I.W[i]==(i+1,i+1)for i in range(n)if i not in setc)
sz=len(cols)//2;lft=cols[:sz];rgt=cols[sz:]
assert set(I.D)==set(zip(lft,lft[1:]))|set(zip(rgt,rgt[1:]))
assert all(p+1 not in setc and p-1 not in setc for p in cols)
J=I.jobs;C0=sum(I.L*p+o*q for _,o,p,q in J)
aO=[0]*(n+1);aP=[0]*(n+1);cfix=C0;Gfix=Rfix=0
for t in range(n):
    q,o,p,_=J[t];aO[t+1]=aO[t];aP[t+1]=aP[t]
    if t not in setc:
        cfix+=aO[t]*p;aO[t+1]+=o;aP[t+1]+=p
        if t and t-1 not in setc:Gfix+=I.S[(t-1)*n+t];Rfix+=I.R[(t-1)*n+t]
def components(seq):
    c=cfix;g=Gfix;r=Rfix;paidO=0
    for t,x in zip(cols,seq):
        _,o,p,_=J[x];c+=aO[t]*p+(aP[-1]-aP[t+1])*o+paidO*p;paidO+=o
        if t:g+=I.S[(t-1)*n+x];r+=I.R[(t-1)*n+x]
        if t+1<n:g+=I.S[x*n+t+1];r+=I.R[x*n+t+1]
    return c,g,r
def swaps(seq):
    seen=set();ct=0
    for t in range(len(seq)):
        if t in seen:continue
        ct-=1
        while t not in seen:ct+=1;seen.add(t);t=ix[seq[t]]
    return ct
def bytes_for(s):
    w=list(range(n))
    for t,x in zip(cols,s):w[t]=x
    return (' '.join(str(z+1)for z in w)+'\n').encode()
def raw(t):
    c,g,r=t
    return 100*(I.Q+g)/(I.Q+100000*(n-1))*math.exp(-c/I.B-r/500000) if c<=I.B else 0
root=I.judge(bytes_for(cols),True);candidate=I.judge(a.blind,True);rows=0;geo=0;fe=0;near=0;topnear=-1;best=(-1,None);min_gain=999
for L in itertools.combinations(range(len(cols)),sz):
    rows+=1;lpos=set(L);a1=iter(lft);b1=iter(rgt);seq=[next(a1)if t in lpos else next(b1)for t in range(len(cols))]
    if any(not I.W[x][0]<=t+1<=I.W[x][1]for t,x in zip(cols,seq)):continue
    geo+=1;val=components(seq)
    if val[0]>I.B:continue
    fe+=1;sc=raw(val);sw=swaps(seq)
    if sw<=2:near+=1;topnear=max(topnear,sc)
    if sc>float(root['score'])+1e-12:min_gain=min(min_gain,sw)
    if sc>best[0]:best=(sc,seq)
bo=bytes_for(best[1]);ind=I.judge(bo,True);assert abs(float(ind['score'])-best[0])<1e-11;assert abs(topnear-float(root['score']))<1e-11
if a.best_out:a.best_out.write_bytes(bo)
print(json.dumps({'all_two_chain_interleavings':rows,'geometry_permitted':geo,'hard_legal':fe,'at_most_two_legal':near,'minimum_transpositions_to_any_true_improvement':min_gain,'best_score_at_most_two':topnear,'base':root,'blind':candidate,'global_best_on_designed_input':ind,'scope':'all full original permutations: other names fixed, the only 18 mobile names obey two original total chains'},sort_keys=True,indent=1))
