"""Single fixed-face sufficient-condition check; no new candidates or solver."""
from verify import ioargs,chart,lnr,decimal,sgn,NATIVE
from fractions import Fraction as F
from itertools import combinations
from math import prod
import json

A,B=F(17,20),F(19,20)
D=B-A

def even(a):
    v=a.__floor__()
    r=a-v
    return v+int(r>F(1,2)or(r==F(1,2)and v%2==1))

def projected(v,n,U,bb):
    fee,X,r=v
    x=F(X,U)
    P=F(fee,bb)+F(r,500000)
    N=10**n
    cells=tuple(even((x-t*P)*N)for t in (A,B))
    c,d=map(lambda j:F(j,N),cells)
    mid=(B*c-A*d)/D
    u=F(1,2*N)
    rad=(A+B)*u/D
    ints=((U*(mid-rad)).__ceil__(),(U*(mid+rad)).__floor__())
    assert ints[0]<=X<=ints[1]
    return ints,cells,((c-u,c+u),(d-u,d+u))

def restore_all(low):
    H=low[0]
    a={j:low[j]-H for j in (1,2,4,8)}
    b={i|j:low[i|j]-low[i]-low[j]+H for i,j in combinations(a,2)}
    return [H+sum(x for s,x in a.items() if v&s==s)+sum(x for s,x in b.items() if v&s==s)for v in range(16)]

def check():
    key='H/dev-chain-braid-02/quorum-head-active-1'
    bb,U,V,h=chart(key)
    base=47456
    axes=(1,128,512,16384)
    ids=[base|sum(j for i,j in enumerate(axes)if m>>i&1)for m in range(16)]
    A0=[V[i]for i in ids]
    assert all(v[0]<=bb for v in A0)
    assert not any((1<<i) in axes and (1<<j)in axes for i,j,_,_,_ in NATIVE[key]['raw_adjacent_axis_couplings'])
    observed_degree2=[i for i in range(16)if i.bit_count()<=2]
    I={i:projected(A0[i],9,U,bb)[0]for i in observed_degree2}
    assert all(a==b for a,b in I.values())
    J=restore_all({j:x[0]for j,x in I.items()})
    assert J==[x[1]for x in A0]
    ratio=F(prod(h for i,h in enumerate(J)if i.bit_count()%2==0),prod(h for i,h in enumerate(J)if i.bit_count()%2==1))
    ln=lnr(ratio.numerator,ratio.denominator)
    assert sgn(ln)==1
    Is={d:projected(A0[7],d,U,bb)[0]for d in (9,10)}
    assert Is[9][0]+1==Is[9][1] and Is[10][0]==Is[10][1] and Is[10][0]==J[7]
    sign_witness={}
    for p in (5,6):
        y=projected(A0[0],p,U,bb)[0]
        R=[]
        for j in (1,2,4,8):
            a,b=projected(A0[j],p,U,bb)[0]
            R.append((a-y[1],b-y[0]))
        sign_witness[p]=R
    R=sign_witness[6]
    assert all(a[1]<0 for a in (R[0],R[1],R[3]))and R[2][0]>0
    positive_H_lower=projected(A0[0],6,U,bb)[0][0]+sum(min(a,0)for a,b in R)
    assert positive_H_lower>0
    assert sign_witness[5][3][0]<0<sign_witness[5][3][1]
    # A bound on possible aggregate tariffs at one known quality and risk, not a schedule constructor.
    C,H,r=A0[0];I0,cc,Q=projected(A0[0],9,U,bb)
    x=F(H,U)
    bounds=(max((x-Q[i][1])/t for i,t in enumerate((A,B))),min((x-Q[i][0])/t for i,t in enumerate((A,B))))
    CV=tuple(bb*(p-F(r,500000))for p in bounds)
    inside=max(0, CV[0].__floor__()+1),min(bb,CV[1].__ceil__()-1)
    assert inside[0]<=C<=inside[1] and inside[0]<inside[1]
    return dict(case=key,bill_sha=h,native_B=bb,native_U=U,global_mask_map=ids,
                nine_decimal_input_low_masks=observed_degree2,
                true_X_reconstructed_from_only_eleven_lower_order_price_pairs=J,
                actual_higher_corner_global_mask=ids[7],actual_higher_corner_nine_place_quote_single_row_projection=Is[9],
                actual_higher_corner_ten_place_quote_single_row_projection=Is[10],
                exact_fourth_log_ratio=str(ratio),exact_fourth_log_contrast=decimal(ln,36),
                conservative_modular_sign_from_only_five_quote_pairs=dict(known_physical_quality_additive=True,
                  increment_projection_intervals_by_digit_count=sign_witness,
                  conservative_positive_floor_for_all_quality_continuous_faces_at_six_digits=positive_H_lower),
                root_quote_nine_place_number_of_integer_C_aggregate_values_strictly_inside_cells_at_actual_known_X_and_r=inside[1]-inside[0]+1,
                scope='Exact ordinal and curvature observations from one archived physical face. Unknown aggregate fees refer only to compatible integer readings, not candidate arrangements.')
if __name__=='__main__':
    ioargs()
    print(json.dumps(check(),indent=2,sort_keys=True))
