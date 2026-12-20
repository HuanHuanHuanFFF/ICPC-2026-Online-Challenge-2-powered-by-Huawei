"""Post-reset receipt-level recheck on two SHA-pinned archive members; never reads/runs a solver."""
import argparse, base64, collections, gzip, hashlib, io, itertools, json, math, sys, tarfile
from fractions import Fraction as F
from pathlib import Path
import numpy as np

BILL_SHA='99a88fdeb886bce398866377167a898c7cdca4cb3f182e404a44ea04cbdb07be'
LATE_SHA='4a2622a4692f4ff397d99d494105ae00ceab94b6d6721e985ee934aa53943251'
BILL_TAR_SHA='22654166258a52bf22c149175186143bc3e96be85c54446529c26bc35af6534e'
LATE_TAR_SHA='271e900711069662ac97b44e305cbfccc3e8e236a224403b654aaae0e9b7e331'
M=500000
S=10**54
E=10**80
GMAX=10**15
NATIVE=collections.OrderedDict()
LATE={}
def sha(v): return hashlib.sha256(v).hexdigest()
def receive(b,h):
    assert sha(b)==h,(sha(b),h)
    return tarfile.open(fileobj=io.BytesIO(b),mode='r:gz')
def inside(t,where,d):
    v=t.extractfile(where).read()
    assert sha(v)==d
    return v
def ioargs():
    a=argparse.ArgumentParser()
    a.add_argument('--ordinary',type=Path,default=Path('ordinary-affine-width-and-seam-addenda.tar.gz'))
    a.add_argument('--late',type=Path,default=Path('ordinary-slot-coverage-and-score-bridge.tar.gz'))
    a.add_argument('--base64-stdin-lengths',type=int,nargs=2)
    z=a.parse_args()
    if z.base64_stdin_lengths:
        p,q=map(lambda n:base64.b64decode(sys.stdin.buffer.read(n)),z.base64_stdin_lengths)
    else:p,q=z.ordinary.read_bytes(),z.late.read_bytes()
    t=receive(p,BILL_TAR_SHA);w=receive(q,LATE_TAR_SHA)
    Z=json.loads(gzip.decompress(inside(t,'sync-ordinary-objective/high-bills.json.gz',BILL_SHA)))['rows']
    NATIVE.update({'/'.join(r['key']):r for r in Z});assert len(NATIVE)==798
    LATE.update(json.loads(inside(w,'seams/ordinary-macro-coverage/results.json',LATE_SHA))['cube_results'])
    assert len(LATE)==12
def chart(key):
    if key in LATE:
        d=LATE[key]; B=d['B'];Q=d['Q_milli'];U=Q+100000*(d['n']-1)
        V=[]
        for j in range(len(d['corners'])):
            a=d['corners'][str(j)];c,g,r=a['C_Gm_Rm']
            assert a['hard_legal']==(c<=B)
            V.append((c,g+Q,r))
        return B,U,V,LATE_SHA
    d=NATIVE[key]; k=d['k'];I=np.arange(1<<k);B=d['B'];U=d['den']
    V=np.broadcast_to(np.asarray(d['high'][0][1:],dtype='<i8'),(len(I),3)).copy()
    for i,v in enumerate(d['raw_axis_linear_CHR']):V[I>>i&1!=0,:]+=v
    for i,j,_,g,r in d['raw_adjacent_axis_couplings']:
        b=1<<i|1<<j;V[I&b==b,:]+=[0,g,r]
    assert sha(V.tobytes())==d['full_bill_sha']
    return B,U,[tuple(map(int,x)) for x in V],d['full_bill_sha']
