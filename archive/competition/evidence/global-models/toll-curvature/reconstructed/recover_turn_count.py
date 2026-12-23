#!/usr/bin/env python3
"""Recreate the two-open-queue joint native toll rigidity example from its formula."""
from recovered_invoice import Case,sha
from decimal import Decimal,getcontext
from pathlib import Path
import argparse,gzip,json
getcontext().prec=60
D=Decimal
def generate(m=250):
    n=2*m;assert m%2==0
    Y=tuple(range(m));Z=tuple(range(m,n))
    # Name indices become one-based queue indices inside the original literal fees.
    V=tuple((0,2*(i%2)if i<m else 1,1,1)for i in range(n))
    S=[];R=[]
    for i in range(n):
        ss=[];rr=[]
        for j in range(n):
            hop=(i<m)!=(j<m);extra=0
            if i<m<=j and i%2==0:extra=j-m
            if j<m<=i and j%2==1:extra=-(i-m+1)
            one=(i==m-1 and j==m)or(i==n-1 and j==0)
            ss.append(50000+1000*hop);rr.append(400+20*hop-extra+140*one)
        S.append(tuple(ss));R.append(tuple(rr))
    c=Case(n,1,500000,V,tuple(S),tuple(R),tuple([*zip(Y,Y[1:]),*zip(Z,Z[1:])]),((0,n-1),)*n)
    def w(k,first=0,longfirst=True):
        atoms=k+1
        lens=[(atoms+1)//2,atoms//2]if first==0 else [atoms//2,(atoms+1)//2]
        available=[m,m];i0=[0,0];v=[]
        for z in range(atoms):
            u=(first+z)%2
            if longfirst:
                r=available[u]-lens[u]+1
            else:
                r=available[u] if lens[u]==1 else 1
            v.extend(u*m+i for i in range(i0[u],i0[u]+r))
            lens[u]-=1;available[u]-=r;i0[u]+=r
        assert i0==[m,m] and sum((i<m)!=(j<m)for i,j in zip(v,v[1:]))==k
        return v
    rows=[]
    for k in range(1,n):
        hrs=[]
        for first,long in [(0,True),(1,True),(0,False)]:
            r=c.score(w(k,first,long));assert r['valid']
            C,H,R=r['C'],r['H'],r['R']
            assert 125375<=C<=125625 and H==24950000+1000*k
            assert C+R==325225+20*k+140*(k==1)
            hrs.append((C,H,R))
        z=D(100)*(24950000+1000*k)/(100000*(n-1))*(-D(325225+20*k+140*(k==1))/500000).exp()
        rows.append(dict(k=k,pts=str(z),witness_grades=hrs))
    best=max(rows,key=lambda x:D(x['pts']));assert best['k']==50
    A=c.score(Y[:1]+Z+Y[1:]);B=c.score(Y[:2]+Z+Y[2:])
    assert (A['C'],B['C'])==(125375,125625)
    assert A['C']+A['R']==B['C']+B['R'] and A['R']-B['R']==250
    return c,dict(recreated=True,actual_input_sha=sha(c.to_bytes()),ratio_correction='C+R_milli = 325225+20k+140·[k=1]',
                   proof_all_supported_counts=n-1,native_fee_min=125375,native_fee_max=125625,best=best,k2_distinct_parts=[A,B],
                   actual_witness_graded_count=3*(n-1),best_witness=[x+1 for x in w(50)])
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--emit',type=Path);a=ap.parse_args();c,r=generate()
    if a.emit:
        (a.emit/'native-turn50.recreated.in.gz').write_bytes(gzip.compress(c.to_bytes(),mtime=0))
        (a.emit/'native-turn50.recovery.json').write_text(json.dumps(r,indent=2)+'\n')
    print(json.dumps({k:v for k,v in r.items()if k!='best_witness'},indent=2))
if __name__=='__main__':main()
