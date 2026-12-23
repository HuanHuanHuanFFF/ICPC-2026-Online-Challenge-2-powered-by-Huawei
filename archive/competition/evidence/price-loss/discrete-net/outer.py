"""Exact arithmetic for a fixed list of ordinary prices. See README.md."""
from fractions import Fraction as F
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from bounds import continuous, nexp, show

L0, H0 = 10120013, 3408509470013
D0 = H0 - L0
rho = F(L0,H0)
beta = F(".998")
eta0 = 1-rho
t0 = beta+eta0
p = F("1e-12")
pc = F(".43262995856937387962")
ql, qh = nexp(t0)
wl = continuous(rho,t0)[1][0]
wh = continuous(rho,t0-252*p)[1][1]
upper = continuous(rho,t0)[0]
CAP = (10118764,3408073460267,1171086248851)
lit = nexp(F(CAP[2],CAP[1])+F(171466,500000))
hi = nexp(1+beta)
cap = (100*(F(24224741,55994284)*lit[0]-hi[1]),
       100*(F(24224741,55994284)*lit[1]-hi[0]))
omega = (F("2.712"),F(".36915"))
scale = 10**12


def mesh():
    # Distance from pc in units of 10^-12. Round the outward step down.
    def tail(y,A,B,sign,end):
        x = pc+sign*y*p
        while x!=end:
            step = (1000*(A*y-243)/B)//1
            assert step>0
            y += F(step,1000)
            x = pc+sign*y*p
            if sign*(x-end)>0:
                x = end
            yield x
    left = list(tail(15,F("18.9"),F("10.4"),-1,F(".22")))
    central = [pc+F(21*i-75,5)*p for i in range(11)]
    right = list(tail(27,F("10.6"),F("20.3"),1,F(".64")))
    prices = left[::-1]+central+right
    assert prices == sorted(set(prices))
    return prices, [len(left),len(central),len(right)]


def check_mesh():
    assert 0<upper[1]-cap[0]<F("242.12")*p
    assert pc-F("1e-20")<(1-qh)/t0<(1-ql)/t0<pc+F("1e-20")
    assert upper[0]/(pc+F("1e-20"))>F("18.9")
    assert 100*F(".22")*nexp(F(1))[1]<cap[0]
    assert nexp(F(".446"))[0]>F(".64")
    assert 100*(1-F(".64")*(1+F(".446")))<cap[0]
    assert (1-nexp(F(".95"))[1])/F(".95")>F(".64")
    for j in range(2000):
        x, y = F(j,1000), F(j+1,1000)
        ex = nexp(x)[1]
        assert (2-x)*(100*y*ex-F("18.9"))/2<F("10.4")
        assert y*(100*(2-x)*ex-F("10.6"))/2<F("20.3")
    x,y = F(".5857"),F(".5858")
    assert (2-x)**2>2>(2-y)**2
    assert 100*y*(1-x/2)*nexp(x)[1]<F("23.2")
    assert F("242.12")+F("4.2")*F("23.2")<340
    # w(t) decreases, a(t)=tw(t) increases. Enclose g' and -p' separately.
    records = []
    for j in range(1050):
        a,b = F(950+j,1000), F(951+j,1000)
        la,ua = nexp(a)
        lb,ub = nexp(b)
        w = F(1,a)-la/(1-la)
        x = 1-a*ua/(1-ua)
        y = 1-b*lb/(1-lb)
        gp = nexp(b+y)[0]*(1/nexp(x)[1]-1-w*w*(1/lb-1))
        g = nexp(x)[1]*(1-lb)/a-lb
        minus = (1-(1+b)*lb)/a**2
        derivative = 100*nexp(2*rho)[0]*(gp-g*rho/eta0)/minus
        assert gp>0 and g>0 and derivative>F("10.6"), (j,float(derivative))
        records.append(derivative)
    prices, counts = mesh()
    return dict(bound=show(*cap,n=35),ordinary_counts=counts,
                right_derivative_lower=show(min(records),min(records),8)[0],
                prices=[str(x) for x in prices])
