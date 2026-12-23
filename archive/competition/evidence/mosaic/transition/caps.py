"""Certificates for the universal bounds, then a table of every s=1..248."""
from fractions import Fraction as F
from math import comb
import json
from pathlib import Path

import check
from bounds import expo, ceiling

HERE = Path(__file__).resolve().parent
U = 49900
ETA = F(4009,10**6)


def sweep():
    elo,ehi = expo(F(1,250))
    assert 1/elo-1<ETA
    # Missing-seam cap. sqrt(0.00704)>0.0839.
    v = F(704,100000)
    r = F(839,10000)
    assert r*r<v and v*U>200
    def cap(a):
        return v*(1/a-1)**2*(1-elo)+200*ehi*(1-a)/U+80000*ehi*a*a/(v*U*U)
    # Using r below the left endpoint only enlarges the domain.
    assert max(cap(r),cap(F(1)))<v
    assert 4*(ETA+F(200,U)+F(80000,U**2))<F(18,100)**2
    # The first factor a*exp(-a) increases and the remaining factor decreases.
    for i in range(200):
        a,b = F(i,200),F(i+1,200)
        C2 = 4*(ETA/(1+a)**2+F(200,U)/(1+a)+F(80000,U**2))
        assert (100*b*expo(b)[1])**2*C2<F(43,10)**2
    assert 50*expo(F(1))[1]<F(184,10)
    for m in range(7,249):
        assert (F(43,10)+F(184,10*m))*m/(m-1) <= F(43,10)+F(28,m)
        # r=m,s=1 and r,s>=2 respectively.
        term1=50*(F(1,2*(m-1))+F(1,2*m))
        term2=50*F(m,2*(m-1))*(F(18,100)*F(82,100)+F(1,4*(m-1)))
        assert max(term1,term2)<F(43,10)+F(28,m)
    return dict(cut_limit="0.704",right_endpoint=ceiling(100*cap(F(1)),12),
                extended_left_endpoint=ceiling(100*cap(r),12))


def conditional_sweeps():
    """Additional restriction when there are at least three components."""
    v = F("0.00605")
    c,g,E = F("0.003993"),F("0.002005"),F("0.9961")
    z0,u0,u1,w1,y0 = F(".85"),F(".8255"),F(".866"),F(".046"),F(".8025")
    elo,ehi = expo(F(".004"))
    assert 1-elo<c and ehi<E and 2*ehi*100/U<c and F(100,U)<g
    assert (1-u1)**2<3*v and 12*v>F(".072") and U*v>300

    def cap(z,u,w=0):
        return c*(z*u*u+u)+8*g*g/z-z*w*w/4

    assert max(cap(F(".072"),u1),cap(z0,u1))<v
    assert cap(1,u1)-z0*w1*w1/4<v
    assert cap(1,F(".82"))+8*g*g*(1/z0-1)<v
    assert c*F(".82")**2-8*g*g/z0**2-w1*w1/4>0
    assert cap(1,u0)<v
    assert c*(2*u1+1)<F(".011") and 22*F(".011")<F(1,4)
    assert u0-w1/2==y0 and ((1-u0)/2+w1/4)**2<F(".01")
    factor = F(3,4)*E
    slope = F(".039")
    assert factor*(1-u1)/2-c*(2*u1+1)>slope
    K0=(v*v/(z0*y0*y0)+c*(u0*u0+u0)+factor*(1-u0)**2/4
        +F(5,4)*g*g*u1/(z0*y0))
    K1=factor*(1-u0)/4+F(".01")*E/(8*y0)+c/4
    K2=factor*F(3,16)+22*slope
    bound=K0+K1*K1/(4*K2)
    assert bound<2*v
    return dict(limit="0.605",K0=ceiling(K0,16),K1=ceiling(K1,16),
                K2=ceiling(K2,16),maximum=ceiling(bound,16),required="0.0121")


