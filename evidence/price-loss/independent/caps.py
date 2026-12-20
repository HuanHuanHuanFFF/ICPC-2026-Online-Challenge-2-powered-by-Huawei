"""Rational constants in the variable-fee and general block bounds."""
from fractions import Fraction as F
from math import isqrt
from pathlib import Path
import json

ROOT=Path(__file__).resolve().parent
H=F(".006")
K=F(".01095")
CAP=F(".06166")
S=10**22


def ex(t):
    # Integer Taylor brackets for exp(-t), rounded outward.
    assert 0<=t<=2
    a,b=t.numerator,t.denominator
    v=S
    lo=hi=S
    for j in range(1,25):
        # Truncate terms down, with a running allowance for the floor.
        v=v*a//(b*j)
        if j%2:
            lo-=v+4
            hi-=v
        else:
            lo+=v
            hi+=v+4
    return F(lo-(v*a//(25*b)+4),S),F(hi,S)


def exp_ratio(T):
    a,b=ex(T)
    return a/(1-a),b/(1-b)


def upper(T,x):
    v=exp_ratio(T)[0]
    e=ex(x*T)[1]
    return e*(x+v)-v


def unconstrained(T):
    lo,hi=exp_ratio(T)
    return ex(1-T*hi)[1]/T-lo


def ceilstr(x,precision=15):
    assert x>0
    scaled=(x*10**precision).__ceil__()
    return f"{scaled//10**precision}.{scaled%10**precision:0{precision}d}"


def sharper():
    energy=F(".06161")
    c0=F(".699")
    t0=F(".372")
    k0=F(".010954")
    k500=F(".010999")
    assert k0**2<F(12,100000)
    assert k500**2<F(12,100000)+F(499,500000000)
    assert F(".011")**2>=F(12,100000)+F(499,500000000)
    assert 300*energy>299*CAP
    # One endpoint active: no need to estimate coefficients below the barrier.
    assert unconstrained(F(".69"))<energy and upper(F("1.006"),F(".2"))<energy
    assert (2*F(".011")+F(".0003"))*unconstrained(F("1.006")) < (
        F(".2")*ex(F(".503"))[0]*(F(".33")-F(".55")/2))
    # Both active payments on the earlier side, or no later pair.
    assert (F(".01414")-F(".011"))*2*F(".44")>F(".0003")
    assert F(".01414")**2<=F(".0002") and F(".44")**2<F(".2")
    # If the earlier side costs at least .001, even a final adjacent
    # secondary pair gives the stronger charge.
    assert 2*F(".011")*F(".001")/F(".44") < F(".0005")-F(".0001")
    # The fee rate cap at t=.372 and exclusion of c<=.699.
    assert (F(".01355")-F(".0002"))**2<4*k0**2*t0
    assert ex(c0*F(".01355"))[1]*unconstrained(c0+H)<energy
    assert (1/F(".722")-1-t0-F(".0002"))**2<4*k0**2*t0
    # R(.728) and the projection which turns off the last adjacent pair.
    T=F(".728")
    lhs,rhs=exp_ratio(T)
    ratio=ex(1-T*rhs)[1]/(T*lhs)
    assert ratio<F("1.0681")
    W=300*energy/(1-1/F("1.0681"))
    assert W>289
    assert t0*c0-F(".001")>F(".259")
    assert F(101)<F(".259")*500 and F(300)<c0*500
    change=1/ex(F(".255"))[1]-1
    small=F("300.5")*unconstrained(F(".007"))
    assert W*change-101-F(".5")-small+300*energy>0

    def sweep(k,offset,left,right,count):
        # The penalty factor increases with t for t<=.5. Replace sqrt(t)
        # by a rational lower bound in both monotone expressions.
        assert k*F(".5")>offset
        step=(right-left)/count
        value=F(0)
        for i in range(count):
            t=left+i*step
            v=F(isqrt((S*S*t).__floor__()),S)
            q=offset+2*k*v
            T=H+1/(1+t+q)
            cost=q/(1+t+q)
            tder=max(F(0),ex(T*t)[1]*(1-T*(t+exp_ratio(T)[0])))
            assert T*(exp_ratio(T)[1]+F(1,2))<2
            value=max(value,ex(cost)[1]*(upper(T,t)+step*tder))
        return value

    assert sweep(k0,F(".0002"),F(".2"),t0,1200)<energy
    general=sweep(k0,F(".0003"),t0,F(".5"),3200)
    finite=sweep(k500,F(".0003"),t0,F(".5"),3200)
    assert energy<finite<=general
    return general,finite


def main():
    assert __debug__
    assert K*K<F(12,100000)
    a,b=ex(F("1.008"))
    assert 2-3*b+a*a>F("1.008")
    # For longer blocks it suffices to show monotonicity of the maximized
    # expression J on [1,2]. Both sides of the derivative test increase.
    for i in range(10):
        l,r=F(10+i,10),F(11+i,10)
        t0=1-l*exp_ratio(l)[1]
        assert (1/ex(t0)[1]-1)/t0 > (1/ex(r)[0]+ex(r)[1]-2)/(r*r)
    assert unconstrained(F("1.998"))<F(".095026")
    small=unconstrained(F(".69"))
    assert small<CAP
    cut=F(".2")
    threshold=F(".69")
    end=F("1.006")
    u=F(".322")
    assert 1+2*H-threshold==u
    assert 1-ex(threshold)[1]>u
    assert end*cut+threshold*exp_ratio(threshold)[1]<1
    assert (1/ex(u)[0]-1)/u<1+cut*(1/ex(threshold)[1]-1)
    assert upper(end,cut)<CAP
    assert 1-(1+2*H)/threshold+1>F(".5")
    # The endpoint function is increasing in T for fixed fraction and
    # decreasing on the right half in fraction.
    highs=[]
    for i in range(32):
        tl=threshold+F(i,100)
        tr=min(end,tl+F(1,100))
        val=upper(tr,2-(1+2*H)/tl)
        assert val<F(".06161")
        highs.append(val)

    # The residual-fee envelope is increasing in c at fixed t in [.2,.5].
    a,b=ex(end)
    assert (end-1+a)*a/(1-a)**2>F(".33")
    assert end**2*a/(2*(1-a)**2)>F(".45")
    lower_der=cut*ex(end/2)[0]*(F(".33")-F(".55")/2)
    assert lower_der>2*K*unconstrained(end)
    # Each exact rational interval supplies one tangent in fraction.
    low=[]
    for i in range(1000):
        x=cut+F(3*i,10000)
        u=F(isqrt((S*S*x).__floor__()),S)
        assert u*u<=x<(u+F(1,S))**2
        T=H+1/(1+x+2*K*u)
        D=2*K*u/(1+x+2*K*u)
        assert T<=end and T*(exp_ratio(T)[1]+F(1,2))<2
        e=ex(T*x)[1]
        slope=max(F(0),e*(1-T*(x+exp_ratio(T)[0])))
        cap=ex(D)[1]*(upper(T,x)+slope*F(3,10000))
        assert cap<CAP
        low.append(cap)

    general,finite=sharper()
    rows=json.loads((ROOT/"witnesses.json").read_text("ascii"))
    bounds={k:F(L,499)*unconstrained(T) for k,L,T in
            [("pair_unadjusted",300,end),("triple",400,F("1.008"))]}
    C=F(300,499)*CAP
    bounds["fee-changing"]=C
    bounds["sharp_pair"]=F(300,499)*finite
    assert F(rows[0]["loss"][0])>C*F(".999")
    assert F(rows[1]["loss"][0])>bounds["triple"]*F(".999")
    assert F(rows[2]["loss"][0])>bounds["sharp_pair"]*F(".9999")
    data=dict(sharp_all=ceilstr(general),sharp_500=ceilstr(finite),
              long_block_factor=ceilstr(unconstrained(F("1.998"))),
              small_span=ceilstr(small),right_half=ceilstr(max(highs)),
              left_half=ceilstr(max(low)),universal=ceilstr(CAP),
              n500_ceilings={key:ceilstr(v) for key,v in bounds.items()})
    (ROOT/"caps.json").write_bytes((json.dumps(data,indent=2)+"\n").encode("ascii"))
    print(json.dumps(data,indent=2))


if __name__=="__main__":
    main()
