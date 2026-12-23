"""Recover the exact six-snapshot affine-price obstruction from the pinned original menu."""
import argparse,base64,gzip,hashlib,json,sys
from fractions import Fraction as F
from itertools import combinations
from pathlib import Path
from verify import delta,decimal,sgn

SHA='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
POINTS=((22312835,113),(22312836,7),(22815519,7),(22815520,20),(25880644,20),(25880645,36))
M=500000
def get():
    p=argparse.ArgumentParser()
    p.add_argument('--ledger',default=Path('bills.json.gz'),type=Path)
    p.add_argument('--base64-stdin-length',type=int)
    a=p.parse_args()
    b=base64.b64decode(sys.stdin.buffer.read(a.base64_stdin_length))if a.base64_stdin_length else a.ledger.read_bytes()
    assert hashlib.sha256(b).hexdigest()==SHA
    D=json.loads(gzip.decompress(b))['graphs']['dev-window-pins-02']
    assert D['B']==8103485853662 and D['Q']==16873401 and D['n']==347 and len(D['readings'])==146
    return D
def exact():
    d=get();B=d['B'];R=[(sid,w['C'],w['g'],w['r'])for sid,w in sorted(d['readings'].items())]
    Z=[M*c+B*r for sid,c,g,r in R]
    G=[x[2]for x in R]
    assert all(c<=B for sid,c,g,r in R)
    def bounds(i):
        low=(F(0),None);up=None
        for j in range(len(R)):
            if j==i:continue
            dp=Z[i]-Z[j];dg=G[i]-G[j]
            if dp==0:
                assert dg>0
                continue
            h=F(dg*M*B,dp)
            if dp<0 and h>low[0]:low=(h,j)
            if dp>0 and (up is None or h<up[0]):up=(h,j)
        if up:
            assert low[0]<up[0]
            q=(low[0]+up[0])/2
        else:q=low[0]+1
        assert all(F(G[i]-G[j])-q*F(Z[i]-Z[j],M*B)>0 for j in range(len(R))if i!=j)
        return low,up
    def bc(i,q):
        sid,c,g,r=R[i]
        return c,g+q,r
    def log(j,i,q):return delta(bc(j,q),bc(i,q),B)
    K={}
    records=[]
    for q,i in POINTS:
        r={j:log(j,i,q) for j in range(len(R))if j!=i}
        assert all(x[0]>0 for x in r.values())
        jj=min(r,key=lambda j:r[j][0])
        L,U=bounds(i)
        K[i]=L,U
        records.append(dict(native_q_milli=q,true_mask_idx=i,true_row=R[i],predicted_price_support_exact=[str(L[0]),str(U[0])if U else None],
                            supporting_row_indices=[L[1],U[1]if U else None],true_clearance=decimal(r[jj],28),nearest_rival=jj))
    roots=[]
    for (l,a),(r,b) in zip(POINTS[::2],POINTS[1::2]):
        x,y=F(l),F(r)
        assert sgn(log(a,b,x))==-1 and sgn(log(a,b,y))==1
        assert all(log(j,b,x)[0]>0 and log(j,a,y)[0]>0 for j in range(len(R))if j not in (a,b))
        for i in range(53):
            s=(x+y)/2
            if sgn(log(a,b,s))>0:y=s
            else:x=s
        roots.append(dict(between_indices=[a,b],Q_milli_real_root_bounds=decimal((x,y),13),last_integer_before=l,first_integer_after=r,
                          exact_adjacent_log_Q_bounds=[decimal(log(a,b,q),29)for q in (l,r)]))
    lower=[];upper=[]
    for i,j in combinations(range(len(POINTS)),2):
        q,a=POINTS[i];n,b=POINTS[j]
        lo,hi=K[a];L,U=K[b]
        if hi is not None:lower.append((L[0]-hi[0],n-q,i,j))
        if U is not None:upper.append((U[0]-lo[0],n-q,i,j))
    l=max(lower,key=lambda a:a[0]/a[1]);u=min(upper,key=lambda a:a[0]/a[1])
    assert l[0]/l[1]>u[0]/u[1]
    t,L,U=max(((a*m-b*n)/(2*(m+n)),(a,n,i,j),(b,m,r,s)) for a,n,i,j in lower for b,m,r,s in upper)
    a=max((v-2*t)/n for v,n,i,j in lower)
    assert a==min((v+2*t)/n for v,n,i,j in upper)
    b=max(K[i][0][0]-t-a*q for q,i in POINTS)
    assert b<=min(K[i][1][0]+t-a*q for q,i in POINTS if K[i][1]is not None)
    vals=[a*q+b for q,i in POINTS]
    assert min(vals)>0
    assert max(max(K[i][0][0]-v,v-K[i][1][0]if K[i][1]is not None else -1,F(0))
               for v,(q,i) in zip(vals,POINTS))==t
    print(json.dumps(dict(source_sha=SHA,graph_sha=d['native_sha'],B=B,nominal_Q=d['Q'],n=d['n'],true_switches=roots,
                          observations=records,affine_slope_lower_bound=decimal(l[0]/l[1],26),affine_slope_upper_bound=decimal(u[0]/u[1],26),slope_lower_rows=l[2:],slope_upper_rows=u[2:],
                          minimax_uniform_H_correction_milli=decimal(t,22),exact_minimax_uniform_H_correction=str(t),
                          optimal_affine_a=str(a),optimal_affine_b=str(b)),sort_keys=True,indent=2))
if __name__=='__main__':exact()
