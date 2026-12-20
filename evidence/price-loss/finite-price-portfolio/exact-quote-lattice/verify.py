"""Identify what exact quote categories omit on the fixed archived 130-menu boxes."""
import argparse
import base64
import collections
import gzip
import hashlib
import itertools
import json
import math
import sys
from fractions import Fraction as F
from pathlib import Path

SHA='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
M=500000
def ceil(a,b):return -((-a)//b)
def inputs():
    p=argparse.ArgumentParser()
    p.add_argument('--ledger',type=Path,default=Path('bills.json.gz'))
    p.add_argument('--base64-stdin-length',type=int)
    d=p.parse_args()
    blob=base64.b64decode(sys.stdin.buffer.read(d.base64_stdin_length))if d.base64_stdin_length else d.ledger.read_bytes()
    assert hashlib.sha256(blob).hexdigest()==SHA
    r=json.loads(gzip.decompress(blob))['graphs']
    assert len(r)==130 and sum(len(d['readings'])for d in r.values())==18187
    return r
def info(g):
    n=g['n'];B=g['B'];Q=g['Q'];U=Q+100000*(n-1)
    s=math.gcd(M,B)
    P,R=M//s,B//s
    doc=[(sha,v['C'],Q+v['g'],v['r'])for sha,v in sorted(g['readings'].items())]
    assert all(0<=c<=B and Q<=h<=U and 0<=r<=1000*(n-1)for _,c,h,r in doc)
    v=lambda p:[w[p]for w in doc]
    ranges=[(min(v(p)),max(v(p)))for p in (1,2,3)]
    L=math.lcm(B,M)
    assert L==B*P==M*R
    bounds=(min(P*c+R*r for _,c,h,r in doc),max(P*c+R*r for _,c,h,r in doc))
    return dict(name=g['name'],n=n,B=B,base_Q=Q,U=U,P=P,R=R,L=L,rows=doc,
                C_range=ranges[0],X_range=ranges[1],r_range=ranges[2],N_range=bounds,displayed_scores={sha:v['score']for sha,v in g['readings'].items()})
def span(T):return T[1]-T[0]
def least_aggregate_gap(P,R,s,t,Cspan,Xspan,rspan,Nspan):
    """Return inclusive box compatibility of a *difference*, not an arrangement."""
    max_k=min(Xspan//s,Nspan//t)
    if not max_k:return None,0
    inv=pow(R,-1,P)if P>1 else 0
    for k in range(1,max_k+1):
        e=t*k
        low=max(-rspan,ceil(e-P*Cspan,R))
        high=min(rspan,(e+P*Cspan)//R)
        if low>high:continue
        a=(e*inv)%P
        rr=a+ceil(low-a,P)*P
        if rr<=high:
            cc=(e-R*rr)//P
            assert abs(cc)<=Cspan and (P*cc+R*rr)==e
            return dict(k=k,delta_X=s*k,delta_C=cc,delta_r=rr,delta_N=e),max_k
    return None,max_k
def classify(f,a,b):
    P,R,L,U=f['P'],f['R'],f['L'],f['U']
    D=math.gcd(b*L,a*U)
    sx=a*U//D;Sn=b*L//D
    sc0=f['B'];rx0=1000*(f['n']-1);gx0=U-f['base_Q']
    maxN0=P*sc0+R*rx0
    Xspan=span(f['X_range']);Cspan=span(f['C_range']);rspan=span(f['r_range']);Nspan=span(f['N_range'])
    w,try_count=least_aggregate_gap(P,R,sx,Sn,Cspan,Xspan,rspan,Nspan)
    c,_=least_aggregate_gap(P,R,sx,Sn,0,Xspan,rspan,Nspan)
    r,_=least_aggregate_gap(P,R,sx,Sn,Cspan,Xspan,0,Nspan)
    at_known_r=math.gcd(b*f['B'],a*U)
    at_known_C=math.gcd(b*M,a*U)
    r_steps=(a*U//at_known_r,(b*f['B'])//at_known_r)
    c_steps=(a*U//at_known_C,(b*M)//at_known_C)
    r_spans=(r_steps[0]>Xspan or r_steps[1]>Cspan)
    c_spans=(c_steps[0]>Xspan or c_steps[1]>rspan)
    assert r_spans==(r is None) and c_spans==(c is None)
    return dict(quality_step=sx,summed_penalty_numerator_step=Sn,
                given_r_metadata_only=(r_steps[0]>gx0 or r_steps[1]>sc0),given_C_metadata_only=(c_steps[0]>gx0 or c_steps[1]>rx0),
                given_r_only_XC_spans=r_spans,given_C_only_Xr_spans=c_spans,
                score_metadata_only=bool(sx>gx0 or Sn>maxN0),
                score_HN_marginals_only=bool(sx>Xspan or Sn>Nspan),
                score_full_box=w is None,score_given_C_box=c is None,score_given_r_box=r is None,
                integer_difference_in_marginal_box=w,box_k_max=try_count,
                all_C_r_after_HN_span_unique=bool(Cspan<R or rspan<P))
def fee_fibres(f):
    lo,hi=f['C_range'];l,h=f['r_range'];R=f['R'];P=f['P']
    d=[]
    for j,(sha,c,x,r) in enumerate(f['rows']):
        positive=min((hi-c)//R,(r-l)//P)
        negative=min((c-lo)//R,(h-r)//P)
        if positive+negative:
            d.append((j,positive,negative))
    return dict(graph=f['name'],fee_span=int(hi-lo),risk_span=int(h-l),one_fee_lattice_step=R,one_risk_lattice_step=P,
                base_old_rows=len(f['rows']),rows_compatible_with_a_different_fee_split_in_aggregate_box=len(d),
                maximum_number_of_fee_risk_splits_for_one_of_the_old_rows=1+max((u+v for _,u,v in d),default=0),
                earlier_exact_quote_collision_claim_unchanged='Box alternatives are integer totals only, not new or stored words.')
def observed_exact_price_alias(f):
    a,b=[f['rows'][i]for i in (422,326)]
    U=f['U'];B=f['B']
    price=lambda w:F(w[2],U)
    rent=lambda w:F(w[1],B)+F(w[3],M)
    crossing=(price(a)-price(b))/(rent(a)-rent(b))
    assert F(17,20)<crossing<F(19,20)
    k=price(a)-crossing*rent(a)
    assert k==price(b)-crossing*rent(b)
    score_gap=F(f['displayed_scores'][a[0]])-F(f['displayed_scores'][b[0]])
    N1,N2=[f['P']*w[1]+f['R']*w[3] for w in (a,b)]
    z=classify(f,crossing.numerator,crossing.denominator)
    assert abs(a[2]-b[2])%z['quality_step']==0 and abs(N1-N2)%z['summed_penalty_numerator_step']==0
    return dict(graph=f['name'],fixed_archived_indices=(422,326),quality_delta=a[2]-b[2],
                exact_retrospective_quote=str(crossing),exact_common_affine_reading=str(k),
                quality_step_at_that_quote=z['quality_step'],stored_raw_24digit_score_gap=str(score_gap))
def main():
    D=inputs()
    allF={n:info(g)for n,g in D.items()}
    rows={}
    for lam in ('17/20','19/20'):
        a,b=map(int,lam.split('/'))
        Z={k:classify(f,a,b)for k,f in allF.items()}
        fields=['score_metadata_only','score_HN_marginals_only','score_full_box','score_given_C_box','score_given_r_box','all_C_r_after_HN_span_unique','given_r_metadata_only','given_C_metadata_only','given_r_only_XC_spans','given_C_only_Xr_spans']
        n={x:sum(f[x]for f in Z.values())for x in fields}
        assert n['score_full_box']==125 and n['score_given_C_box']==125 and n['score_given_r_box']==130 and n['all_C_r_after_HN_span_unique']==128
        assert (n['score_metadata_only'],n['score_HN_marginals_only'])==((104,123)if a==17 else(103,124))

        assert (n['given_r_metadata_only'],n['given_C_metadata_only'])==((111,110)if a==17 else(112,110))
        assert n['given_r_only_XC_spans']==130 and n['given_C_only_Xr_spans']==125
        R=[k for k,w in Z.items()if not w['score_full_box']]
        assert R==[k for k,w in Z.items()if not w['score_given_C_box']]
        assert all(Z[k]['integer_difference_in_marginal_box']['delta_C']==0 for k in R)
        rows[lam]=dict(counts=n,certificate_residuals={k:Z[k]for k in R},
                       chain_braid_02_fixed_example=Z['dev-chain-braid-02'])
    ff=[fee_fibres(allF[k])for k in ('bench1-sparse','bench2-dense')]
    assert [q['rows_compatible_with_a_different_fee_split_in_aggregate_box']for q in ff]==[120,5]
    print(json.dumps(dict(source_sha=SHA,menus=rows,exact_native_quote_alias=observed_exact_price_alias(allF['bench0-dense']),
                          two_score_known_fee_split_box_exceptions=ff,
                          scope='Arithmetic spans of old audited legal ledgers. A possible lattice difference or fee split is only a measurement-box alternative, never a new permutation.'),
                    indent=2,sort_keys=True))
if __name__=='__main__':main()
