"""Exact price triangles for the 434 restricted legal sets of the extremal graph."""
from pathlib import Path
from fractions import Fraction as F
import sys
from unittest.mock import patch
import json

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from separation import attain,planes,CL,CH,CM,W,N,HI,D,LOW
from bounds import show

A,m = 16631545,171466
a = F(CM-CL,D)
d = m-HI*a
t0 = (A-W*a)/d
R = d/(1-a)
point = {0:7100,230:5417,232:5402}


def positions(z,k):
    # k of the z cold labels must be in offsets 8..14.
    return 8*k+k*(k-1)//2+(z-k)*(z-k-3)//2


def extra_tail(z,k):
    return 1+positions(z,k)-(z-2)*(z-1)//2


def upper_edges(z,k):
    return min(15-z,6,2 if z==2 else (4 if z<=4 else 6),
               0 if k==0 else max(2,2*k-1))


def terminal_discounts(cf):
    data = {}
    for z in range(2,16):
        lst = []
        for k in range(max(0,z-9),min(7,z)+1):
            fewer = min(15-z,6)-upper_edges(z,k)+int(k>0)
            assert extra_tail(z,k)>=0 and fewer>=0
            lst.append(10*cf*extra_tail(z,k)+768000*fewer)
        data[z] = min(lst)
    return data


def audit(T):
    cf = point[T]
    assert 10*cf*D<(10*W-T*HI)*500000000
    assert 10*22800-234*T>20*cf
    assert 10*21200>20*cf
    assert 175000>8*cf
    assert T==0 or -16000+80*T>0
    discounts = terminal_discounts(cf)

    def record(table,name,desc,h,f,marks,pair,n_prior):
        delays,front = pair
        if not T:
            front = max(0,desc[6]-64) if name.startswith("ordinary") else 0
            if name=="ordinary_1" and not (desc[2]+desc[3]==13 and desc[4]==17):
                f += 8
        g = 100000*h+marks[0]+22800*delays-1600*front
        r = 1000*h+marks[1]+234*delays-80*front
        val = cf*max(0,10*f-9)+10*(LOW-g)+T*r
        if name=="ordinary_0" and T:
            x,y,t,m0,c,o,p,q = desc[:8]
            n = min(216,c-16 if c else 216,236-y,80 if m0 else 217,
                    13 if o else 217,181-t if t else 217)
            val -= min(2000000,12000*max(0,n))
        if name=="bare" and T:
            z,k = desc[:2]
            if z>=3:
                needed = positions(z,k)+(z-1)**2+2*(250-(z-2)-232)
                assert f>=1
                val = min(val,val+10*cf*max(0,needed-f)-2000000)
        if name=="marked_tail" and T:
            z,x,m0,t,o = desc[:5]
            val += discounts[z]
            if x==0:
                n = min(216,13 if o else 217,80 if m0 else 217,181-t if t else 217)
                val -= min(2000000,12000*n)
        row = table.setdefault(name,[0,10**30,None])
        row[0] += 1
        if val<row[1]:
            row[1:] = [val,desc]
        assert val>15000,(name,desc,val)
    ans = {}
    with patch.object(planes,"record",record):
        planes.ordinary(ans)
        planes.terminal(ans)
    return ans


def corner(n):
    extra = -200000+110000*int(n<14)+98000*int(n==1)+200000*int(n==14)
    return (47200*n+extra,2000*n+400*int(n==1)+2000*int(n==14))


def box(k):
    if k==0:
        return 0,F(0),F(0)
    reward,risk = corner(1 if k<=166 else k)
    tau = F(reward,risk)
    first = (risk*tau-R*t0)/(risk-R)
    return risk,tau,first


def low(t):
    return (W-A-(HI-m)*t)/(1-a)


def triple(k):
    risk,tau,floor = box(k)
    def prices(u,t):
        return u*CH/(N*D),t*500000/N
    def upper(t):
        return (A-m*t-max(0,risk*(tau-t)))/a
    if k:
        assert 0<tau-floor<F("1e-9")
        assert low(floor)==upper(floor)
        assert F(23)<=tau<F("23.2") and floor>F("22.9999")
        assert 0<=(47200-2000*tau)*k<=200000
        for n in range(1,k+1):
            g,r = corner(n)
            if n==(1 if k<=166 else k):
                assert g==risk*tau and r==risk
            else:
                assert g-r*floor<0
    assert low(t0)==upper(t0)
    assert (upper(tau)-low(tau))*a*(1-a)==d*(t0-tau)
    gap = d*(t0-tau)
    area = (t0-floor)*(upper(tau)-low(tau))*CH*500000/(2*N*N*D)
    best = prices(W-HI*tau,tau)
    right = low(floor)*CH/(D*500000*floor) if k else None
    return dict(cap=k,millirisk=risk,tau=str(tau),least_t=str(floor),
                omega_max=str(right) if k else None,best=list(map(str,best)),
                normalized_margin=show(gap/N,gap/N,n=32),
                normalized_area=show(area,area,n=36))


def run():
    assert d==F(740398,D) and t0==F(17177479,740398)
    assert F("23.2")<t0<F("23.6")
    assert d*t0/min(a,1-a)<F("1e-4")
    assert HI*F("1e-9")<1
    assert 98000-23*400+110000+1200==200000
    assert 200000-23*2000+1200*14<200000
    assert 110000+13*1200<200000
    table = [triple(k) for k in range(217)]
    assert len({z["least_t"] for z in table})==52
    assert all(F(p["least_t"])<=F(q["least_t"]) for p,q in zip(table,table[1:]))
    return dict(d=str(d),t0=str(t0),omega_min=str(low(t0)*CH/(D*500000*t0)),
                audit={str(T):audit(T) for T in point},
                k_1_to_166_same=table[1],zero_limit=table[0],long=table[167:])


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
