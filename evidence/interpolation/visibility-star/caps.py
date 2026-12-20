"""Rational certificates. All exp(-x) bounds here use signed Taylor remainders."""
from fractions import Fraction as F
from pathlib import Path
import json

import verify
from bounds import expo,ceiling

HERE=Path(__file__).resolve().parent
m=249
l=m-2
M=m-1
T=F("1.006")
KL=F(300,499)
upper_gap=F(".000144")


def raw_gain():
    # For a fractional power (m-2)/2 use exact square-root enclosures.
    from math import isqrt
    def sqrt_interval(x):
        n=10**25
        k=isqrt((x*n*n).__floor__())
        assert F(k*k,n*n)<=x<F((k+1)**2,n*n)
        return F(k,n),F(k+1,n)

    L=F(l,2)
    lo,hi=F(".3717770547"),F(".3717770549")
    def q(z):
        a,b=sqrt_interval((1+z/L)**l)
        low,high=expo(T)
        return 1-b*high,1-a*low
    def sign(z,w):
        return (1-z)*w*w/(1+w/L)-z*z

    q1,q2=q(lo)
    q3,q4=q(hi)
    assert q2>=q1>q4>=q3>0 and q(1)[0]>0
    assert sign(lo,q1)>0>sign(hi,q4)
    cap=KL/L*hi*q2/(lo+q2)/sqrt_interval((1+lo/L)**m)[0]
    assert cap<F(".000695013")
    # The two negative-leaf branches.
    assert expo(T)[0]>F(1,3)
    assert F(1,m-1)*(1-(1-F(2,m))/3)<F(1,m)
    assert KL/(8*L)<cap and KL/(8*l*(1-F(1,m))**2)<cap/2
    return cap


def gap_lower_center():
    # Pair and complementary thresholds. Both factors in the small-q case
    # are less than one, even with the coarsest allowable b.
    b=F(1,l)
    eps=F(1,(l-1)**2)
    assert F("1.98")*(1+b)<2-eps
    assert F("1.98")<(1-2*b)*(2-eps)
    assert m*b+F(".02")<2/(1+b)
    factor=KL/(m-F(".02"))
    pos=factor*expo(F(1))[1]/m
    neg=factor*(1-F(1,m))**l/m
    assert pos<neg<F(".000003589082")
    return neg


def gap_upper_center(positive,robust=False):
    # On the second interval the cost cap binds, and a supporting line
    # gives the claimed strict sign.
    size,cap=M,upper_gap
    if positive and not robust:
        alpha,beta,mu=F(M,l),F(M-2,l),F(1)
        t,w=F(".45332"),F(".42")
    elif not robust:
        alpha=beta=F(m,l)
        mu=1+F(1,l)+F(1,2*M)
        t,w=F(".45337"),F(".42")
    elif positive:
        alpha=F(2*M,3*l)
        beta=alpha-F(2,l)
        mu=F(1)
        t,w=F(".43064"),F(".35")
    else:
        size=2*l+1
        alpha=beta=F(2*size*m,3*l*M)
        mu=F(1)
        t,w=F(".47354"),F(".45")
    if robust:
        cap=F(".00010134")
    assert 1/expo(T)[0]-1 < F(7,4)
    assert F(m,l)*F(7,4)/2<1
    assert expo(T)[0]-F(2,l)>F(".35")
    assert F(1,l)*(1/F(".35")-1)<1
    A=KL*alpha/(2*size)
    assert 1-mu*w>F(1,2) and mu*T<2
    # d/dw log[w*exp(-mu*w)/(1+w+sqrt(2*beta*w))] is positive
    # since w*(1+sqrt(2*beta*w)/(2w))/(1+w+sqrt(...)) < 1/2.
    p=1-expo(T-w)[0]
    assert beta*p*p<2*w*(1-p)**2
    # Upper-bound the unrestricted optimum by comparison after squaring.
    ratio=A*w*expo(mu*w)[1]/cap-(1+w)
    assert ratio>0 and ratio**2<2*beta*w

    # Upper/lower values of exp(t-T) and exp(-mu*t).
    a,b=expo(T-t)
    d,e=expo(mu*t)
    qlo,qhi=1-b,1-a
    R=t/qhi+1+beta*(1/b-1)/2
    lower=cap*R-A*t*e
    slope_lo=cap*(1/qhi+t*a/qhi**2-beta/(2*a))-A*(1-mu*t)*e
    slope_hi=cap*(1/qlo+t*b/qlo**2-beta/(2*b))-A*(1-mu*t)*d
    assert 0<slope_lo<=slope_hi
    assert lower+(w-t)*slope_hi>0 and lower+(T-t)*slope_lo>0
    return dict(tangent_at=str(t),split=str(w),size=size,alpha=str(alpha),beta=str(beta),mu=str(mu),
                tangent_left_floor=int((lower+(w-t)*slope_hi)*10**15),
                tangent_right_floor=int((lower+(T-t)*slope_lo)*10**15))


