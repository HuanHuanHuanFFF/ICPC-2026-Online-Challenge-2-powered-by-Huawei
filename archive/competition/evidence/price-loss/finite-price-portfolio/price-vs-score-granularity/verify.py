"""Exact common-granularity test on three frozen menus and the old .85 reading."""
import argparse
import base64
import gzip
import hashlib
import json
import sys
from fractions import Fraction as F
from pathlib import Path

SHA='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
LAMBDA=F(17,20)
Q=F(1,10**4)
D0=F(1,2*10**24)
E=10**85

def get():
    p=argparse.ArgumentParser()
    p.add_argument('--ledger',type=Path,default=Path('bills.json.gz'))
    p.add_argument('--base64-stdin-length',type=int)
    a=p.parse_args()
    b=base64.b64decode(sys.stdin.buffer.read(a.base64_stdin_length))if a.base64_stdin_length else a.ledger.read_bytes()
    assert hashlib.sha256(b).hexdigest()==SHA
    return json.loads(gzip.decompress(b))['graphs']
def ceil(a,b):return -((-a)//b)
def sub(a,b):return a[0]-b[1],a[1]-b[0]
def add(a,b):return a[0]+b[0],a[1]+b[1]
def fmt(x,d=26):
    if isinstance(x,(int,F)):x=(F(x),F(x))
    b=10**d
    def s(k):return ('-'if k<0 else '')+str(abs(k)//b)+'.'+str(abs(k)%b).zfill(d)
    return [s((x[0]*b).__floor__()),s((x[1]*b).__ceil__())]
def ln(a,b):
    if a==b:return F(0),F(0)
    if a<b:
        x,y=ln(b,a)
        return -y,-x
    z=F(a-b,a+b);assert 0<z<F(1,4)
    s=F(0);u=z
    for j in range(39):
        s+=2*u/(2*j+1);u*=z*z
    return s,s+2*u/(79*(1-z*z))
def em(t):
    assert 0<t<2
    n,d=t.numerator,t.denominator
    x=y=l=h=E
    for i in range(1,74):
        x=x*n//(i*d);y=ceil(y*n,i*d)
        l+=x;h+=y
    h+=ceil(ceil(y*n,74*d)*75*d,75*d-n)
    return F(E,h),F(E,l)
def rne(a):
    k=a.__floor__();r=a-k
    return k+int(r>F(1,2)or(r==F(1,2)and k%2!=0))
def regions(a,b):
    # External endpoints are used. This gives exact allowed phase up to ties at endpoints.
    w=(b-a)/Q
    assert 0<w
    if w>=1:return [(F(0),F(1))]
    u=a/Q-F(1,2);u-=u.__floor__()
    v=u+w
    if v<=1:return [(u,v)]
    return [(F(0),v-1),(u,F(1))]
def lengths(A):
    return sum(b-a for a,b in A)
def cross(A,B):
    return sum(max(F(0),min(b,e)-max(a,d))for a,b in A for d,e in B)
def overlaps(A,B):
    return any(min(b,e)>=max(a,d)for a,b in A for d,e in B)
def show_regions(T):
    return [fmt((a,b),21)for a,b in T]
def check(g,w,v):
    U=g['Q']+100000*(g['n']-1);B=g['B']
    R=[]
    for i,(k,d)in enumerate(sorted(g['readings'].items())):
        C,H,r=d['C'],g['Q']+d['g'],d['r']
        assert 0<C<=B and 0<H<=U
        D=F(C,B)+F(r,500000)
        x=F(H,U);m,n=em(D)
        S=(100*x*m,100*x*n)
        stored=F(d['score'])
        assert stored-D0<=S[0]<=S[1]<=stored+D0
        R.append(dict(sha=k,C=C,H=H,r=r,stored_raw=stored,raw_box=S,D=D,
                      P=x-LAMBDA*D,normalized_raw_box=(S[0]/100,S[1]/100)))
    a,b=R[w],R[v]
    assert a['P']>b['P'] and all(b['P']>r['P']for i,r in enumerate(R) if i not in (w,v))
    assert a['raw_box'][0]>b['raw_box'][1] and all(b['raw_box'][0]>r['raw_box'][1]for i,r in enumerate(R)if i not in (w,v))
    pa,pb=a['P'],b['P'];s1,s2=a['normalized_raw_box'],b['normalized_raw_box']
    dP=pa-pb;Fgap=sub(s1,s2)
    dln=ln(a['H'],b['H'])
    tangent=F(a['H']-b['H'],LAMBDA*U)
    eta=(dln[0]-tangent,dln[1]-tangent)
    dlog=add((dP/LAMBDA,dP/LAMBDA),eta)
    assert dlog[0]>0
    A=regions(pb,pa)
    S_outer=regions(s2[0],s1[1])
    S_inner=regions(s2[1],s1[0])
    # An exact common display without phase adjustment, both top-vs-second pairs.
    m0=rne(s1[0]/Q);m1=rne(s2[0]/Q)
    assert m0==rne(s1[1]/Q) and m1==rne(s2[1]/Q)
    return dict(graph=g['name'],n=g['n'],B=B,Q=g['Q'],U=U,all_old_rows=len(R),common_exact_first_second=(w,v),
                word_SHAs=(a['sha'],b['sha']),native_first_second_bills=[(r['C'],r['H'],r['r'])for r in (a,b)],
                proved_24digit_raw_score_cells_correct=True,raw_stored=[str(a['stored_raw']),str(b['stored_raw'])],
                exact_quote_margin=str(dP),quote_margin=fmt(dP),true_normalized_gap=fmt(Fgap),
                exact_true_raw_margin=fmt(sub(a['raw_box'],b['raw_box'])),true_log_gap=fmt(dlog),
                exact_tangent_term_qgap_over_lambda=fmt(dP/LAMBDA),
                curvature_discrepancy=fmt(eta),zero_phase_quote_cells=(rne(pa/Q),rne(pb/Q)),
                zero_phase_true_cells=(m0,m1),quote_split_phases=show_regions(A),true_split_phases_outer=show_regions(S_outer),
                fraction_of_quote_split_phases=fmt(lengths(A)),
                true_split_phase_fraction=fmt((lengths(S_inner),lengths(S_outer))),
                common_split_phase_fraction=fmt((cross(A,S_inner),cross(A,S_outer))),
                no_common_phase_even_with_boundary_ties=not overlaps(A,S_outer))

def main():
    g=get(); S=check(g['bench2-sparse'],2,13);D=check(g['bench2-dense'],16,9)
    F0=check(g['bench0-tight'],147,291)
    assert F(S['exact_quote_margin'])>67*F(D['exact_quote_margin'])
    assert F(S['true_normalized_gap'][1])<F(D['true_normalized_gap'][0])
    assert S['zero_phase_quote_cells'][0]!=S['zero_phase_quote_cells'][1] and S['zero_phase_true_cells'][0]==S['zero_phase_true_cells'][1]
    assert D['zero_phase_quote_cells'][0]==D['zero_phase_quote_cells'][1] and D['zero_phase_true_cells'][0]!=D['zero_phase_true_cells'][1]
    assert F0['no_common_phase_even_with_boundary_ties']
    print(json.dumps(dict(source_sha=SHA,frozen_lambda=str(LAMBDA),hypothetical_common_normalized_display_tick=str(Q),
                         opposite_margin_and_zero_phase_results=(S,D),exact_same_menu_phase_obstruction=F0,
                         scope='Only old positive-budget menus at original Q,B; displayed granularity and phase are readout sensitivity, not official logs.'),indent=2,sort_keys=True))
if __name__=='__main__':main()
