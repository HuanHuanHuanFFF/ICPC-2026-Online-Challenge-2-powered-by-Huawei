"""Read the single post-reset identifiability witness, not a search."""
from verify import ioargs, LATE, chart, lnr, decimal, delta, sgn
from fractions import Fraction as F
from itertools import combinations
from math import prod
import json

def pair(V,a,b):
    return tuple(V[a|b][j]-V[a][j]-V[b][j]+V[0][j] for j in range(3))
def single(V,a):
    return tuple(V[a][j]-V[0][j] for j in range(3))
def triple(V):
    return tuple(sum((-1)**(3-i.bit_count())*v[j] for i,v in enumerate(V)) for j in range(3))
def gm(H):
    r=F(prod(q for i,q in enumerate(H) if i.bit_count()%2),
        prod(q for i,q in enumerate(H) if i.bit_count()%2==0))
    return r,lnr(r.numerator,r.denominator)
def native_reconstruction(V,B):
    # Algebraic uniqueness from zero/singles/pairs is exercised on the existing final corner.
    A=[]
    H0=V[0][1]
    P0=F(V[0][0],B)+F(V[0][2],500000)
    for C,H,r in V:
        A.append((F(H,H0),F(C,B)+F(r,500000)-P0))
    for h in range(2):
        p=sum(A[i][h] for i in (3,5,6))-sum(A[i][h]for i in (1,2,4))+A[0][h]
        assert p==A[7][h]
    return [(str(q),str(p))for q,p in A]
def check():
    k='first__dev-chain-braid-02__late_event_993';B,U,V,hs=chart(k)
    ind=(list(range(8)),list(range(16,24)))
    A,D=[[V[i]for i in w] for w in ind]
    assert all(w[0]<=B for w in A+D)
    for W in (A,D):assert triple(W)==(0,0,0)
    pm=[pair(A,a,b)for a,b in combinations((1,2,4),2)]
    assert pm==[pair(D,a,b)for a,b in combinations((1,2,4),2)]
    o=[6,5,4,2,7,3,1,0]
    l=[delta(W[a],W[b],B)[0]for a,b in combinations(o,2)for W in (A,D)]
    assert min(l)>0
    ms=[gm([x[1]for x in W])for W in (A,D)]
    assert [sgn(t[1])for t in ms]==[1,-1]
    sA=[single(A,a)for a in (1,2,4)];sD=[single(D,a)for a in (1,2,4)]
    ds=[tuple(b-a for a,b in zip(x,y))for x,y in zip(sA,sD)]
    H0=A[0][1];H1=D[0][1]
    p0=gm([v[1]+H1-H0 for v in A])
    p1=gm([v[1]+H0-H1 for v in D])
    assert [sgn(t[1])for t in (p0,p1)]==[1,-1]
    R=LATE[k]['corners']
    return dict(chart=k,original_input_sha=LATE[k]['input_sha'],frozen_bill_source_sha=hs,B=B,n=LATE[k]['n'],
                old_opposite_anchors_receipts=[R[str(i)]['same_trace'] for i in (0,31)],
                observed_face_mask_ids=ind,corners_C_X_r=[A,D],pairwise_mixed_C_X_r=pm,
                same_true_order_best_first=o[::-1],all_28_pairwise_order_gap_lower_bound=decimal(min(l)),
                triple_differences_C_X_r=[[0,0,0],[0,0,0]],each_context_triple_log_bounds=[decimal(r[1],30)for r in ms],
                exact_triple_exp_log_ratios=[str(r[0])for r in ms],
                context_quality_anchors_milli=[H0,H1],old_context_to_new_singleton_primitive_delta=ds,
                anchor_only_substitution_log_contrast=decimal(p0[1],28),
                singleton_only_substitution_log_contrast=decimal(p1[1],28),
                actual_relative_quality_and_penalty_reconstructed_at_full_open=[native_reconstruction(W,B)[-1]for W in (A,D)],
                scope='Old late static faces; only original masks 0 and 31 carry true logged endpoint provenance, not a claimed route through these sixteen corners.')

if __name__=='__main__':
    ioargs()
    print(json.dumps(check(),sort_keys=True,indent=2))