def stability(rows):
    eps=F(1,(l-1)**2)
    slop=(1+eps)*(1+2*eps)
    b=F(1,l)
    assert F(".99")*(1+b)<1 and F(".99")<1-2*b
    assert slop*(3-eps)>=3*(1+eps)
    assert m*b+F("1.01")<1+2/(1+b) and m*b+F(".35")<2/(1+b)
    high=F(".00010134")
    caps=[]
    for ranked in (False,True):
        zeta=F("1.65" if ranked else ".99")
        factor=KL*slop/(3*(l+zeta))
        pos=factor*expo(F(1))[1]/(m if ranked else m-1)
        neg=factor*(1-F(1,m))**l/m
        assert pos<neg
        caps.append(neg)
    assert caps[0]<F(".0000012012") and caps[1]<F(".00000119801")
    results=[]
    for name,cap in zip(("lower-stability","lower-ranked","upper-stability"),caps+[high]):
        row=rows[name]
        values=[F(row["leaf_above_threshold"][0]), F(row["gap"][0])]
        if name!="lower-stability":
            values.append(F(row["leaf_below_full"][0]))
        v=min(values)
        assert F(".996")*cap<v<cap
        results.append(dict(name=name,lower=ceiling(v,18),ceiling=ceiling(cap,18),
                            relative_gap_cap=ceiling(1-v/cap,12)))
    assert v>84*caps[0]
    return results


def tradeoff(upper,lower_margin):
    # Negative leaves. The extra charge from shifting h to h+j*g is
    # controlled by the already established gap inequalities.
    eps=F(1,(l-1)**2)
    lower_neg=KL/(8*l*(1-F(1,m))**2)/(1-l*eps/(1-eps))
    assert lower_neg+eps*lower_margin<upper/2
    assert 1-expo(T)[0]<F(".64")
    assert F(m-3,l)/(1-F(1,m))<1
    # z*exp(-.68*z)/(1+sqrt(z))^2 <= 1/(4*sqrt(1.36*e)).
    assert expo(F(1))[1]/(16*F("1.36"))<F(".131")**2
    upper_neg=2*KL*F(".131")/l
    assert upper_neg+3*F(".64")*upper_gap/(2*M)<upper
    # Positive leaves. Unused exponential factor pays the rounding from
    # 1+P or 1+P+P^2 to respectively 2 and 3.
    assert lower_margin<upper/2 and 3*upper_gap<upper
    return dict(negative_leaves_lower_center=ceiling(lower_neg+eps*lower_margin,18),
                negative_leaves_upper_center=ceiling(upper_neg+3*F(".64")*upper_gap/(2*M),18))


def main():
    assert __debug__
    rows={a["name"]:a for a in json.loads((HERE/"witnesses.json").read_text("ascii"))}
    high=raw_gain()
    bounds={"lower-endpoints":high/2,"upper-endpoints":high,
            "lower-separation":gap_lower_center(),"upper-separation":upper_gap}
    out={"upper_gap_curves":[gap_upper_center(True),gap_upper_center(False)],
         "stability_curves":[gap_upper_center(True,True),gap_upper_center(False,True)],
         "stability":stability(rows),
         "tradeoff":tradeoff(high,bounds["lower-separation"]),"results":[]}
    for name,cap in bounds.items():
        key="gain" if name.endswith("endpoints") else "gap"
        lower=F(rows[name][key][0])
        assert lower<cap and lower/cap>F(".997")
        out["results"].append(dict(name=name,lower=str(rows[name][key][0]),
                                   ceiling=ceiling(cap,18),relative_gap_cap=ceiling(1-lower/cap,12)))
    assert F(rows["upper-separation"]["gap"][0])>40*bounds["lower-separation"]
    assert F(rows["upper-endpoints"]["gain"][0])>F("1.996")*bounds["lower-endpoints"]
    print(json.dumps(out,indent=2))
    (HERE/"caps.json").write_bytes((json.dumps(out,indent=2)+"\n").encode("ascii"))


if __name__=="__main__":
    main()
