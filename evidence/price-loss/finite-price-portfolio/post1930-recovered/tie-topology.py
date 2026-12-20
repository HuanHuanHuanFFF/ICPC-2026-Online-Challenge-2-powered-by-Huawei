"""Audit equal displayed raw scores on three already seen fixed charts."""
from verify import chart, ioargs, LATE, NATIVE, decimal, delta, scr, sgn, sub
from fractions import Fraction as F
import json

def rnd(x,d):
    v=x*10**d
    j=v.__floor__()
    dy=v-j
    return j+int(dy>F(1,2) or(dy==F(1,2)and j%2!=0))
def display(V,B,U,d):
    cells={}
    Bx={}
    for i,v in enumerate(V):
        if v[0]>B:continue
        a=scr(v,B,U)
        l,h=map(lambda p:rnd(p,d),a)
        assert l==h
        cells[i]=l;Bx[i]=a
    return cells,Bx
def cls(H):
    N=max(H).bit_length();D={}
    for i in range(N):
        q=tuple(a>>i&1 for a in H)
        D[q]=D.get(q,0)|(1<<i)
    return tuple(sorted(D.values()))
def topo(H):
    H=tuple(sorted(H));N=H[-1]
    O=cls(H)
    def memo(start,order,sigma):
        R={i:0 for i in H};R[start]=1
        for x in order:
            for h in O:
                y=x^h
                if y in R and (sigma>0 and y>x or sigma<0 and y<x):
                    R[y]+=R[x]
        return R
    r=memo(0,H,1);t=memo(N,H[::-1],-1)
    p=r[N]
    seen={0};queue=[0]
    for x in queue:
        for h in O:
            y=x^h
            if y in H and y not in seen:
                seen.add(y);queue.append(y)
    return dict(H=H,H_classes=O,parent_reachable_allowing_retract=N in seen,
                monotone_parent_path_count=p,
                monotone_inner_mandatory=[i for i in H[1:-1]if p>0 and r[i]*t[i]==p],
                origin_component=sorted(seen))
def sets(k,d):
    B,U,V,h=chart(k);e=len(V)-1
    T,bs=display(V,B,U,d)
    i=0 if sgn(delta(V[0],V[-1],B))>=0 else e
    tau=min(T[0],T[e])
    assert T[i]==tau
    actual=[j for j,v in enumerate(V)if j in T and sgn(delta(V[i],v,B))>=0]
    expected=LATE[k]['H']if k in LATE else[x[0]for x in NATIVE[k]['high']]
    assert actual==expected
    hp=sorted({j for j,r in T.items()if r>=tau})
    hm=sorted({0,e}|{j for j,r in T.items()if r>tau})
    assert set(hm)<=set(actual)<=set(hp)
    C=topo(hm);D=topo(actual);E=topo(hp)
    return B,U,V,T,bs,dict(digits=d,lower_parent_mask=i,lower_parent_raw_bounds=decimal(bs[i]),
                          integer_display_cell=tau,H_required_from_display=hm,
                          H_optional_same_display=[j for j in hp if j not in hm],
                          H_minus=C,true_H=D,H_plus=E)
def route_tie(k,d,check,add_mask):
    B,U,V,T,bs,z=sets(k,d);i=z['lower_parent_mask']
    assert z['H_optional_same_display']==[add_mask]and T[i]==T[add_mask]
    assert sgn(sub(bs[add_mask],bs[i]))==-1
    # Another displayed digit separates this particular false tie for fixed native words.
    u,bb=display(V,B,U,d+1);assert u[add_mask]<u[i]
    z.update(chart=k,added_same_display_but_true_low=add_mask,exact_loss_relative_to_H_floor=decimal(sub(bs[i],bs[add_mask])),
             plus_one_digit_cells=[u[i],u[add_mask]],native_bills_C_X_r=[V[i],V[add_mask]])
    if check=='disconnect':
        assert z['true_H']['parent_reachable_allowing_retract'] and not z['H_plus']['parent_reachable_allowing_retract']
        assert z['H_plus']['origin_component']==[0] and z['true_H']['monotone_parent_path_count']==1
        z['source_already_recorded_parent_receipts']=[LATE[k]['corners'][str(j)]['same_trace']for j in (0,len(V)-1)]
    elif check=='falsely_mandatory':
        assert z['true_H']['monotone_parent_path_count']==6 and z['H_plus']['monotone_parent_path_count']==2
        assert z['true_H']['monotone_inner_mandatory']==[] and z['H_plus']['monotone_inner_mandatory']==[79,95]
    else:raise ValueError(check)
    return z
def winner_tie(k):
    B,U,V,h=chart(k);T,bs=display(V,B,U,4)
    high=max(T.values());shown=[i for i,r in T.items()if r==high]
    assert shown==[3,15]
    assert all(sgn(delta(v,V[3],B))==1 for i,v in enumerate(V)if i!=3 and i in T)
    assert LATE[k]['corners']['15']['same_trace'][0][0]==1109
    assert not LATE[k]['corners']['3']['same_trace']
    L,ss=display(V,B,U,5)
    assert [i for i,c in L.items()if c==max(L.values())]==[3]
    return dict(chart=k,exact_winner=3,display_maxima_at_4_digits=shown,integer_common_display_cell=high,
                exact_raw_win_margin_from_3_to_actual_Z_15=decimal(sub(bs[3],bs[15]),27),
                original_Z_time=LATE[k]['corners']['15']['same_trace'],no_trace_hit_for_3=True,
                unique_display_winner_at_5_digits=3,true_winner_bills_C_X_r=V[3],actual_Z_bills_C_X_r=V[15])
def check():
    return dict(parent_fixed_chart_rounded_disconnect=route_tie('repeat__dev-risk-coupled-02__M4_to_Z',3,'disconnect',7),
                mandatory_turn_rounding_artifact=route_tie('4/dev-risk-coupled-02/11654215392936181404',5,'falsely_mandatory',95),
                unique_true_winner_hidden_by_tie=winner_tie('repeat__dev-risk-coupled-02__A4_to_Z'),
                scope='Three known complete charts. Parent routes are static adjacency/count statements; scores are hypothetical displays of directly archived legal rows.')
if __name__=='__main__':
    ioargs()
    print(json.dumps(check(),sort_keys=True,indent=2))
