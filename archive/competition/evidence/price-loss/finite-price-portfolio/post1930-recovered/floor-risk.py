"""Small exact recovery of two first-gain and two risk-lattice receipts."""
from verify import ioargs, chart, NATIVE, delta, scr, lnr, decimal, sgn, sub, scale
from fractions import Fraction as F
import json

def floor():
    out=[]
    for k,m,req_h,raw_s in [
        ('4/dev-chain-braid-02/15890483739553499579',(150,151,158,159),False,-1),
        ('Z4/bench0-fixed/-',(225,233,481,489),True,1)]:
        B,U,V,h0=chart(k);A=[V[i]for i in m];L=NATIVE[k]
        a,b=m[0]^m[1],m[0]^m[2]
        assert a.bit_count()==b.bit_count()==1 and all(v[0]<=B for v in A)
        assert all({1<<i,1<<j}!={a,b}for i,j,c,x,r in L['raw_adjacent_axis_couplings'])
        assert all(x+w==y+z for x,y,z,w in zip(*A))
        assert A[1][1]>A[0][1] and A[2][1]>A[0][1]
        if req_h:assert all(j in {r[0] for r in L['high']}for j in m)
        f=[delta(A[0],w,B)for w in A[1:]]
        q=[sub(scr(w,B,U),scr(A[0],B,U))for w in A[1:]]
        assert all(sgn(x)==1 for x in f+q)
        e=sub(f[-1],scale(2,min(f[:2])))
        u=sub(q[-1],scale(2,min(q[:2])))
        assert sgn(e)==-1 and sgn(u)==raw_s
        K=lnr(A[1][1]*A[2][1],A[0][1]*A[-1][1])
        out.append(dict(case=k,B=B,mask_order=m,legal_bills=A,init_and_joint_log_gains=[decimal(g,28)for g in f],
                    init_and_joint_raw_gains=[decimal(g,28)for g in q],log_curvature_tax=decimal(K,28),
                    deficit_against_twice_min_log=decimal(e,28),deficit_against_twice_min_raw=decimal(u,28),all_in_old_H=req_h))
    return out

def risk():
    rows=[]
    for k,x,y in [('S1/bench1-chains/-',4,251),('Z4/bench0-fixed/-',34,477)]:
        B,U,V,g=chart(k)
        top=len(V)-1
        assert x^y==top and all(V[i][0]<=B for i in (0,x,y,top))
        f=V[0] if sgn(delta(V[0],V[-1],B))>0 else V[-1]
        A,D=V[x],V[y]
        assert sgn(delta(f,A,B))==sgn(delta(f,D,B))==-1
        old_sum=V[0][2]+V[-1][2]
        def thresh(v):
            c,h,r=v
            a,b=lnr(h,f[1]);x=F(f[2])-500000*F(c-f[0],B)
            return x+500000*a,x+500000*b
        th=[thresh(w)for w in (A,D)]
        m=[z[0].__floor__()+1 for z in th]
        assert all(x[0].__floor__()==x[1].__floor__()for x in th)
        def log_rng(rr):
            return [delta(f,(v[0],v[1],r),B)for v,r in zip((A,D),rr)]
        z=dict(case=k,raw_masks=(x,y),B=B,all_native_corner_bills=[V[0],A,D,V[-1]],risk_total_of_parents=old_sum,
               strict_physical_quality_risk_thresholds=[decimal(h,23)for h in th],
               least_integer_risks=m,sum_integer_minus_parent_sum=sum(m)-old_sum,
               continuous_threshold_sum_minus_parent_total=decimal((sum(t[0]for t in th)-old_sum,sum(t[1]for t in th)-old_sum),23))
        if k.startswith('S1'):
            assert old_sum==80021 and m==[40714,39313] and sum(m)==old_sum+6
            rr=(F(81427,2),F(78625,2))
            assert sum(rr)==old_sum+5 and all(sgn(p)==-1 for p in log_rng(rr))
            z.update(real_only_witness=[str(t)for t in rr],exact_real_only_log_gaps=[decimal(p,28)for p in log_rng(rr)])
        else:
            assert old_sum==98449 and m==[47486,49534]
            rr=(V[-1][2],V[0][2]);assert rr==(48159,50290) and all(sgn(p)==-1 for p in log_rng(rr))
            RA=(F(A[2]-D[2]+old_sum,2),F(D[2]-A[2]+old_sum,2));assert sum(RA)==old_sum
            q=(old_sum-m[1],m[1]);q0=(q[0]+1,q[1]-1)
            assert RA[1]<m[1] and q==(48915,49534)
            assert [sgn(p)for p in log_rng(RA)]==[-1,1] and [sgn(p)for p in log_rng(q)]==[-1,-1] and [sgn(p)for p in log_rng(q0)]==[-1,1]
            z.update(swapped_parent_risk_no_total_change=rr,swapped_raw_log_gaps=[decimal(p,26)for p in log_rng(rr)],
                     contrast_preserving_affine_risk=[str(t)for t in RA],nearest_two_low_integer_same_total=q,adjacent_integer_fails=q0,
                     minimum_L_infinity_risk_redistribution=str(F(m[1])-RA[1]))
        rows.append(z)
    return rows

if __name__=='__main__':
    ioargs()
    print(json.dumps(dict(scope='Recheck of two existing witnesses per proof lane, not the prior full cloud enumeration.',first_gain=floor(),risk_redistribution=risk()),
                     indent=2,sort_keys=True))
