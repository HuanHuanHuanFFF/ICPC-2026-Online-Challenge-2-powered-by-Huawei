"""Exact integer consequences for a third winner at the global extremum."""
from pathlib import Path
from fractions import Fraction as F
import sys,json
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
from bounds import nexp,show

L,H,M=10118764,3408073460267,1171086248851
D=H-L
P,N,W,Q=499000,55994284,48401088,6094284
G0=1498912
w=F(16631545,W)
a=F(M-L,D)
b=F(171466,P)
alpha=(b-w)/(b-a)
beta=F(499,500)
eta=F(D,H)
q=1-F(W,N)


def residual(x,y):
    ell=q+(1-q)*(alpha*x+(1-alpha)*y)
    value=nexp(eta*(1-x)+beta*(1-y))
    return value[0]-ell,value[1]-ell


def both(v,n=20):
    return show(v,v,n=n)


def universal():
    assert alpha==F(3408063341503,4479508594128)
    assert alpha*a+(1-alpha)*b==w
    assert (M-L)*W-16631545*D==-17177479
    assert 171466*W-16631545*P==8
    # Both cuts are strictly on the side F < 0.
    x,y=F("0.093846754175286497"),F("0.796716762559873406")
    eps=F("1e-9")
    assert residual(eps,0)[1]<0 and residual(1,0)[1]<0
    assert nexp(eta*(1-eps)+beta)[1]<q+F(1,N)
    assert F(397561,P)<y<F(397562,P)
    assert all(residual(k,h)[1]<0 for k in (0,1) for h in (F(1,P),y))
    assert residual(x,1)[1]<0 and residual(1,1)==(0,0)
    assert residual(0,y)[1]<0
    # The positive region lies strictly to the left of the chord (0,y),(x,1).
    loss1=Q+100*P*y-N*nexp(eta+beta*(1-y))[1]
    loss2=Q+100*P-N*nexp(eta*(1-x))[1]
    assert min(loss1,loss2)>29033692
    assert x*D<319835682624
    gmin=G0+W*(1-alpha)*F(397562,P)
    gmax=N*nexp(eta*(1-x))[1]-Q
    assert int(gmin)==10722482 and int(gmax)==16531701
    assert 16531701<18130457
    assert F(397562,500000)>F(M,H)+F(171466,500000)
    # For the minimum-risk exposed word on the low-cost face.
    ceiling=N*nexp(eta+beta*(1-F(397562,P)))[1]-Q
    assert int(ceiling)==10722485
    area=F(1,1)-y
    # For b<1, one risk tick already makes the cost bound much smaller.
    max_money=(F(16531701-G0,W)-(1-alpha))*D/alpha
    assert x*(1-F(1,P)/area)*D<max_money
    lim=int(max_money)
    assert lim<max_money
    actual_floor=G0+W*((1-alpha)+alpha*lim/D)
    assert actual_floor<16531701 and actual_floor+W*alpha/D>=16531701
    return {"alpha":str(alpha),"alpha_decimal":both(alpha),
            "integer_gain":[int(gmin)+1,int(gmax)],"risk_min":397562,
            "cost_increment_upper":lim,"max_cost":lim+L,
            "loss_hundreds_lower":show(min(loss1,loss2),min(loss1,loss2))[0],
            "unique_to_third_edges_min":291,"unique_cold_edges_min":263,
            "minimum_cost_risk_corner_gain":[int(gmin)+1,int(ceiling)]}


if __name__=="__main__":
    print(json.dumps(universal(),indent=2))
