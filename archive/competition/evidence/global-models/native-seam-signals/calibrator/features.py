"""Input-only, named features of an original CF2291A directed physical adjacency.
No solver result, generator family, seed, test-index label, or ID feature is consumed."""
import os
for name in ('OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','OMP_NUM_THREADS','NUMEXPR_NUM_THREADS'):os.environ[name]='1'
from pathlib import Path
import sys,collections
import numpy as np
H=Path(__file__).resolve().parent;V=H.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
NAMES=('quality','risk','native_tangent','tail_log_rank','head_log_rank','tail_regret','head_regret','balanced_port_logit','smith_join_charge','new_prec_before_tail_charge','new_succ_after_head_charge','smith_rank_distance','smith_direction','start_domain_width','new_left_obligations','new_right_obligations','forced_direction','cheap_clock_distance','mid_clock_distance','reverse_clock_distance','clock_orientation_vote','joint_scarcity_x_affinity')
def topo(pred,suc):
    deg=list(map(len,pred));q=collections.deque(i for i,x in enumerate(deg)if x==0);order=[]
    while q:
        u=q.popleft();order.append(u)
        for v in suc[u]:
            deg[v]-=1
            if deg[v]==0:q.append(v)
    assert len(order)==len(deg);return order
def hall(pred,suc,lo,hi,pri):
    n=len(lo);deg=np.array(list(map(len,pred)));used=np.zeros(n,bool);cnt=np.bincount(hi,minlength=n);word=[]
    for t in range(n):
        bounds=cnt[t:].cumsum();crit=np.where(bounds==np.arange(1,n-t+1))[0]
        if len(crit)==0:raise ValueError('missing time horizon'); 
        good=np.flatnonzero((~used)&(deg==0)&(lo<=t)&(hi<=t+crit[0]))
        if len(good)==0:raise ValueError('Hall clock blocked')
        u=good[np.argmin(pri[good])];used[u]=True;cnt[hi[u]]-=1;word.append(int(u))
        for v in suc[u]:deg[v]-=1
    pos=np.empty(n,np.int32);pos[word]=np.arange(n);return pos
