"""The exact attainment fee lattice, only the stipulated scalar pressure ranges."""
from fractions import Fraction as F
from functools import lru_cache
from math import ceil,floor,gcd
from pathlib import Path
import json
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from bounds import nexp,show

H=3408073460267
L=10118764
D=H-L
N,W=55994284,48401088
C,A,M=1171086248851-L,16631545,171466
NU=499000
d=F(-17177479,W)
R=F(8*D,W*NU)
KBASE=(D+1)//8
RATIO=F(17,5)
POINTS=(F(25,52),F(69,143),F(30,61),RATIO,F(16))


def pressure(a):
    return 8*(d+R*(1-a)/a)


def alpha(t):
    return R/(R-d+t/8)


TMIN=pressure(F(".73127"))
TMAX=pressure(F(".27"))


def endpoints():
    assert W*M-NU*A==8 and gcd(W,NU)==8
    assert gcd(40,188739707,4762365)==1
    factor=17-40*C+F(5*D*M,62375)
    assert factor*W/8-F(5*D,62375)==188739707 and factor*NU/8==4762365
    assert C*W-D*A==-17177479 and D==8*KBASE-1
    assert TMIN<F(".479530")<POINTS[0] and TMAX>F("21.57")>POINTS[-1]
    q=1-F(W,N)
    beta=F(".998")
    eta=F(D,H)
    grid=F(1,NU)
    e=F("1e-8")
    assert q<nexp(eta+beta)[0]
    assert nexp(eta*(1-e)+beta)[1]<q+F(1,N)
    assert e<F(1,N)
    corners=[(a,b) for a in (0,1) for b in (grid,1-grid)]
    corners.extend([(e,0),(1,0),(0,1),(1-e,1)])
    minimum=F(1)
    for angle in (F(".27"),F(".73127")):
        for a,b in corners:
            gap=q+(1-q)*(angle*a+(1-angle)*b)-nexp(eta*(1-a)+beta*(1-b))[1]
            assert gap>0
            minimum=min(minimum,gap)
    return {"t_bounds":[str(TMIN),str(TMAX)],"corner_gap_min":show(minimum,minimum)}


def residue_table():
    table={}
    for h in range(14):
        for B in range(5):
            for u in range(1,14):
                before=int(u<=h)
                for S in range(5):
                    if (before and S<B) or (not before and S>B):
                        continue
                    residue=87*(h+B)+2*(u-1+before+S)
                    assert 0<=residue<=1513
                    table.setdefault(residue,[]).append((h,B,u,S,before))
    assert 87*486+2*487+5*56<50000
    return table


RESIDUE=residue_table()


@lru_cache(maxsize=None)
def possible_delta(delta):
    rem=delta%10000
    for h,B,u,S,before in RESIDUE.get(rem,()):
        # Ranks among all fourteen hot tasks, then price reductions before, between, after.
        p,q=sorted((h+1,u+1-before))
        a,b,c=4-max(B,S),abs(B-S),min(B,S)
        amount=delta+100000*h-rem
        I=-(-amount//500000000)
        G=(I*500000000-amount)//10000
        for K in range(b*p+c*q,a*(p-1)+b*(q-1)+14*c+1):
            cap=486-int(K==0)
            right=G-5*K-2*before
            for F1 in range(max(0,-((2*cap-right)//87)),min(cap,right//87)+1):
                if (right-87*F1)%2:
                    continue
                F2=(right-87*F1)//2
                assert 0<=F1<=cap and 0<=F2<=cap
                early,late=(F2,F1) if before else (F1,F2)
                if early<late or (a and early==486) or (b and early==late) or (c and late==0):
                    continue
                lo=p*early+(q-p)*late
                hi=(p-1)*cap+(q-p)*early+(15-q)*late
                if lo<=I-h<=hi:
                    return True
    return False


def rows(t,threshold):
    # A finite relaxation of the absolute gap, never a test for arbitrary task graphs.
    lo= -floor(threshold/(TMAX-t))
    hi= floor(threshold/(t-TMIN))
    tested=0
    kept=[]
    for k in range(lo,hi+1):
        start=ceil(-k*(TMIN if k>=0 else TMAX))
        for j in range(start,floor(threshold-k*t)+1):
            tested+=1
            residue=(k*C+j*KBASE)%D
            if possible_delta(residue) or (not residue and possible_delta(D)):
                kept.append((k,j))
    return lo,hi,tested,kept


def universal():
    curves=((209,-100),(66,-31),(5,-1),(0,16))
    tests=[]
    for i,t in enumerate(POINTS):
        minimum=min(k*t+j for k,j in curves)
        lo,hi,count,kept=rows(t,minimum)
        assert (0,0) in kept and (1,0) in kept
        others=[(k,j) for k,j in kept if (k,j) not in ((0,0),(1,0))]
        assert all(k*t+j==minimum for k,j in others)
        assert all(p in others for p in curves[max(i-1,0):min(i+1,4)])
        tests.append({"t":str(t),"alpha":str(alpha(t)),"min":str(minimum),
                      "k":[lo,hi],"tested":count,"other":others})
    assert min(16,5*RATIO-1)/RATIO==F(80,17)
    for a in (F(1,2),F(D,H)/(F(D,H)+F(".998"))):
        t=pressure(a)
        assert RATIO<t<16
    return tests


def rigidity():
    lo,hi,count,kept=rows(RATIO,F(1054,5))
    assert set((k,j) for k,j in kept if j==0)=={(0,0),(1,0)}
    costs={}
    for k,j in kept:
        if not j:
            continue
        Z=17*k+5*j
        assert 80<=Z<=1054
        costs[j]=min(costs.get(j,1055),Z)
    neg=min(F(n,-j) for j,n in costs.items() if j<0)
    assert neg==F(967,31)
    max_total=floor((1054-80)/neg)
    assert max_total==31
    def subtotal(sign):
        table=[0]
        for v in range(1,max_total+1):
            table.append(min([1055]+[costs[sign*i]+table[v-i]
                                      for i in range(1,v+1) if sign*i in costs]))
        return table
    plus,minus=subtotal(1),subtotal(-1)
    assert min(plus[i]+minus[i] for i in range(1,max_total+1))==1054
    ties=[i for i in range(1,max_total+1) if plus[i]+minus[i]==1054]
    assert (27,7) in kept and (5,-1) in kept
    return {"k":[lo,hi],"tests":count,"kept":len(kept),
            "least_by_j":[[j,costs[j]] for j in sorted(costs) if abs(j)<=31],
            "positive":plus,"negative":minus,"joint_minimum":1054,"ties":ties}


def run():
    return {"angles":endpoints(),"runner":universal(),"multiple":rigidity()}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
