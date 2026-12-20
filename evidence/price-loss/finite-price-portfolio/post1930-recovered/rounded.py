
from verify import ioargs,chart,scr,lnr,decimal,sgn,delta
from fractions import Fraction as F
from math import prod
from itertools import combinations
import json

def rnd(x,n):
    w=x*n
    q=w.__floor__();r=w-q
    return q+int(r>F(1,2) or (r==F(1,2)and q%2==1))
def interval(v,n):
    a,b=map(lambda x:rnd(x,n),v)
    assert a==b
    return F(2*a-1,2*n),F(2*a+1,2*n),F(a,n)
def ex(H,d):
    n=10**d
    a=[interval(v,n)for v in H]
    p=[z for j,z in enumerate(a)if j.bit_count()%2==0]
    q=[z for j,z in enumerate(a)if j.bit_count()%2==1]
    L=prod(t[0]for t in p)/prod(t[1]for t in q);U=prod(t[1]for t in p)/prod(t[0]for t in q)
    Q=prod(t[2]for t in p)/prod(t[2]for t in q)
    pred=lnr(Q.numerator,Q.denominator)
    x,y=lnr(L.numerator,L.denominator)[0],lnr(U.numerator,U.denominator)[1]
    order_by_center=sorted(range(16),key=lambda i:a[i][2])
    return dict(decimal_places=d,interval_sign='positive'if L>1 else 'negative'if U<1 else 'not_certified_from_display_box',
                contrast_of_rounded_centers=decimal(pred,23), outer_log_contrast=decimal((x,y),23),
                all_120_pair_orders_certifiable=all(a[i][1]<a[j][0]for i,j in combinations(order_by_center,2)),
                can_take_relaxed_positive_negative_score_vectors=L<1<U)

def run():
    k='H/dev-chain-braid-02/quorum-head-active-1'
    B,U,V,h=chart(k)
    b=47456;A=(1,128,512,16384)
    ids=[b|sum(x for a,x in enumerate(A)if j>>a&1)for j in range(16)]
    v=[V[i]for i in ids]
    D=F(prod(t[1]for j,t in enumerate(v)if j.bit_count()%2==0),prod(t[1]for j,t in enumerate(v)if j.bit_count()%2==1))
    assert D>1
    H=[scr(r,B,U)for r in v]
    box=[ex(H,d)for d in range(0,13)]
    assert box[9]['all_120_pair_orders_certifiable'] and box[10]['all_120_pair_orders_certifiable']
    assert all(z['interval_sign']=='not_certified_from_display_box'for z in box[:11])
    assert box[11]['interval_sign']=='positive'
    return dict(case=k,known_mask_ids=ids,input_score_scope='hypothetical nearest-even displays of fixed native raw scores, no native reconstruction assumed from the rounded box',exact_fourth_log_interaction=decimal(lnr(D.numerator,D.denominator),35),observations=box)

if __name__=='__main__':
    ioargs()
    print(json.dumps(run(),sort_keys=True,indent=2))