def ceil(a,b): return -((-a)//b)
def decimal(a,d=25):
    m=10**d
    if isinstance(a,(F,int)):a=a,a
    def f(x):return ('-'if x<0 else '')+str(abs(x)//m)+'.'+str(abs(x)%m).zfill(d)
    return f((a[0]*m).__floor__()),f((a[1]*m).__ceil__())
def as_box(x):return ((x[0]*S).__floor__(),(x[1]*S).__ceil__())
def fmt(a,d=25):return decimal((F(a[0],S),F(a[1],S)),d)
def sgn(a):
    if a[0]>0:return 1
    if a[1]<0:return -1
    assert a==(0,0),a
    return 0
def add(a,b):return a[0]+b[0],a[1]+b[1]
def sub(a,b):return a[0]-b[1],a[1]-b[0]
def scale(z,a):return (z*a[0],z*a[1]) if z>=0 else (z*a[1],z*a[0])
def total(V):return tuple(map(sum,zip(*V)))
def lnr(p,q):
    if p==q:return F(0),F(0)
    if p<q:
        a,b=lnr(q,p)
        return -b,-a
    z=F(p-q,p+q)
    assert z<F(1,4)
    v=z;s=F(0)
    for i in range(39):
        s+=2*v/(2*i+1);v*=z*z
    return s,s+2*v/(79*(1-z*z))
def delta(a,b,B):
    C,H,r=a;D,X,s=b
    v=F(D-C,B)+F(s-r,M)
    x,y=lnr(X,H)
    return x-v,y-v
def over(a,b,lo,hi):
    u=delta(a,b,lo);v=delta(a,b,hi)
    return min(u[0],v[0]),max(u[1],v[1])
def exmenos(t):
    assert 0<=t<2
    n,d=t.numerator,t.denominator
    l=h=x=y=E
    for i in range(1,70):
        x=x*n//(d*i);y=ceil(y*n,d*i)
        l+=x;h+=y
    h+=ceil(ceil(y*n,70*d)*71*d,71*d-n)
    return F(E,h),F(E,l)
def scr(v,B,U):
    c,x,r=v
    assert c<=B
    lo,hi=exmenos(F(c,B)+F(r,M))
    z=F(100*x,U)
    return lo*z,hi*z
def exact_best(f):
    at=max(range(len(f)),key=lambda i:f[i][0])
    others=[sub(f[at],f[i])for i in range(len(f))if i!=at]
    assert all(t[0]>0 for t in others)
    return at,fmt((min(x[0]for x in others),min(x[1]for x in others)))
def endpoints_rows(k,masks):
    B,U,V,Sha=chart(k)
    E=[V[i]for i in masks]
    return dict(key=k,B=B,U=U,source_bill_sha=Sha,mask_order=masks,bills=E)
def local_trap():
    out=[]
    for k,fit,lo in [
        ('6/dev-wide-mesh-02/15890483739553499579',(7,7),2),
        ('P/dev-chain-braid-01/color-ferry-discard-2',(7,7),2),
        ('H/dev-directed-affinity-02/quorum-head-active-3',(0,127),6),
        ('first__dev-chain-braid-02__late_event_993',(31,31),1)]:
        B,U,V,Sha=chart(k); last=len(V)-1
        assert all(v[0]<=B for v in V)
        f=[as_box(delta(V[0],v,B))for v in V]; bt=exact_best(f)
        assert bt[0]==last
        A=[i for i in range(1,len(V)) if i.bit_count()<=lo]
        assert all(f[i][1]<0 for i in A)
        L=[]
        for q in (17,19):
            P=[20*M*B*h-q*U*(M*c+B*r)for c,h,r in V]
            L.append([i for i,w in enumerate(P) if w==max(P)])
        assert L==[[j]for j in fit]
        C,H,R=V[0]
        agg=[i for i in A if V[i][1]<=H and M*(V[i][0]-C)+B*(V[i][2]-R)>=0 and (V[i][1]<H or M*(V[i][0]-C)+B*(V[i][2]-R)>0)]
        if k.startswith('6/dev-wide'):assert agg==A
        if k.startswith('P/dev-chain'):assert V[-1][0]<C and V[-1][1]>H and V[-1][2]<R
        mixed=None
        if k.startswith('6/dev-wide'):
            v=[V[0][j]+sum(V[i][j]-V[0][j]for i in [1,2,4])for j in range(3)]
            mixed=[V[-1][j]-v[j]for j in range(3)]
            assert mixed==[0,219258,-3757]
        out.append(dict(key=k,last=last,axis_radius_checked=lo,strict_losers=len(A),strict_aggregate_dominated=len(agg),
                    fixed_price_choices=L,log_gain=fmt(f[last]),raw_gain=decimal(sub(scr(V[last],B,U),scr(V[0],B,U))),
                    bill_sha=Sha,true_top_clearance=bt[1],net_target_mixed_C_H_r=mixed))
    return out
def raw_mixed_partition():
    out=[]
    for e,I,wdir in [(993,(13,15,29,31),-1),(994,(2,3,30,31),1)]:
        k='first__dev-chain-braid-02__late_event_'+str(e);B,U,V,sha0=chart(k)
        A=[V[i]for i in I];C,H,R=map(tuple,zip(*A));pay=min(C)
        assert all(x[0]+x[3]==x[1]+x[2]for x in (C,H,R))
        d1,d2=C[1]-C[0],C[2]-C[0]
        assert d1*wdir>0 and d2*wdir>0
        minB=max(C)
        order=(0,2,1,3)
        assert all(over(A[i],A[j],minB,GMAX)[0]>0 for i,j in itertools.combinations(order,2))
        assert all(over(a,V[-1],max(a[0],V[-1][0]),GMAX)[0]>0 for a in V[:-1])
        cross=F(H[0]*H[3],H[1]*H[2])
        assert cross<1
        def val(b):
            s=[scr(x,b,U)for x in A]
            return sub(add(s[0],s[3]),add(s[1],s[2]))
        l,r=minB,GMAX
        assert sgn(val(l))==-wdir and sgn(val(r))==wdir
        while l+1<r:
            m=(l+r)//2
            if sgn(val(m))==wdir:r=m
            else:l=m
        p,q=F(l),F(r)
        for j in range(52):
            m=(p+q)/2
            if sgn(val(m))==wdir:q=m
            else:p=m
        c=LATE[k]['corners']
        assert c[str(I[-1])]['same_trace'][0][0]==e and all(not c[str(i)]['same_trace']for i in I[:-1])
        out.append(dict(key=k,masks=I,bills=A,log_ratio=str(cross),nominal_raw_mixed=decimal(val(B)),
                   true_order=[I[i]for i in reversed(order)],lowest_four_cap=minB,
                   exact_root_enclosure=decimal((p,q),14),last_integer_before=l,first_integer_after=r,
                   endpoint_actual_branch_raw_gain=decimal(sub(scr(V[-1],B,U),scr(V[0],B,U))),old_anchor_receipts=[c[str(i)]['same_trace']for i in (0,31)],
                   whole_32_anchor_unique_when_eligible=True))
    return out
def qual_topology(A,B,h=None):
    k=(len(A)-1).bit_length()
    f=0 if sgn(delta(A[0],A[-1],B))>=0 else len(A)-1
    eligible=lambda i:A[i][0]<=B if h is None else A[i][0]-A[0][0]<=h
    H=[i for i,w in enumerate(A)if eligible(i) and sgn(delta(A[f],w,B))>=0]
    assert H[0]==0 and H[-1]==len(A)-1
    classes={}
    for i in range(k):
        p=tuple(w>>i&1 for w in H);classes[p]=classes.get(p,0)|(1<<i)
    XS=sorted(classes.values())
    def path(ds):
        found={0:None};q=[0]
        for a in q:
            for d in ds:
                b=a^d
                if b in H and b not in found:found[b]=a;q.append(b)
        b=H[-1]
        if b not in found:return None,sorted(found)
        Z=[b]
        while Z[-1]:Z.append(found[Z[-1]])
        return Z[::-1],sorted(found)
    p,s=path([1<<i for i in range(k)]);q,t=path(XS)
    return dict(H=H,classes=XS,primitive_path=p,sync_path=q,sync_reachable=t,floor=f)
def fiber_topology():
    out=[]
    for k,I,J in [
      ('H/dev-chain-braid-01/color-ferry-discard-1',[0,64,128,192],[4,68,132,196]),
      ('6/dev-fee-front-01/9330259598369933578',[0,4,16,20,32,36,48,52],[1,5,17,21,33,37,49,53])]:
        B,U,W,sha0=chart(k);A=[W[i]for i in I];D=[W[i]for i in J]
        rr=lambda V:[tuple(x-y for x,y in zip(v,V[0]))for v in V]
        assert rr(A)==rr(D)
        r=rr(A);X=[A[0][1],D[0][1]]
        h=[B-A[0][0],B-D[0][0]]
        S0=qual_topology(A,B); S1=qual_topology(D,B)
        z=dict(key=k,masks=[I,J],absolute_bills=[A,D],common_relative_bills=r,root_X=X,root_h=h,high_graphs=[S0,S1])
        if len(A)==4:
            assert S0['primitive_path']==[0,1,3] and S1['primitive_path']is None
            assert S0['sync_path']==[0,1,3] and S1['sync_path']==[0,3]
            assert all(w[0]<=B for w in A+D)
            def gain(x,i):return delta((0,x,0),(r[i][0],x+r[i][1],r[i][2]),B)
            left,right=min(X),max(X)
            assert r[1][1]<0 and sgn(gain(left,1))==-1 and sgn(gain(right,1))==1
            for i,s in ((2,-1),(3,1)):
                assert sgn(gain(left,i))==sgn(gain(right,i))==s
            while left+1<right:
                s=(left+right)//2
                if sgn(gain(s,1))>0:right=s
                else:left=s
            l,u=F(left),F(right)
            for _ in range(52):
                m=(l+u)/2
                if sgn(gain(m,1))>0:u=m
                else:l=m
            z.update(quality_root_interval=decimal((l,u),12),integer_first_bridge=right,critical_log_each= [decimal(gain(x,1))for x in X])
        else:
            assert S0['sync_path']==[0,1,7] and S1['sync_path']is None
            s=(5,4,3,7,1,2,6,0)
            gap=min(delta(W[i],W[j],B)[0]for i,j in itertools.combinations(s,2)for W in (A,D))
            assert gap>0
            al,be=r[2][0],r[6][0]
            assert h[0]<al<=h[1]<be and max(r[i][0]for i in (0,1,7))==0
            for W in (A,D):
                assert qual_topology(W,B,0)['sync_path']==[0,1,7]
                assert qual_topology(W,B,al-1)['sync_path']==[0,1,7]
                assert qual_topology(W,B,al)['sync_path']is None
                assert qual_topology(W,B,be-1)['sync_path']is None
                assert qual_topology(W,B,be)['sync_path']==[0,2,6,7]
                assert qual_topology(W,B,10**15)['H']==[0,1,2,6,7]
            z.update(fee_only_dark_headroom_interval_left_closed_right_open=(al,be),uniform_all_pair_log_gap_lower=decimal(gap),whole_arithmetic_order=s[::-1])
        out.append(z)
    return out
def fit(V,B):
    assert all(v[0]<=B for v in V)
    f=[as_box(delta(V[0],v,B))for v in V];z=[]
    for m in range(len(f)):
        I=[1<<i for i in range(m.bit_length())if m>>i&1];n=len(I)
        if n<=2:z.append(f[m]);continue
        z.append(add(total(f[a|b]for a,b in itertools.combinations(I,2)),scale(2-n,total(f[a]for a in I))))
    return f,z
def residual(V,m):
    I=[1<<i for i in range(m.bit_length())if m>>i&1];k=len(I)
    H=lambda t:V[t][1]
    return F(H(m)*math.prod(H(i)**(k-2)for i in I),H(0)**((k-1)*(k-2)//2)*math.prod(H(a|b)for a,b in itertools.combinations(I,2)))
def quad_alias():
    k='H/dev-chain-braid-02/quorum-head-active-1';B,U,V,sha0=chart(k)
    A=(1,128,512,16384);base=47456
    ids=[base|sum(a for j,a in enumerate(A)if i>>j&1)for i in range(16)]
    Q=[V[i]for i in ids];D=[tuple(x-y for x,y in zip(Q[1<<i],Q[0]))for i in range(4)]
    assert D and all(v==tuple(c+sum(D[i][h]for i in range(4)if j>>i&1)for h,c in enumerate(Q[0]))for j,v in enumerate(Q))
    assert not any((1<<a) in A and (1<<b) in A for a,b,_,_,_ in NATIVE[k]['raw_adjacent_axis_couplings'])
    f,z=fit(Q,B);assert f[-1][0]>0 and z[-1][1]<0
    s=residual(Q,15);r=lnr(s.numerator,s.denominator)
    P=F(math.prod(Q[i][1]for i in range(16)if i.bit_count()%2==0),math.prod(Q[i][1]for i in range(16)if i.bit_count()%2==1))
    q=dict(key=k,global_masks=ids,absolute_bills=Q,true_log=fmt(f[-1]),quadratic_log=fmt(z[-1]),fourth_mixed_log=decimal(lnr(P.numerator,P.denominator),31),remainder=decimal(r,30))
    k='H/dev-chain-braid-02/ledger-ferry-active-1';B,U,V,sha0=chart(k)
    f,z=fit(V,B);a,ag=exact_best(f);b,bg=exact_best(z)
    assert (a,b)==(2046,1806) and len(V)==4096
    return dict(modular=q,full=dict(key=k,full_known_mask_count=len(V),low_order_fit_count=79,full_true_winner=a,quadratic_winner=b,
             nearest_true_gap=ag,nearest_quadratic_gap=bg,fitted_gap_2046_over_1806=fmt(sub(z[a],z[b])),
             true_gap_2046_over_1806=fmt(sub(f[a],f[b])),raw_true_gap=decimal(sub(scr(V[a],B,U),scr(V[b],B,U))),
             higher_log_residual_by_mask={i:decimal(lnr(residual(V,i).numerator,residual(V,i).denominator),30)for i in (a,b)}))
def independent_prior():
    k='4/dev-risk-coupled-01/13642743282519047216';B,U,W,sha0=chart(k);A=[W[i]for i in (22,23,30,31)]
    assert all(c<=B for c,h,r in A) and all(a+d==b+c for a,b,c,d in zip(*A))
    log=[delta(A[i],A[j],B)for i,j in ((0,1),(0,2),(1,3),(2,3),(0,3))]
    assert [sgn(x)for x in log]==[1,1,1,-1,1]
    q=F(A[1][1]*A[2][1],A[0][1]*A[3][1])
    return dict(case=k,masks=[22,23,30,31],bills=A,raw_step_gaps=[decimal(sub(scr(A[j],B,U),scr(A[i],B,U)))for i,j in ((0,1),(0,2),(1,3),(2,3))],only_curvature_tax=decimal(lnr(q.numerator,q.denominator)))
def main():
    ioargs()
    results=dict(source_members=dict(ordinary=BILL_SHA,late=LATE_SHA,ordinary_archive=BILL_TAR_SHA,late_archive=LATE_TAR_SHA),
                 scope='Post-revert recheck of archived CHR/geometry receipts, not a replay of lost physical logs. No new words or instances.',
                 local_trap=local_trap(),raw_mixed_budget=raw_mixed_partition(),pairwise_observables= fiber_topology(),
                 quadratic_alias=quad_alias(),independent_composition=independent_prior())
    print(json.dumps(results,ensure_ascii=False,indent=2,sort_keys=True))
if __name__=='__main__':main()
