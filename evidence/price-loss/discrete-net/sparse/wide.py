"""The wide middle gap. All quantities in this file are exact rationals."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from outer import (F,p,pc,t0,eta0,beta,omega,rho,nexp,continuous,upper,cap,hi,ql,qh,wl,
                   check_mesh,mesh,CAP)
from net import specs, filter_rows
from grid import grid

qn,qp = ql-39*p,qh+150*p
dt = 930*p
t1 = t0-dt
wh2 = continuous(rho,t1)[1][1]
U = 1250*p
h = F("1.08e-5")


def fixed():
    def tail(y,A,B,side,end):
        x = pc+side*y*p
        while x!=end:
            step = (1000*(A*y-F("242.2"))/B)//1
            assert step>0
            y += F(step,1000)
            x = pc+side*y*p
            if side*(x-end)>0:
                x = end
            yield x
    left = list(tail(3000,F("18.9"),F("10.4"),-1,F(".22")))
    right = list(tail(27,F("10.65"),F("20.2"),1,F(".625")))
    out = left[::-1]+[pc-3000*p,pc+16*p,pc+27*p]+right
    assert (len(left),len(right))==(18,58)
    assert out==sorted(set(out))
    angles = [item for j,item in enumerate(specs()) if j not in (0,13)]
    angles.append((1,F(".86439337272442822623")/(eta0+beta/omega[1]-66*p)))
    assert len(angles)==20
    return out,angles


def first():
    ordinary = check_mesh()
    assert F(ordinary["right_derivative_lower"])>F("10.65")
    for j in range(2000):
        x,y = F(j,1000),F(j+1,1000)
        assert y*(100*(2-x)*nexp(x)[1]-F("10.65"))/2<F("20.2")
    assert nexp(F(".47"))[0]>F(".625") and 100*(1-F(".625")*F("1.47"))<cap[0]
    # Discretization forces the top endpoint to be saturated before we
    # charge the near-full excess on the left.
    floor = upper[0]-71000*p
    assert F("242.12")+3016*F("23.2")<71000
    assert upper[1]*F(99899999,99900000)<floor
    assert continuous(rho,t0-F("2e-6"))[0][1]<floor
    assert continuous(F(0),F("1.99"))[0][1]<floor
    assert continuous(F(".001"),t0)[0][1]<floor
    t = F("1.99")
    w = continuous(F(0),t)[1][1]
    coef = 100*nexp(F(".001")+t0*w)[0]*(1-nexp(t)[1])/t0
    assert coef>21 and coef*(1-F(".0001"))*F(".0001")**2/2>71000*p
    assert wl-F(".0001")/t>F(".343")
    assert 100*nexp(F(".001"))[0]*(1-F(".657")*nexp(t*F(".343"))[1])*t>130
    assert 100*nexp(F(1))[1]<F("36.8")
    assert 130*(10-F("1e-8"))>F("242.12")+26*F("36.8")
    assert F("242.12")+F("1.001")*max(26*F("36.8"),11*F("23.2"))<1250


def arc():
    tau, b0 = 790*p,128*p
    floor = upper[0]-U
    umin,umax = rho*(1-tau),rho+b0
    assert continuous(umin,t0-eta0*tau)[0][1]<floor
    assert continuous(umax,t0-b0)[0][1]<floor
    assert dt>b0+tau
    a0,a1 = wl*t1,wh2*t0
    dg = nexp(t0+a1)[0]*(1/nexp(a0)[1]-1-wh2**2*(1/nexp(t0)[0]-1))
    g0 = continuous(F(0),t1)[0][0]/100
    g1 = continuous(F(0),t0)[0][1]/100
    assert 100*nexp(umax)[0]*(dg+g0)>F("9.8")
    assert 100*nexp(umax)[0]*(eta0*dg-rho*g1)>F("1.59")
    coef = 100*nexp(umax+a1)[0]*(1-nexp(t1)[1])/t0
    assert coef>F("21.77") and coef*(1-h)*h*h/2>U
    assert coef*(1-h)*t1**2/2>F("43.4")
    wm,wp = F(".34361"),F(".34363")
    assert wl-h/t1>wm and wh2+h/t1<wp
    assert 100*(1-wp)*nexp(umax+t0*wp)[0]>F("32.9")
    assert 100*nexp(umax)[0]*(1-(1-wm)*nexp(t1*wm)[1])>F("66.8")
    assert ql-U/F("32.9")>qn and nexp(t1)[1]+U/F("66.8")<qp
    assert (1-qp)*49900000>43000000
    assert upper[1]+U+100*qp<F("21.78")
    assert (U+100*U/F("66.8"))/(100*hi[0])<240*p
    assert 52/(pc-10*p)<121
    assert (qp+(1-qn)*wp+52*p)/(pc-10*p)<F("1.001")
    assert 1250/F("21.77")<58
    assert 1/(1-dt)-1-dt<F("1e-18")
    assert F("242.12")+F("4.49")*F("21.78")<340


def planes(angles):
    eta = eta0-dt
    assert 128*p/eta<129*p and 790*p/eta<791*p
    for om in [*omega,F(1)]:
        assert F(".270")<eta/(eta+beta/om)<eta0/(eta0+beta/om)<F(".731")
    corner = F(".0002")
    assert qn+(1-qn)*F(".270")-nexp(beta)[1]>corner
    assert 1-(1-qn)*F(".731")-nexp(eta)[1]>corner
    assert min(eta,beta)**2*ql/2>F(".066")
    err = (1+240*p)/(1-791*p)-1+129*p+39*p
    assert err<F(".066")*(499000-1)/499000**2
    assert err<corner/2
    cut = F("9e-9")
    assert F(".066")*cut*(1-cut)>279*p
    assert nexp(t1)[1]*(1+240*p)/(1-cut)<qn+F(1,99900000)
    assert cut<F(1,99900000)
    assert F(".34363")+129*p<F(".344") and 1+791*p-F(".34361")<F(".657")
    for j in (0,1):
        adj = abs(beta*(1-1/omega[j]))*F(5000,499000*49900000)/p
        def center(c,q):
            return (eta0+beta/omega[j]-(1-q)/c)/p
        def clears(c):
            return (F(".344")*center(c,qp)<adj and
                    all(F(".657")*(vmax(q)-center(c,q))<adj for q in (qn,qp)))
        assert any(clears(c) for i,c in angles if i==j)
    assert F(5000,499000*43000000)/p<234
    assert (wl-h/t1-234*p)*499000>171462
    assert (wh2+h/t1+234*p)*499000<171470


def vmax(q):
    return (t0-(1-q)/(pc+27*p))/p
