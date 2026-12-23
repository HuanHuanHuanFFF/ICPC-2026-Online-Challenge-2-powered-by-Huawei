"""Check outward numerical inequalities in INVERSE.md. All constants are rational."""
from fractions import Fraction as F
import json

from bounds import continuous,nexp,show

rho=F(10120013,3408509470013)
beta=F('.998')
T=1+beta
t0=T-rho
D=F('8.213927')
eps=F('.000000409495')
q=F('.00000026')
u0=(1-q)*rho
s0=F('1.99799677')
u1=T-s0
w0=F('.343523')
w1=F('.343718')


def bounds():
    # Coarse restrictions, all before the Taylor estimates below.
    assert continuous(rho,t0)[0][1]<D+eps
    assert continuous(u0,beta+(1-q)*(1-rho))[0][1]<D
    assert continuous(u0,s0)[0][1]<D
    assert 100*49900*continuous(F(0),T)[0][1]/(100*(1-nexp(T)[1])*D)<57729
    assert 100*continuous(F(0),T)[0][1]/100>D
    g0=continuous(F(0),s0)[0][0]/100
    g1=continuous(F(0),t0)[0][1]/100
    lo=continuous(F(0),t0)[1][0]
    hi=continuous(F(0),s0)[1][1]
    # g'(s) = exp(-s-a)[exp(a)-1-w_s^2(exp(s)-1)].
    a0=s0*lo
    a1=t0*hi
    gp=nexp(t0+a1)[0]*(1/nexp(a0)[1]-1-hi**2*(1/nexp(t0)[0]-1))
    coef_B=100*nexp(u1)[0]*(g0+gp)
    coef_H=100*nexp(u1)[0]*((1-rho)*gp-rho*g1)
    assert coef_B>F('9.80') and coef_H>F('1.59')
    # The two products below are the height of the entire majorant, and its
    # nonnegative term that multiplies 1-(1+x)exp(-x), respectively.
    acoef=100*nexp(u1+a1)[0]*(1-nexp(s0)[1])/t0
    assert acoef>F('21.77')
    x=F('.0001941')
    assert acoef*x*x*(1-x)/2>eps
    assert lo-x/s0>w0 and hi+x/s0<w1
    k0=D/(D+eps)
    eta0=k0*nexp(t0)[0]
    assert eta0>F('.135') and nexp(s0)[1]<F('.136')
    assert D+100*nexp(T)[0]*k0>21
    assert D>F('8.21')
    coef_S=100*nexp(u1+w1*t0)[0]
    assert coef_S>50 and coef_S*eta0>F('6.76')
    # Shape of the exponential chord on [0,s].
    phi=F('.341')
    assert (1/nexp(s0/2)[1]-1)**2*phi>1
    H1=eps/F('1.59')
    assert H1<F('.000000258')
    assert H1*t0/(F('.000002')-H1)<F('.30')
    # Largest ratio contribution to c-E/beta-rho(1-w).
    amp=F('1.30')
    plus=max((1-w0)/F('9.80'), (1+amp/beta)*phi/F('6.76'),1/F('21'))
    minus=max((w1+(1-w0)*rho)/F('1.59'),(1+1/beta)*phi/F('6.76'),1/(21*beta))
    off_lo=(1-w1)*rho-minus*eps
    off_hi=(1-w0)*rho+plus*eps
    assert off_lo>F('.000001860') and off_hi<F('.000001997')
    minimum=(w0-amp*phi*eps/(F('6.76')*beta))*499
    maximum=(w1+max(phi/F('6.76'),F(1,21))*eps/beta)*499
    assert minimum>F('171.417') and maximum<F('171.516')
    # Normalized quality lies in a strip narrower than three milligains.
    ell=nexp(t0)
    assert w1+(1-w1)*F('.136')<F('.434')
    assert (1-ell[0])/beta<F('.867')
    qplus=max((1-w0)*F('.136')/F('1.59'),
              (F('.867')*amp*phi-F('.135'))/F('6.76'))
    qminus=max(F('.434')/F('8.21'),F('.867')/21,
               (F('.136')+F('.867')*phi)/F('6.76'),F(1,50))
    assert qplus<F('.057') and qminus<F('.064')
    assert F('.121')*eps*57729<F('.003')
    # The given example is tested against the necessary strip.
    risk=F(171468,499000)
    fee=F(1146778543328,3337294443328)
    qual=F(24968483,57712944)
    assert off_lo<fee-risk<off_hi
    assert -qminus*eps < qual-(risk+(1-risk)*ell[1])
    assert qual-(risk+(1-risk)*ell[0]) < qplus*eps
    return {'g_prime_lower':show(gp,gp),'weight_bounds':[str(w0),str(w1)],
            'lower_multipliers':[show(a,a,9) for a in (coef_B,coef_H,coef_S,coef_S*eta0)],
            'cost_risk_offset':show(off_lo,off_hi),'risk':show(minimum,maximum),
            'loss_allowance':str(eps),'shape_ratios':[show(qplus,qplus),show(qminus,qminus)],
            'milligain_width_upper':show(F(0),F('.121')*eps*57729000),
            'sample_offset':show(fee-risk,fee-risk),
            'sample_prediction':show(*(F(57712944,1000)*(risk+(1-risk)*e)-F(7812944,1000) for e in ell))}


if __name__=='__main__':
    print(json.dumps(bounds(),indent=2))
