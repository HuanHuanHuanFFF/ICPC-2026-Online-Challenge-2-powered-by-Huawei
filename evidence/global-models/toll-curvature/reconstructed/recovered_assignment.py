#!/usr/bin/env python3
"""Restore an exact original-format affine cap checker and forced-assignment marginal. No solver timing."""
from recovered_invoice import Case,Invoice,inp_misorder,sha
from itertools import permutations
from fractions import Fraction
from decimal import Decimal,localcontext
import json,numpy as np
from scipy.optimize import linear_sum_assignment
SCALE=10**9
def prepare(c,mode,H):
    B=c.B;n=c.n;d=Invoice(c)
    W=np.zeros((n+1,n+1),dtype=np.int64);ok=np.zeros_like(W,dtype=bool)
    if mode=='fixed':q={(u,v):0 for u in range(n)for v in range(n)if d.allow[u]>>v&1};Z=1
    else:q,Z=d.quotes(mode=='active')
    assert H>=1
    for (u,v),g in q.items():
        ok[u,v]=True
        z=(c.S[u][v]*SCALE+H-1)//H-c.R[u][v]*SCALE//500000-g*SCALE//(Z*B)
        assert abs(z)<10**14;W[u,v]=z
    for u in range(n):ok[n,u]=d.l[u]==0 and not d.pred[u];ok[u,n]=d.r[u]==n-1 and not d.suc[u]
    return d,W,ok
def dual(W,ok):
    n=len(W);ix,match=linear_sum_assignment(np.where(ok,W,-10**16),maximize=True)
    assert np.array_equal(ix,np.arange(n)) and ok[ix,match].all()
    correct=W[ix,match];order=np.argsort(match)
    # Every potential feasible for these column difference constraints proves a row/col bound.
    a=np.where(ok,W-correct[:,None],-10**17)[order]
    b=np.zeros(n,dtype=np.int64)
    for _ in range(n):
        r=np.maximum(b,np.max(b[:,None]+a,axis=0))
        if np.array_equal(r,b):break
        b=r
    u=np.max(np.where(ok,W-b[None,:],-10**17),axis=1)
    assert np.all((u[:,None]+b[None,:]>=W)[ok])
    max_assignment=int(np.sum(u)+np.sum(b))
    assert max_assignment==int(correct.sum())
    W0=u[:,None]+b[None,:]-W
    # This exact-on-representable-integers check covers all small recreated arms; abort on excessive range.
    assert n*np.max(W0[ok])<2**51
    D=np.where(ok,W0,np.inf)[order]
    np.fill_diagonal(D,0)
    for v in range(n):np.minimum(D,D[:,[v]]+D[[v],:],out=D)
    G=np.where(ok,W0+D[:,match].T,np.inf)
    return dict(u=u.tolist(),v=b.tolist(),value=max_assignment),G
def bound(c,mode,H,cert=None):
    d,W,ok=prepare(c,mode,H)
    if cert is None:cert,G=dual(W,ok)
    else:G=None
    u=np.asarray(cert['u'],dtype=np.int64);v=np.asarray(cert['v'],dtype=np.int64)
    assert len(u)==len(v)==c.n+1 and np.all((u[:,None]+v[None,:]>=W)[ok])
    total=int(u.sum()+v.sum());assert total==cert['value']
    q=Fraction(c.Q,H)-1-Fraction(d.Cf,c.B)+Fraction(total,SCALE)
    norm=c.Q+100000*(c.n-1);assert norm>0
    with localcontext()as ctx:
        ctx.prec=65
        cap=Decimal(100)*H/norm*(Decimal(q.numerator)/q.denominator).exp()
    return dict(mode=mode,H_a=H,Q=c.Q,C_F=d.Cf,rational_exponent=[q.numerator,q.denominator],
                rounded_dual=cert,display_upper=str(cap)),G
def audit():
    c=inp_misorder();n=c.n
    raw=[c.score(w)for w in permutations(range(n))]
    true=max(v['points']for v in raw)
    allr={}
    for mode in ('fixed','ports','active'):
        cap,d=bound(c,mode,400000)
        again,_=bound(c,mode,400000,cap['rounded_dual']);assert cap==again and float(cap['display_upper'])>=true
        _,W,ok=prepare(c,mode,400000)
        z=[(sum(int(W[i,p[i]])for i in range(n+1)),p)for p in permutations(range(n+1))if all(ok[i,p[i]]for i in range(n+1))]
        ans=[]
        top=max(t for t,p in z)
        for u in range(n+1):
            for v in range(n+1):
                possible=[t for t,p in z if p[u]==v]
                if possible:
                    assert d[u,v]==top-max(possible);ans.append([u,v,int(d[u,v])])
                else:assert np.isinf(d[u,v])
        allr[mode]=dict(cert=cap,exact_supported_marginals=ans,all_indicator_assignments=len(z),true=true)
    return dict(recovery_verification=True,case_sha=sha(c.to_bytes()),native_words=len(raw),models=allr)
if __name__=='__main__':print(json.dumps(audit(),indent=2))