def bernstein8(poly,left,right):
    """Exact interpolation and Bernstein coefficients on a fixed interval."""
    values=[poly(left+(right-left)*i/8) for i in range(9)]
    power=[F(0)]*9
    basis=[F(1)]
    for j in range(9):
        for i,b in enumerate(basis):
            power[i]+=values[0]*b
        # The binomial polynomial binom(8t,j+1), from binom(8t,j).
        basis=[(8*b-j*a)/(j+1) for a,b in zip(basis+[F(0)],[F(0)]+basis)]
        values=[y-x for x,y in zip(values,values[1:])]
    coeff=[sum(power[j]*F(comb(i,j),comb(8,j)) for j in range(i+1)) for i in range(9)]
    for i in range(10):
        t=F(i,9)
        assert poly(left+(right-left)*t)==sum(coeff[j]*comb(8,j)*t**j*(1-t)**(8-j)
                                               for j in range(9))
    return coeff


def four_segments():
    p,c,g,E=F(".0052"),F(".003993"),F(".002005"),F(".9961")
    z0,y0,w1,u1=F(".6"),F(".65"),F(".082"),F(".839")
    def cap(z,u):
        return c*(z*u*u+u)+8*g*g/z
    assert 5*p>(1-u1)**2 and 20*p==F(".104")
    assert max(cap(20*p,u1),cap(z0,u1))<p
    assert cap(1,u1)-z0*w1**2/4<p
    assert c*(F(".7")**2+F(".7"))+8*g*g/z0<p
    assert c*F(".7")**2-8*g*g/z0**2-w1**2/4>0
    assert 15*p>(1-F(".721"))**2 and cap(1,F(".721"))<p
    assert F(".7")-w1/2>y0
    assert F(".04")*(F(".04")+w1)<p
    assert F(".04")*U*z0>300
    assert (1+F(".1")/y0)*(1+w1/F(".04"))<4
    assert 1+F(".1")/y0<F("1.16")
    def price(d):
        return p*(1+3*d*d+10*d**3+33*d**4)
    assert price(F(".1"))<F(".0055")
    def at(w):
        return F(".0812")-F(".14")*w-F("7.3")*w*w
    assert 0<at(w1)<at(F(0))<F(".1")
    def guard(w):
        d=at(w)
        u=1-3*d-w/2
        return cap(1,u)-w*w/4-price(d)
    def conditional(w,sgn):
        d=at(w)
        u=1-3*d-w/2
        B=1+d if sgn>0 else 1-d/y0
        return (F(".0055")**2/(z0*y0*y0)+c*(u*u+u+sgn*d/2)
                +E*(d*(d+w)-B*(d+w)**2/4)+F(5,4)*g*g*F("1.16")/z0-2*price(d))
    assert E*(F("1.45")-F(".182")/4)*F(".04") > (
        F("9.5")*c+2*p*(F(".6")+F(".3")+F(".132")))
    polys=(guard,lambda w:conditional(w,-1),lambda w:conditional(w,1))
    marks=list(map(F,["0",".02",".04",".082"]))
    highs=[]
    for poly in polys:
        bounds=[max(bernstein8(poly,a,b)) for a,b in zip(marks,marks[1:])]
        assert max(bounds)<0
        # Round negative bounds towards zero.
        highs.append(["-0."+str(int(-val*10**14)).zfill(14) for val in bounds])
    return dict(limit="0.520",intervals=[str(v) for v in marks],coefficient_ceilings=highs)


def shape_checks():
    # z in [0,1]. Relax the negative singleton cap to a short exponential.
    answers=[]
    for t,z0,threshold in ((22,392358,F(149,1000)),(52,418131,F(158,1000))):
        T=1+F(2*t+1,500)+F(1,2*(249-t))
        a,b=F(z0,10**6),F(z0+1,10**6)
        lo,hi = 1-expo(T-a)[1],1-expo(T-a)[0]
        assert (1-a)*lo**2>a*a
        assert (1-b)*(1-expo(T-b)[0])**2<b*b
        val=b*hi/(a+hi)*expo(a)[1]
        assert val<threshold
        answers.append(dict(t=t,cap=ceiling(val,12)))
    for h in range(8,250):
        for r in range(2,h):
            s=h-r
            v=F(h-2,max(r,s))*(F(1,8*(r-1))+F(1,2*r*s))
            assert v < (F(149,1000) if h>=199 else F(172,1000))
    assert F(1414,1000)**2<2
    return answers


