"""Rational checks for the fee lower bound and saturated-endpoint score upper bound."""
from fractions import Fraction as F
import json

M,H=50000,10000
T=F(867839,187134800000)
K=49900
D0=F(998,1000)
SCALE=10**26


def show(x,ceil=False):
    i=-((-x*SCALE)//1) if ceil else (x*SCALE)//1
    return f"{i//SCALE}.{i%SCALE:026d}"


def corners():
    assert T==F(1,8*M)+F(8*M+2,M*3742696)
    cap=F(4638,10**9)
    assert T<cap
    assert 5000000/(1-F(9999,2)*cap)<5120000
    assert 4/(M*cap**2)>3710000
    assert 4>5120000*M*F(3952,10**9)**2
    z=9999*(cap-F(3952,10**9))/(2-9999*cap)
    assert F(371,500)*(F(2,499)-z)>F(36,100000)
    for y,lower in ((4,F(1,10)),(7,F(0))):
        slope=(cap-lower/M)*F(499,2*y-1)
        assert slope<F(2,10000)
        assert 2-9999*cap-slope*9999>F(7,100)
    def discrepancy(r,t,p,y):
        # t rightmost entries at cap p. One preceding residual if t<r.
        assert t<=r and 0<=1-t*p<=p and (t<r or t*p==1)
        weights=([F(0)]*(r-t-1)+[1-t*p] if t<r else [])+[p]*t
        c=sum(u*(2*(r-i)-1) for i,u in enumerate(weights))
        sample=sum(u*max(0,y-i) for i,u in enumerate(weights))
        phi=10001*y+9999*sample
        return c+2*r*p/M - (T-p/M)*F(499,2*y-1)*phi
    # W>3710000, W<=20000 b + 9999 Z. Divide by the known small Z/W.
    assert (1-z)*3710000 > 184*20000
    tested=[]
    for t in range(4,250):
        y=4 if t<=9 else 7
        r=t+1
        first = F(1,r)
        if r==8:
            first+=F(1,8*400000)
        left=discrepancy(r,t,first,y)
        right=discrepancy(r,t,F(1,t),y)
        assert min(left,right)>0
        tested.extend((left,right))
        if t!=8:
            uniform=discrepancy(t,t,F(1,t),y)
            assert uniform>0
            tested.append(uniform)
    assert discrepancy(9,8,F(1,8),4)>0
    slack=discrepancy(8,8,F(1,8),4)
    assert -F(8,10**8)<slack<0
    assert F(7,100*400000)+slack>0 and F(1,400000)+slack>0
    assert F(16,100000)+slack>0
    price_limit=F(499,7)*(40004+9999*F(10,8))
    assert price_limit*8//1==3742696*8
    return {"fee_ratio":str(T),"price_grid_limit":str(price_limit),
            "y4_y7_tests":len(tested),"positive_endpoint_min":str(min(tested)),
            "exception_r8_slack":str(slack),"upper_9999Z_over_W":str(z)}


def exp_minus(x):
    assert 0<=x<=3
    term=total=F(1)
    for i in range(1,52):
        term=term*(-x)/i
        total+=term
        if i==50:
            high=total
    return total,high


def log_ratio(q):
    # log((K+q)/q), via 2 atanh(K/(K+2q)).
    x=K/(K+2*q)
    assert F(0)<x<F(4,5)
    term=x
    total=F(0)
    for j in range(180):
        total+=2*term/(2*j+1)
        term*=x*x
    upper=total+2*term/(361*(1-x*x))
    unit=10**35
    return F(total*unit//1,unit),F(-((-upper*unit)//1),unit)


def gap_interval(q,dlo,dhi,balanced):
    y=q/(q+K)
    assert F(19,10)<dlo<=dhi<2
    assert 0<1/dhi-q/K<=1/dlo-q/K<1
    leading_low,leading_high=(exp_minus(T*(dhi-D0))[0],exp_minus(T*(dlo-D0))[1])
    factor_low,factor_high=(exp_minus(1-dlo*q/K)[0],exp_minus(1-dhi*q/K)[1])
    low_base,high_base=(y,y) if balanced else exp_minus(dlo)
    lower=100*leading_low*((1-y)*factor_low/dhi-high_base)
    upper=100*leading_high*((1-y)*factor_high/dlo-low_base)
    return lower,upper


def score():
    # Fixed positive margins in both monotonicity proofs.
    e1=exp_minus(F(1))
    e2=exp_minus(F(2))
    assert 1/e2[0]<F(74,10) and exp_minus(F(3))[0]>F(1,21)
    assert 1/D0-exp_minus(D0)[0]/(1-exp_minus(D0)[0]) < F(42,100)
    assert F(1,2)-e2[1]/(1-e2[1]) > F(34,100)
    assert F(34,100)*D0*(1-F(42,100)*F(22,10))/21 > T
    assert e2[0]-e1[1]/F(19,10)**2 > T
    dmax=D0+1/(1+T)
    qlo,qhi=F(7828361,1000),F(7828362,1000)
    assert qlo/(K+qlo)<exp_minus(dmax)[0]<exp_minus(dmax)[1]<qhi/(K+qhi)
    dlo,dhi=log_ratio(qhi)
    assert F(19,10)<dlo<dhi<dmax
    lo=gap_interval(qlo,dmax,dmax,False)
    hi=gap_interval(qhi,dlo,dhi,True)
    assert lo[1]<hi[0] and hi[1]<F("8.213910942028289")
    return {"max_span":show(dmax,True),"q_plus_span":[show(dlo),show(dhi,True)],
            "q_minus_upper":show(lo[1],True),
            "q_plus_bound":[show(hi[0]),show(hi[1],True)]}


if __name__=="__main__":
    print(json.dumps({"fee":corners(),"score":score()},indent=2))
