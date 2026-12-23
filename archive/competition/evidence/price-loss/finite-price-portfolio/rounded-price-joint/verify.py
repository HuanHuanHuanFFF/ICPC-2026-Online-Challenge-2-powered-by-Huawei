"""Exact observation-box check on two archived menus at the two settled quotes."""
import argparse,base64,gzip,hashlib,itertools,json,sys
from fractions import Fraction as F
from pathlib import Path

SHA='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
A=F(17,20)
B=F(19,20)
W=B-A
RMAX=500000
E=10**80

def ceil(a,b): return -((-a)//b)
def rne(a):
    v=a.__floor__();d=a-v
    return v+int(d>F(1,2) or (d==F(1,2) and v%2!=0))
def dec(a,n=24):
    if isinstance(a,(int,F)):a=(F(a),F(a))
    t=10**n
    def s(q):return ('-'if q<0 else '')+str(abs(q)//t)+'.'+str(abs(q)%t).zfill(n)
    return [s((a[0]*t).__floor__()),s((a[1]*t).__ceil__())]
def sub(s,t):return s[0]-t[1],s[1]-t[0]
def min_outer(f):return min(w[0]for w in f),min(w[1]for w in f)
def max_outer(f):return max(w[0]for w in f),max(w[1]for w in f)
def ln_unit(a):
    z=(a-1)/(a+1);assert 0<=z<=F(1,3)
    t=z
    s=F(0)
    for j in range(35):
        s+=2*t/(2*j+1)
        t*=z*z
    return s,s+2*t/(71*(1-z*z))
LN2=ln_unit(F(2))
def ln(a):
    a=F(a);assert a>0
    k=0
    while a<1:k-=1;a*=2
    while a>=2:k+=1;a/=2
    l,h=ln_unit(a)
    u,v=(k*LN2[0],k*LN2[1])if k>=0 else(k*LN2[1],k*LN2[0])
    return l+u,h+v
def exminus(s):
    assert 0<s<2
    n,d=s.numerator,s.denominator
    a=b=x=y=E
    for h in range(1,69):
        x=x*n//(d*h); y=ceil(y*n,d*h)
        a+=x; b+=y
    b+=ceil(ceil(y*n,69*d)*70*d,70*d-n)
    return F(E,b),F(E,a)
def score(x,D):
    a,b=exminus(D)
    return 100*x*a,100*x*b
def objective(x,p):
    l,h=ln(x);return l-p,h-p
def transform(p,q):
    return (B*p-A*q)/W,(p-q)/W
def qcells(p,q,t):
    s=10**t
    C=tuple(rne(a*s)for a in (p,q))
    w=F(1,2*s)
    z=tuple(F(a,s)for a in C)
    return C,((z[0]-w,z[0]+w),(z[1]-w,z[1]+w)),z,w
def exact_obs(Y,d,U):
    H,P=Y['X'],Y['P']
    P1,P2=H/U-A*P,H/U-B*P
    cell,Q,z,w=qcells(P1,P2,d)
    hx,pp=transform(*z)
    xx,dd=18*w,20*w
    C=list(itertools.product(*Q))
    T=[transform(*c)for c in C]
    assert all(0<x<1 and 0<p<2 for x,p in T)
    assert A+W==B and min(x for x,p in T)==hx-xx and max(x for x,p in T)==hx+xx
    I=objective(hx-xx,pp+dd)
    J=objective(hx+xx,pp-dd)
    lo=min_outer([objective(x,p)for x,p in T])
    max_points=C[:]
    for x in Q[0]:
        y=(B*x-W*A)/A
        if Q[1][0]<=y<=Q[1][1]:max_points.append((x,y))
    for y in Q[1]:
        x=(W*B+A*y)/B
        if Q[0][0]<=x<=Q[0][1]:max_points.append((x,y))
    hi=max_outer([objective(*transform(x,y))for x,y in max_points])
    inside=A<=hx-xx and hx+xx<=B
    if inside:
        assert lo==objective(hx-w,pp) and hi==objective(hx+w,pp)
    assert I[0]<=lo[0] and J[1]>=hi[1]
    # H is an integer at the native scale. This is only the projection of the observation closure.
    h0,h1=((hx-xx)*U).__ceil__(),((hx+xx)*U).__floor__()
    assert h0<=H<=h1
    return dict(cell=cell,indep=(I[0],J[1]),joint=(lo[0],hi[1]),joint_inf_enclosure=lo,joint_sup_enclosure=hi,
                in_slopes=inside,H_integer_projection=(h0,h1),digits=d)
def book(doc,name):
    g=doc['graphs'][name]
    U=g['Q']+100000*(g['n']-1)
    data=[]
    for i,(a,r)in enumerate(sorted(g['readings'].items())):
        P=F(r['C'],g['B'])+F(r['r'],RMAX)
        assert r['C']<=g['B'] and 0<P<2
        data.append(dict(i=i,sha=a,C=r['C'],X=F(r['g']+g['Q']),r=r['r'],P=P))
    return U,data
def regular(name,U,D,A,B,ds):
    a,b=D[A],D[B]
    t=sub(objective(a['X']/U,a['P']),objective(b['X']/U,b['P']))
    assert t[0]>0
    rows=[]
    for d in ds:
        p,q=exact_obs(a,d,U),exact_obs(b,d,U)
        E=sub(p['indep'],q['indep']);Fj=sub(p['joint'],q['joint'])
        # Prove simultaneous relaxed forward/reverse rank only if attained interval interiors overlap.
        can_flip=(p['joint_inf_enclosure'][1]<q['joint_sup_enclosure'][0] and
                  q['joint_inf_enclosure'][1]<p['joint_sup_enclosure'][0])
        assert all(v['in_slopes']for v in (p,q))
        rows.append(dict(digits=d,rounded_pair_cells_winner_and_runner=[v['cell']for v in (p,q)],
           indep_log_gap_outer=dec(E,25),joint_log_gap_outer=dec(Fj,25),
           correlation_tightened_width_factor=dec(F(E[1]-E[0],Fj[1]-Fj[0]),6),
           joint_forces_true_order=Fj[0]>0,indep_forces_true_order=E[0]>0,
           relaxed_boxes_admit_both_orders=can_flip,native_H_integer_projection=[v['H_integer_projection']for v in (p,q)]))
    return dict(name=name,native_X_and_P_for_validation=[(v['i'],int(v['X']),str(v['P']),v['sha'])for v in (a,b)],
                true_log_gap=dec(t),true_raw_gap=dec(sub(score(a['X']/U,a['P']),score(b['X']/U,b['P'])),25),rows=rows)
def whole_bench(U,D):
    docs=[]
    for d in (5,6):
        K={r['i']:exact_obs(r,d,U) for r in D}
        for mode in ('indep','joint'):
            best=422
            L=K[best][mode][0]
            j=max((i for i in K if i!=best),key=lambda i:K[i][mode][1])
            upper=K[j][mode][1]
            docs.append(dict(precision=d,mode=mode,strictly_certified_index_422= L>upper,
                             nearest_box_competitor=j,log_margin_lower=dec(L-upper,26)))
    assert docs[-1]['strictly_certified_index_422'] and not docs[-2]['strictly_certified_index_422']
    return docs
def fibre(U,D):
    digits=5
    cells={}
    for r in D:
        e=tuple(rne((r['X']/U-lam*r['P'])*10**digits)for lam in (A,B))
        cells.setdefault(e,[]).append(r['i'])
    key=(10176,620)
    assert cells[key]==[199,409]
    a,b=D[199],D[409]
    x=sub(objective(a['X']/U,a['P']),objective(b['X']/U,b['P']))
    assert x[0]>0
    y=sub(score(a['X']/U,a['P']),score(b['X']/U,b['P']))
    return dict(digits=digits,common_cells=key,rows=[(r['i'],r['sha'],int(r['X']),r['C'],r['r'])for r in (a,b)],
                true_log_gap=dec(x),true_raw_gap=dec(y),exact_native_winner=a['i'])
def main():
    p=argparse.ArgumentParser();p.add_argument('--ledger',type=Path,default=Path('bills.json.gz'));p.add_argument('--base64-stdin-length',type=int);a=p.parse_args()
    b=base64.b64decode(sys.stdin.buffer.read(a.base64_stdin_length))if a.base64_stdin_length else a.ledger.read_bytes()
    assert hashlib.sha256(b).hexdigest()==SHA
    W=json.loads(gzip.decompress(b))
    U,D=book(W,'bench0-dense')
    X=regular('bench0-dense',U,D,422,326,(4,5,6,7,8,9,10))
    assert X['rows'][1]['relaxed_boxes_admit_both_orders'] and X['rows'][2]['joint_forces_true_order'] and not X['rows'][2]['indep_forces_true_order']
    K=whole_bench(U,D)
    FIBRE=fibre(U,D)
    U,T=book(W,'dev-chain-braid-01')
    Y=regular('dev-chain-braid-01',U,T,12,36,(4,5,6))
    assert all(x['joint_forces_true_order']for x in Y['rows'])
    assert not Y['rows'][0]['indep_forces_true_order']and not Y['rows'][1]['indep_forces_true_order']and Y['rows'][2]['indep_forces_true_order']
    print(json.dumps(dict(pinned_native_archives=SHA,bench_champion_second=X,bench_old_row_count=len(D),bench_archive_full_menu_winner_certification=K,
           bench_native_distinct_scores_under_same_pair_quantization=FIBRE,chain_control=Y,
           scope='Same native B/Q/U and already affordable rows; simulated nearest-even display of exactly the original two normalizations; no latent measurement point is a new word.'),
           sort_keys=True,indent=2))
if __name__=='__main__':main()
