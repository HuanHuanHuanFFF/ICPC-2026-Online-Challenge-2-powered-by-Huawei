"""Two fixed lists of normalized prices, for exact arithmetic only."""
from fractions import Fraction as F
from math import gcd,lcm
from pathlib import Path
import sys


HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from outer import p,pc,eta0,beta,ql,qh,t0,cap,upper,omega as old_omega
from outer import mesh,check_mesh,nexp
from region import RA,RB,arc,planes,physical,dt,wp,qmin,qmax


HIGH=F(3408073460273,1260285812500)
LOW=F(4771325132413,11950041400000)
END=(HIGH,LOW)
NEAR=(F(211423,78183),F(248683,622840))
PIN=((5397806981887,3408073460273,1260285812500),
     (19316960090285,4771325132413,11950041400000))
HEIGHT=19316960090285
MARKS=((136336,142925,163578,223088,329871,590483,1222034),
       (509312,537193,540662,546006,552664,576353,620587,709797,1067440))
NATIVE=((10118764,3408073460273,1171086248853,3408073460273),
        (10118810,3408089380155,1171098549091,3408089380295))


def triple(rate,lam):
    a,b=lam,lam/rate
    q=lcm(a.denominator,b.denominator)
    vector=q,int(a*q),int(b*q)
    assert min(vector)>0 and gcd(*vector)==1
    return vector


def rays(small):
    ordinary,counts=mesh()
    assert counts==[25,11,59]
    if small:
        ordinary=[x.limit_denominator(10**13) for x in ordinary]
    prices=[]
    for i in range(2):
        rate=(NEAR if small else END)[i]
        _,_,W,N,_=(RA,RB)[i]
        for m in MARKS[i]:
            lam=F(W,N)/(eta0+beta/rate-p*F(m,10000))
            if small:
                lam=rate.numerator*(lam/rate.numerator).limit_denominator(10**13)
            prices.append((i,rate,lam))
        a,c,r=PIN[i]
        prices.append((i,F(c,r),F(c,a)))
    return ordinary,prices


def listing(ordinary,prices):
    vectors=[triple(F(1),lam) for lam in ordinary]+[triple(w,c) for i,w,c in prices]
    assert len(set(vectors))==len(vectors)==113
    assert all(LOW<=F(c,r)<=HIGH for a,c,r in vectors)
    assert all(v in vectors and gcd(*v)==1 for v in PIN)
    return ''.join(f'{a} {c} {r}\n' for a,c,r in vectors).encode()


def pin_check():
    # These triples have independently certified physical witnesses. Only the
    # three given bills and the exact supporting comparisons are needed here.
    result=[]
    for i,(m,l,W,N,A) in enumerate([RA,RB]):
        L,H,M,B=NATIVE[i]
        a,c,r=PIN[i]
        assert F(c,r)==END[i]
        assert c*(H-L)*N*500000+r*499000*B*N==a*W*B*500000
        T=(M-L)*W-(H-L)*A
        assert T*c*500000+l*r*B==0 and (T<0)==(i==0)
        assert 0<A<W and L<M<H<=B and 0<m<499000
        h=1-F(W,N)
        high=nexp(F(H,B)+beta)
        low=nexp(F(L,B))
        champ=nexp(F(M,B)+F(m,500000))
        gap=100*((h+F(A,N))*champ[0]-max(h*low[1],high[1]))
        assert gap>cap[1]
        result.append(dict(vector=PIN[i],T=T,l=l,excess_floor_20=(gap-cap[1])*10**20//1))
    return result


def shared():
    check_mesh()
    arc()
    planes()
    physical()
    # The old two rates are used only for verifying inherited constants.
    # Every rate now lies within their interval. The two slope tests below
    # REPLACE the old 0.629 and 1.705 tests.
    assert old_omega[1]<LOW<1<HIGH<old_omega[0]
    assert F(".270")<(eta0-dt)/(eta0-dt+beta/LOW)
    assert eta0/(eta0+beta/HIGH)<F(".731")
    assert beta*(1-1/HIGH)>F(".62") and beta*(1/LOW-1)>F(".62")
    assert F(16+230)/F(".62")<400
    return pin_check()


def basic(ordinary,prices,small):
    # Directly check all 94 gaps, independently of the rule for mesh steps.
    assert ordinary==sorted(set(ordinary)) and len(ordinary)==95
    assert (ordinary[0],ordinary[-1])==(F('.22'),F('.64'))
    assert ordinary[25]>=pc-F('15.001')*p
    margins=[]
    for j,(a,b) in enumerate(zip(ordinary,ordinary[1:])):
        if j<25:
            loss=F('18.9')*((1-qh)/t0-b)-F('10.4')*(b-a)
        elif j>=35:
            loss=F('10.6')*(a-(1-ql)/t0)-F('20.3')*(b-a)
        else:
            assert b-a<F('4.201')*p
            continue
        margins.append((loss-(upper[1]-cap[0]))/p)
    assert len(margins)==84 and min(margins)>F('.88')
    assert F('242.12')+F('1.001')*F('23.2')*F('4.201')<340
    smin=pc-F('15.001')*p
    assert F('2.101')/smin<5
    assert (qmax+(1-qmin)*wp+F('2.101')*p)/smin<F('1.001')
    # A single endpoint price on each side already forces the coarse bound.
    coarse=[]
    for i in range(2):
        a,c,r=PIN[i]
        lam=F(c,a)
        maxloss=max(max(F('.344')*(z-v),F('.657')*(v-z))
            for q in (qmin,qmax) for v in (0,252)
            for z in ((eta0+beta/END[i]-(1-q)/lam)/p,))
        assert maxloss<=230
        coarse.append(-(-maxloss*1000//1))
    data=listing(ordinary,prices)
    largest=max(map(int,data.split()))
    if small:
        assert largest==HEIGHT
        assert all(max(map(int,line.split()))<=10**13 for j,line in enumerate(data.splitlines(),1)
                   if j not in (103,113))
    return dict(ordinary=95,angular=len(prices),count=95+len(prices),
                ratios=sorted(set(str(w) for i,w,c in prices)|{'1'}),
                maximum_integer_coefficient=largest,coarse_ceil_3=coarse,
                outer_slack_floor_9=min(margins)*10**9//1)