def local_cap(m,L,c,D,zlo):
    """Explicit interval for the unique stationary point of (5) in mosaic."""
    l = m-1
    T = c+F(L,50000)
    p,q = F(zlo,10**7),F(zlo+1,10**7)
    lo,hi = expo(T)
    low, high=1-hi*(1+p/l)**l,1-lo*(1+p/l)**l
    sign=lambda z,w:(1-z)*w*w/(1+w/l)-z*z
    assert low>0 and sign(p,low)>0 and sign(q,1-lo*(1+q/l)**l)<0
    return F(L,499*l)*q*high/(p+high)*expo(D)[1]/(1+p/l)**m


def one():
    base=F("0.00056553")
    cap=local_cap(248,500,F(1),F(0),3728912)
    assert F(400,499*247)*F(172,1000)<base
    assert F(500,499*247)*F(13,100)<base
    assert all(F(247,max(r,249-r))*(F(1,8*(r-1))+F(1,2*r*(249-r)))<F(13,100)
               for r in range(2,249))
    assert 500*base > 486*cap
    # Bound Y via the global quadratic minorant of the quartic.
    l=247
    P=base*499*l/500
    a=F(38,100)
    b=F(69,100)-F(1,l)
    f=P*(1+2*a+F(3,2)*a*a+F(66,100)*a**3+F(16,100)*a**4)-a+b*a*a
    df=P*(2+3*a+F(198,100)*a*a+F(64,100)*a**3)-1+2*b*a
    assert f-df*df/(4*(b+F(3,2)*P))>0
    assert F(l*l-1,6*l*l)>F(16,100)
    assert (1+F(186,345))*expo(F(426,1000))[0]>1
    # Square-root inequalities from unavoidable input cost.
    for a,b,charge in [(F(42,100),F(42,100),F(152,10000)),
                       (F(42,100),F(55,100),F(174,10000))]:
        rest=charge-F(4,10000)*a-F(2,100000)*b
        assert rest**2<4*F(320996,10**9)*a*b
    low=local_cap(248,500,F(97,100),F(152,10000),3654803)
    assert low<base
    high=local_cap(248,500,F(9826,10000),F(174,10000),3686172)
    assert high<F("0.000566")
    spread=local_cap(125,500,F(1),F(0),3727536)
    assert spread<F("0.001156")
    assert all(F(124,max(r,126-r))*(F(1,8*(r-1))+F(1,2*r*(126-r)))<F(13,100)
               for r in range(2,126))
    return dict(relaxed=ceiling(cap,12),if_savings_at_most_097=ceiling(low,12),
                charged=ceiling(high,12),spread_124=ceiling(spread,12))


def main():
    assert __debug__
    caps = dict(sweep=sweep(),conditional=conditional_sweeps(),four=four_segments(),
                shapes=shape_checks(),one=one())
    rows=check.main()
    lines=["active_seams,components,fixture,lower_points,upper_points,upper_over_lower"]
    worst=(0,0)
    for entry in rows:
        s=entry["s"]
        m,t=249-s,s+1
        bound=min(F({248:704,247:605}.get(s,520),1000),F(43,10*m)+F(28,m*m))
        if m>=7:
            factor = 149 if t<=22 else 158 if t<=52 else 172
            bound=min(bound,F(factor*(2*t+1),10*499*(m-1)))
        if s==1:
            bound=F(caps["one"]["charged"])
        actual=F(entry["gain"][0])
        assert 0<actual<=bound<10*actual,(s,float(bound/actual))
        worst=max(worst,(bound/actual,s))
        lines.append(",".join(map(str,(s,m+1,entry["kind"],entry["gain"][0],
                                        ceiling(bound,15),ceiling(bound/actual,7)))))
    caps["worst_ratio"] = [worst[1],ceiling(worst[0],9)]
    (HERE/"transition.csv").write_bytes(("\n".join(lines)+"\n").encode("ascii"))
    (HERE/"caps.json").write_bytes((json.dumps(caps,indent=2)+"\n").encode("ascii"))
    print(json.dumps(caps,indent=2))


if __name__=="__main__":
    main()
