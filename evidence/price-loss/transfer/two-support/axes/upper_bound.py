"""Check the sharp upper fee and both endpoint fibre sizes with rational bounds."""
from lower_bound import MIN
from support import D,L,N,P,Q,W,G0,residual,eta,beta,nexp,show
from fractions import Fraction as F
from menus import range_at
import json

MAX=319578000111
GRID=((MIN,480793,481000),(MAX,498952,499000))


def high():
    # I=640 is compulsory above the threshold. V' is nonnegative.
    unit=500000000
    maxV=87*(13+4)+2*(12+1+4)
    maxTerms=13*100000+10000*(2*487+5*56)
    menu=319835610552
    assert 639*unit+maxV<MAX
    assert 641*unit-870000*486-maxTerms>menu
    assert 640*unit-870000*173-maxTerms>menu
    x=F(".093846754175286497")
    y=F(".796716762559873406")
    # Exclude all r<=498951 at or above the high fee in a single rectangle.
    rect=[residual(a,b) for a in (F(MAX,D),x) for b in (y,F(498951,P))]
    assert all(hi<0 for lo,hi in rect)
    # The first hot job has >=485 cold successors, and F1>=174.
    assert 485+174>640
    assert 640*unit-870000*485-(50000-87)+24==MAX
    bound=show(*(z*N-Q for z in nexp(eta*(1-F(MAX,D)))))
    assert range_at(MAX,P)==(16528918,16529991)
    return {"max_price_extra":MAX,"max_fee":MAX+L,"max_hot_before_cold":640,
            "at_high_fee_risk_min":498952,"max_gain_before_floor":bound,
            "unused_at_boxes":[show(-b,-a)for a,b in rect]}


def grid():
    out=[]
    for cost,first,last in GRID:
        rows=[]
        for r in range(first,last+1):
            lo,hi=range_at(cost,r)
            assert lo<=hi
            if rows:
                assert rows[-1][1]<lo and rows[-1][2]<hi
            rows.append([r,lo,hi])
        gmin,gmax=rows[0][1],rows[-1][2]
        # Even outside the feasible subset the four normals point correctly.
        assert 0<F(cost,D)<F(gmin-G0,W)<=F(gmax-G0,W)<F(first,P)<=1
        gamma=(F(gmax-G0,W)-F(cost,D))/(F(first,P)-F(cost,D))
        assert (eta+beta)*gamma<beta
        out.append({"fee":cost+L,"first":rows[0],"last":rows[-1],
                    "risk_count":len(rows),"joint_size":sum(r-l+1 for _,l,r in rows)})
    return out


if __name__=="__main__":
    print(json.dumps({"high":high(),"endpoints":grid()},indent=2))
