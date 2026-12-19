#!/usr/bin/env python3
"""Recreate the native 500-job sharp 3-supported-word example from the retained proof, not the vanished original bytes."""
from recovered_invoice import Case,sha
from decimal import Decimal,getcontext
from pathlib import Path
import argparse,gzip,json
getcontext().prec=60
D=Decimal
def setup(m=249):
    # m Y names; pivot X; m+1 names Z. Original mapping may have used different IDs.
    Y=list(range(m));X=m;Z=list(range(m+1,2*m+2));n=2*m+2;assert n<=500
    V=((0,0,10000,1),)*m+((0,50000,1,1),)+((0,0,1,1),)*(m+1)
    cheap=Y+[X]+Z;low=[X]+Z+Y
    high=[X]+[z for q in zip(Z,Y)for z in q]+[Z[-1]]
    exact=set()
    for u in (cheap,low,high):exact.update(zip(u,u[1:]))
    direction=lambda a,b:(a in Y and b in Z)or (a in Z and b in Y)
    S=[];R=[]
    for a in range(n):
        sa=[];ra=[]
        for b in range(n):
            yz=direction(a,b);g=100000 if yz else 13566
            if (a,b)not in exact and b!=X:g-=10000
            if b==X and a in Y and a!=Y[-1]:g-=1
            sa.append(g);ra.append(1000*yz)
        S.append(tuple(sa));R.append(tuple(ra))
    dag=tuple([*zip(Y,Y[1:]),*zip([X,*Z],Z)])
    Cbase=(m+1)*50000+10000*m+(m+2)+50000
    B=Cbase+500000000*m+1
    c=Case(n,1,B,V,tuple(S),tuple(R),dag,((0,n-1),)*n)
    def wit(s):
        q=m-s
        return Y[:q]+[X]+Z[:q]+[v for p in zip(Z[q:],Y[q:])for v in p]+[Z[-1]]
    def ledger(s,k):
        C=Cbase+500000000*s;R=1000*k
        H=(n-1)*13566+86434*k-int(0<s<m)
        return H,C,R
    def sc(H,C,R):return D(100)*H/(100000*(n-1))*(-D(C)/B-D(R)/500000).exp()
    z=[]
    for s in range(m+1):
        for k in (range(1,2*s+1)if s else [0]):
            a=ledger(s,k);z.append((sc(*a),s,k,a))
            if 0<s<m:
                # Exact convex combination matches money and risk, with one full native milli-unit quality advantage.
                N=m*(2*m-1)
                A=[(m-s)*(2*m-1),2*m*s-m*k,m*k-s]
                assert min(A)>=0 and sum(A)==N
                v=[ledger(0,0),ledger(m,1),ledger(m,2*m)]
                vv=[sum(x[i]*w for x,w in zip(v,A))for i in range(3)]
                assert vv==[N*(a[0]+1),N*a[1],N*a[2]]
    for s in range(m+1):
        off=c.score(wit(s));a=ledger(s,2*s)
        assert off['valid']and (off['H'],off['C'],off['R'])==a
    o=max(z);assert o[2]==2*o[1]
    sr=[sc(*ledger(0,0)),sc(*ledger(m,1)),sc(*ledger(m,2*m))]
    for q,try_ in zip((cheap,low,high),sr):
        f=c.score(q);assert f['valid']and abs(D(f['points'])-try_)<D('1e-12')
    result=dict(recreated=True,n=n,B=B,fee_base=Cbase,checked_orbit_upper_bounds=len(z),actual_top_turn_witnesses=m+1,
            best_true=str(o[0]),best_supported=str(max(sr)),unseen_by_support=str(o[0]-max(sr)),best_s=o[1],best_k=o[2],witness=[x+1 for x in wit(o[1])])
    return c,result
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--emit',type=Path);a=ap.parse_args();c,r=setup()
    assert c.B==124515040252 and r['fee_base']==15040251 and r['checked_orbit_upper_bounds']==62251
    assert abs(D(r['unseen_by_support'])-D('8.19514897672715'))<D('1e-12')
    if a.emit:
        raw=c.to_bytes()
        (a.emit/'native-zipper500.recreated.in.gz').write_bytes(gzip.compress(raw,mtime=0))
        r['recreated_raw_sha']=sha(raw)
        (a.emit/'native-zipper500.recovery.json').write_text(json.dumps(r,indent=2)+'\n')
    print(json.dumps({k:v for k,v in r.items()if k!='witness'},indent=2))
if __name__=='__main__':main()
