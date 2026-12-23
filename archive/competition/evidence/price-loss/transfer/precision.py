"""Only for the peak joint extremum. Outward rational certificate."""
import json
from fractions import Fraction as F
from bound import logratio,nexp,show,K,R,mul,scale,diff
from reserve_check import sharper


def verify():
    j,m=58081,99799
    threshold=F("4.827532331747")
    cert,cap=sharper(m,j)
    l,h=logratio(j)
    radius=F(1,10**10)
    left,right=l-radius,h+radius
    x=F(j,K)
    # F'/F>1/(e^t-1). Subtracting 1/7 still leaves >0.42 near t_*.
    assert nexp(h)[0]/(1-nexp(h)[0])-F(1,7)>F(".42")
    smaller=cap[1]*nexp(F(".42")*radius)[1]
    assert smaller<threshold
    # Earlier j. Check H increasing on the slightly extended range.
    c=F(K,m)
    a=F(j-1+K,K+m)
    slope=nexp(c)[0]-nexp((1-a)*(1+left))[1]/(a*(1+left))*(1-a+1/(1+left))
    early=100*(nexp((1-a)*(1+c))[1]/(a*(1+c))-nexp(c)[0])
    assert a*(1+left)>1 and slope>0 and early<threshold
    # At and to the right of J, relax the max to the low endpoint only.
    def low(t,u):
        return 100*(nexp(1-u*t)[1]/t-u)/(1+u)
    assert right<c
    # Keep the base fee factor for the upper-span comparison.
    lowcost=(l-R)/450000+F(2250001,10**15)
    bigger=low(right,x)*nexp(lowcost)[1]
    assert bigger<threshold
    deficit=F(1,10**8)
    assert F(j,1)/(K-F(1,500))>x+deficit and F(j+1,K)>x+deficit
    assert left*(1+x)>1 and right*(x+deficit)<1
    reduced=low(left,x+deficit)
    assert reduced<threshold
    assert left>R
    # Replacing R by R-1/N leaves the Z kink fixed.
    delta=F(1,500000)
    assert 9<(l-R+delta)*10**15/450000**2<(h-R+delta)*10**15/450000**2<10
    miss=cap[1]*nexp(delta/450000)[1]
    assert miss<threshold
    # If the champion loses one milli-unit of gain relative to its risk:
    noncollinear=cap[1]*nexp(F(1,50000000))[1]
    assert noncollinear<threshold
    Xlo,Xhi=499000/right,499000/left
    assert F("498998.5045")<Xlo<=Xhi<F("498998.5048")
    d=F("0.4952")
    # A high endpoint at risk 499000 has fee at most B, and when D is
    # this large its actual low-end scale must be close to 1.
    assert nexp(F(".001"))[1]*low(left,x)<threshold
    high=100*nexp(right+F(".001"))[0]
    assert threshold+high>F("41.56")
    tax=d*d/(2*499000**2)
    discrepancy=F("41.56")*tax/(1+tax)
    final=cap[1]-discrepancy
    assert final<threshold
    def upper(v):
        return show(v,v,22)[1]
    return {"target":str(threshold),"upper_if_t_too_small":upper(smaller),
            "upper_if_t_too_large":upper(bigger),"upper_if_earlier":upper(early),
            "upper_if_not_full_gain":upper(reduced),"upper_if_one_risk_missing":upper(miss),
            "upper_if_not_collinear":upper(noncollinear),"X_if_remaining":show(Xlo,Xhi),
            "integer_loss_at_least":show(discrepancy,discrepancy)[0],
            "integer_bound":upper(final)}


if __name__=="__main__":
    print(json.dumps(verify(),indent=2))
