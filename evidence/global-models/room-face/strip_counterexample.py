#!/usr/bin/env python3
"""Native unanchored strip: one fractional cycle, two whole paths, bad support rounding."""
import argparse,gzip,json
from dataclasses import replace
from fractions import Fraction as F
from math import exp
from pathlib import Path
from recovered_invoice import Case,sha
def main():
    p=argparse.ArgumentParser();p.add_argument('--emit',type=Path);a=p.parse_args()
    m=250;n=2*m;q=125;h=100000;s=100000;delta=1
    # Every room has two possible real words. A goes expensive, B cheap. All
    # corresponding endpoint labels are linked by high seams iff flavor agrees.
    tasks=[(0,delta*(1-j%2),1,1)for j in range(n)]
    S=[[0]*n for _ in range(n)]
    R=tuple(tuple([0]*n)for _ in range(n))
    W=tuple((2*(u//2),2*(u//2)+1)for u in range(n))
    for i in range(m):
        A=2*i;B=A+1
        S[A][B]=h
        if i+1<m:
            S[B][A+2]=s
            S[A][B+2]=s
    def word(tape):
        return tuple(2*i+u for i,b in enumerate(tape)for u in ((0,1)if b else(1,0)))
    c=Case(n,200000,10**15,tuple(tasks),tuple(map(tuple,S)),R,(),W)
    v0=c.score(word([0]*m));vm=c.score(word([1]*m))
    assert v0['C']+m*delta==vm['C']
    c=replace(c,B=v0['C']+q*delta)
    x,y=v0['H']+q*h,c.B
    assert F(h,x*delta)>F(1,c.B) # on the exact segment, score rises until the hard cap
    nu=F(h,x*delta)-F(1,c.B)
    best=(0,None)
    def points(H,C):return 100*H/(c.Q+100000*(n-1))*exp(-C/c.B)
    for k in range(m+1):
        w=word([1]*k+[0]*(m-k));v=c.score(w)
        drop=s*int(0<k<m)
        assert v['geometric'] and v['valid']==(k<=q)
        assert v['H']==v0['H']+k*h-drop and v['C']==v0['C']+k*delta and v['R']==0
        # Any flavor word with k internal expensive tasks cannot use fewer than
        # this number of mismatched seams. The chosen monotone tape realizes it.
        if v['points']>best[0]:best=v['points'],k
    assert best[1]==q
    z=c.score(word([1]*q+[0]*(m-q)))
    low=c.score(word([0]*m));bad=c.score(word([1]*m))
    assert low['valid'] and bad['geometric'] and not bad['valid']
    # Both homogeneous paths score equally under the exact linear shadow price.
    # Reduced cost of each mismatched seam=s/x. Every path on that dual face
    # uses no mismatched seam, so support decomposition into two paths is forced.
    assert F(v0['H'],x)-(F(1,c.B)+nu)*v0['C']==F(vm['H'],x)-(F(1,c.B)+nu)*vm['C']
    Q=points(x,y)
    v=2*m+2;e=2*(m+1);cycles=e-v+1
    assert cycles==1 and all(t1!=t2 for t1,t2 in zip(word([0]*m),word([1]*m)))
    nm='native-500-unanchored-strip'
    result=dict(n=n,rooms=m,input_sha=sha(c.to_bytes()),native_mode_count=str(2**m),cost_delta=delta,B=c.B,dual_nu=str(nu),
                holes='any nonhomogeneous word loses at least one cross-room seam',
                support_edges=e,support_vertices=v,undirected_cycle_rank=cycles,all_B=low,all_A_geometric_only=bad,
                continuous_H=x,continuous_upper=Q,whole_best=z,whole_best_k=q,
                support_loss_to_native_opt=z['points']-low['points'],integrality_gap=Q-z['points'],
                all_B_word=[u+1 for u in word([0]*m)],all_A_word=[u+1 for u in word([1]*m)],
                best_unconstrained_geometry_word=[u+1 for u in word([1]*q+[0]*(m-q))])
    print(json.dumps({k:v for k,v in result.items()if not k.endswith('_word')},indent=2))
    if a.emit:
        (a.emit/(nm+'.in.gz')).write_bytes(gzip.compress(c.to_bytes(),mtime=0))
        (a.emit/(nm+'.json')).write_text(json.dumps(result,indent=2)+'\n')
if __name__=='__main__':main()