def compute(I):
    n=I.n;idx=np.arange(n);o=np.asarray([x[1]for x in I.jobs],np.int64);p=np.asarray([x[2]for x in I.jobs],np.int64);S=np.asarray(I.S).reshape(n,n).astype(np.float64);R=np.asarray(I.R).reshape(n,n).astype(np.float64);pred=[[]for _ in idx];suc=[[]for _ in idx]
    for u,v in I.D:pred[v].append(u);suc[u].append(v)
    top=topo(pred,suc);lo=np.asarray([l-1 for l,r in I.W],np.int32);hi=np.asarray([r-1 for l,r in I.W],np.int32);AN=[0]*n;DE=[0]*n
    for u in top:
        for v in suc[u]:lo[v]=max(lo[v],lo[u]+1);AN[v]|=AN[u]|(1<<u)
    for u in reversed(top):
        for v in suc[u]:hi[u]=min(hi[u],hi[v]-1);DE[u]|=DE[v]|(1<<v)
    cheap=o/p;sorder=np.argsort(cheap,kind='stable');srank=np.empty(n,np.int32);srank[sorder]=idx
    # Features from three native geometric clocks, not historical parents.
    c1=hall(pred,suc,lo,hi,cheap)
    c2=hall(pred,suc,lo,hi,(lo+hi)/2+0.08*srank)
    c3=n-1-hall(suc,pred,n-1-hi,n-1-lo,-cheap)
    st=np.maximum(lo[:,None],lo[None,:]-1);en=np.minimum(hi[:,None],hi[None,:]-1)
    valid=st<=en;leftnoc=np.zeros((n,n),float);rightnoc=np.zeros((n,n),float);predmat=np.empty((n,n),np.float64);sucmat=np.empty((n,n),np.float64);forced=np.zeros((n,n),float)
    for u in range(n):
        au,du=AN[u],DE[u];bi=1<<u
        for v in range(n):
            av,dv=AN[v],DE[v];bv=1<<v;predmat[u,v]=bool(au&bv);sucmat[u,v]=bool(du&bv)
            if u==v or (au&bv) or (du&av):valid[u,v]=False;continue
            pair=bi|bv;left=((au|av)&~pair).bit_count();right=((du|dv)&~pair).bit_count()
            st[u,v]=max(st[u,v],left);en[u,v]=min(en[u,v],n-2-right)
            leftnoc[u,v]=(av&~(au|pair)).bit_count()/n;rightnoc[u,v]=(du&~(dv|pair)).bit_count()/n
            forced[u,v]=bool(du&bv)
    valid&=st<=en
    # Unconstrained monetary lower bound after contraction. H(o,p)=sum_w min(o_w p,o p_w).
    os=o[sorder];ps=p[sorder];Op=np.r_[0,os.cumsum()];Pp=np.r_[0,ps.cumsum()];ratio=cheap[sorder]
    def Hfun(O,P):
        j=np.searchsorted(ratio,np.asarray(O)/P,side='right')
        return P*Op[j]+O*(Pp[-1]-Pp[j])
    H1=Hfun(o,p);o2=o[:,None]+o[None,:];p2=p[:,None]+p[None,:]
    bilateral=o[:,None]*p[None,:];reg=np.maximum(bilateral-bilateral.T,0)
    dj=Hfun(o2,p2)-H1[:,None]-H1[None,:]+reg
    assert dj.min()>=0
    baseline=I.L*sum(p)+sum(x[1]*x[3]for x in I.jobs)+int(np.sum(Op[:-1]*ps))
    valid&=(baseline+dj<=I.B)
    # Bitset obligation costs, implemented by two independent dense dot products over original integer ranges.
    # left[u,v]: old candidate v prerequisites not already required before u acquire w<u; right is symmetric.
    lcost=(reg.T*(1-predmat))@predmat.T
    rcost=sucmat@(reg*(1-sucmat)).T
    h=n*(S/max(1,I.Q+85000*(n-1))-R/500000.)
    masked=np.where(valid,h,-1e30);outsort=np.argsort(-masked,axis=1,kind='stable');insort=np.argsort(-masked,axis=0,kind='stable')
    ro=np.empty_like(outsort);np.put_along_axis(ro,outsort,np.broadcast_to(idx,(n,n)),axis=1)
    ci=np.empty_like(insort);np.put_along_axis(ci,insort,np.broadcast_to(idx[:,None],(n,n)),axis=0)
    rowmax=masked.max(axis=1);colmax=masked.max(axis=0);rowmax[rowmax<-1e20]=0;colmax[colmax<-1e20]=0
    # Dummy vertex permits open paths including forced-sink/source cases; entropy-scaled assignment is a proxy only.
    m=np.ones((n+1,n+1));m[:n,:n]=np.where(valid,np.exp(np.clip(7*h,-50,50)),0);m[n,n]=0;y=np.ones(n+1)
    for _ in range(12):
        x=1/np.maximum(m@y,1e-30);y=1/np.maximum(m.T@x,1e-30)
    sink=7*h+np.log(x[:n,None])+np.log(y[None,:n])
    lnn=np.log1p(n);ln=lambda v:np.log1p(np.abs(v))/lnn
    ranks=(srank[None,:]-srank[:,None])/n;dif=lambda x:x[None,:]-x[:,None]-1
    vote=((dif(c1)>=0).astype(float)+(dif(c2)>=0).astype(float)+(dif(c3)>=0).astype(float))/3.
    headcount=np.log1p(valid.sum(axis=0))/lnn;tailcount=np.log1p(valid.sum(axis=1))/lnn
    F=[S/100000.,R/1000.,h,np.log1p(ro)/lnn,np.log1p(ci)/lnn,h-rowmax[:,None],h-colmax[None,:],sink/lnn,
       np.log1p(dj.astype(float)*n/I.B),np.log1p(lcost*n/I.B),np.log1p(rcost*n/I.B),np.abs(ranks),ranks,
       np.maximum(0,en-st+1)/n,leftnoc,rightnoc,forced,ln(dif(c1)),ln(dif(c2)),ln(dif(c3)),vote,h*(2-headcount[None,:]-tailcount[:,None])]
    features=np.stack(F,axis=2).astype(np.float32);assert len(F)==len(NAMES) and np.isfinite(features).all()
    return features,valid,h,sink,(c1,c2,c3)
