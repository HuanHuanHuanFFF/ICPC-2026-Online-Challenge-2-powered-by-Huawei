"""Three grid upper bounds and the original markers' fixed-primitive obstruction."""
from pathlib import Path
from fractions import Fraction as F
import json
import sys
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from bounds import show,nexp,continuous,diff,mul,scale,up,down,fees

K=99800
R=F(499,500)
RHO=F(10120013,3408509470013)
S=RHO/(1-RHO)


def logratio(j):
    # log(1+99800/j) = 2 atanh(v).
    v=F(K,K+2*j)
    L=176
    s=sum(2*v**(2*i+1)/(2*i+1) for i in range(L))
    end=s+2*v**(2*L+1)/((2*L+1)*(1-v*v))
    assert end-s<F(1,10**40)
    return down(s),up(end)


def grid(m,j):
    a=F(j-1+K,K+m)
    cap=F(K,m)
    x=F(j,K)
    l,h=logratio(j)
    assert h<cap<2 and j<m and a*(1+l)>1
    assert logratio(j-1)[0]>cap
    # Cusp F(T*) using T* in [l,h] and x exactly j/K.
    cusp=scale(100,diff((nexp(1-l*x)[0]/(h*(1+x)),nexp(1-h*x)[1]/(l*(1+x))),
                        (x/(1+x),x/(1+x))))
    # Earlier j are dominated by the high endpoint for the purpose of this bound.
    def part(t):
        return scale(1/(a*(1+t)),nexp((1-a)*(1+t)))
    slope=nexp(cap)[0]-part(l)[1]*(1-a+1/(1+l))
    early=scale(100,diff(part(cap),nexp(cap)))
    assert slope>0 and early[1]<cusp[0]
    adj=mul(cusp,(nexp(S*max(h-R,0))[0],nexp(S*max(l-R,0))[1]))
    return {"m":m,"j":j,"T_c":show(cap,cap),"T_star":show(l,h),
            "Hprime_lower":show(100*slope,100*slope,15)[0],
            "H_cap":show(*early),"F_cap":show(*continuous(F(0),cap)[0]),
            "F_star":show(*cusp),"native_upper":show(*adj)}


def verify():
    assert fees()[1][0]==RHO
    def beta(t):
        l,h=nexp(t)
        return t*l/(1-l),t*h/(1-h)
    assert beta(F(5,4))[0]>F(501,1000)
    assert beta(F(2))[0]>F(31,100)
    assert beta(R)[1]<F(3,5)
    assert nexp(F(3))[0]>F(49,1000)
    assert S<F(3,10**6)
    assert F(49,1000)*F(2,5)*F(1,1000)>S
    ratio=F(97737742918,798400000)
    start=continuous(F(0),R)[0]
    assert ratio*start[0]>100
    return {"original_markers":{"ratio":show(ratio,ratio),"without_fee_limit":show(*start),
             "cap_at_max_budget":show(*continuous(F(97737742918,10**15),R+F(798400000,10**15))[0])},
            "grid":[grid(*p) for p in ((99799,58081),(99800,58082),(49950,15657))]}


if __name__=="__main__":
    print(json.dumps(verify(),indent=2))
