"""Transfer of the extremal fee inequalities to an observed (not necessarily supporting) chord."""
from outer import (F, nexp, continuous, p, pc, ql, qh, wl, wh, upper, cap, hi,
                   L0, H0, D0, rho, eta0, beta, t0, omega)

Bmax, Hmin = H0+1000, 3407000000000
Rmin, Rmax = Hmin*p, Bmax*p
qmin, qmax = ql-11*p, qh+40*p
dt = 252*p
eps = 340*p
wm, wp = F(".343617"),F(".343624")
RA = (171466,8,48401088,55994284,16631545)
RB = (171467,-21,48390137,55981615,16627879)


def arc():
    floor = upper[0]-eps
    tau, b = 215*p, 35*p
    t1 = t0-dt
    umin, umax = rho*(1-tau),rho+b
    assert continuous(rho,t0-2*10**6*p)[0][1]<floor
    assert upper[1]*F(99899999,99900000)<floor
    assert continuous(umin,t0-eta0*tau)[0][1]<floor
    assert continuous(umax,t0-b)[0][1]<floor
    assert dt>b+tau
    a0,a1 = wl*t1,wh*t0
    dg = nexp(t0+a1)[0]*(1/nexp(a0)[1]-1-wh**2*(1/nexp(t0)[0]-1))
    g0 = continuous(F(0),t1)[0][0]/100
    g1 = continuous(F(0),t0)[0][1]/100
    assert 100*nexp(umax)[0]*(dg+g0)>F("9.8")
    assert 100*nexp(umax)[0]*(eta0*dg-rho*g1)>F("1.59")
    coef = 100*nexp(umax+a1)[0]*(1-nexp(t1)[1])/t0
    assert coef>F("21.77")
    h = F("5.61e-6")
    assert coef*(1-h)*h*h/2>eps
    assert coef*(1-h)*t1**2/2>F("43.4")
    assert wl-h/t1>wm and wh+h/t1<wp
    assert 100*(1-wp)*nexp(umax+t0*wp)[0]>F("32.9")
    assert 100*nexp(umax)[0]*(1-(1-wm)*nexp(t1*wm)[1])>F("66.8")
    assert ql-eps/F("32.9")>qmin and nexp(t1)[1]+eps/F("66.8")<qmax
    assert F(".1356")<qmin<qmax<F(".13561")
    assert (1-qmax)*49900000>43000000
    assert 100*hi[0]+cap[0]>F("21.77")
    assert upper[1]+eps+100*qmax<F("21.78")
    assert (eps+100*eps/F("66.8"))/(100*hi[0])<70*p
    # Moving from interpolation at the actual T to interpolation at the actual h.
    assert F("2.1")/(pc-15*p)<5
    assert (qmax+(1-qmin)*wp+F("2.1")*p)/(pc-15*p)<F("1.001")
    assert F("242.12")+F("1.001")*F("23.2")*F("4.2")<340
    assert F("242.12")+5*(F("21.78")-F("21.77"))<F("242.2")
    assert 340/F("21.77")<16
    assert 1/(1-dt)-1-dt<F("1e-19")


def planes():
    eta = eta0-dt
    assert 35*p/eta<36*p and 215*p/eta<216*p
    for om in omega:
        assert F(".270")<eta/(eta+beta/om)<eta0/(eta0+beta/om)<F(".731")
    corner = F(".0002")
    assert qmin+(1-qmin)*F(".270")-nexp(beta)[1]>corner
    assert 1-(1-qmin)*F(".731")-nexp(eta)[1]>corner
    assert eta**2*ql/2>F(".067")
    err = (1+70*p)/(1-216*p)-1+36*p+11*p
    assert err<corner/499000
    cut = F("6e-9")
    assert F(".067")*cut*(1-cut)>err
    assert nexp(t0-dt)[1]*(1+70*p)/(1-cut)<qmin+F(1,99900000)
    assert cut<F(1,99900000)
    assert wp+36*p<F(".344") and 1+216*p-wm<F(".657")
    assert beta*(1-1/omega[0])>F(".629")
    assert beta*(1/omega[1]-1)>F("1.705")
    assert (16+230)/F(".629")<400
    assert 400*p*499000*49900000<10000
    assert (wl-F("5.61e-6")/(t0-dt)-400*p)*499000>171465
    assert (wh+F("5.61e-6")/(t0-dt)+400*p)*499000<171469
    assert (16+beta*400)*Rmax<1500


def physical():
    r1 = rho+F("35.1")*p
    assert rho+35*p/(1-215*p)<r1
    # The next distinct canonical vertex has fee pair (10110014,3402010110014).
    assert F(10110014,3402010110014)>r1
    for a,b in ((499950000,0),(0,-499950000),(-9999,-9999*700001),
                (10014,5000001),(50001,650001)):
        assert F(L0+a,H0+b)>r1
    assert (r1-rho)*H0<120
    assert 120/(1-r1)<121
    assert rho*4860001-14>F(".42955")
    assert rho*4870001-13>F("1.45924")
    assert (r1-rho)*H0/F(".42955")<280
    assert rho*(650001-280)-1>F(".929")
    assert rho*(700001-280)-1>F("1.077")
    assert (r1-rho)*H0/F(".929")<130
    assert H0-4870013*280-700001*130>Hmin
    assert H0/(1-215*p)<Bmax
    assert 4860000-wm*4859987<3200000
    assert 4870014-wm*4869988<3200000 and 14+wp*4870014<1680000
    assert F(1680000)/F(".42955")>F(700000)/F(".929")
    for risk,jmin in ((171466,36),(171467,35),(171468,34)):
        r = F(risk,499000)
        below = (r-400*p)*D0-500000000*2342-1500
        above = 500000000*2343-13*50000-(r+400*p)*D0-1500
        assert below*F(".42955")>46*1680000
        assert above*F(".42955")>jmin*3200000
        assert (above+500000000)*F(".42955")>46*3200000
        if risk==171468:
            assert F("9.8")*jmin/Rmax+F("43.4")*(r-400*p-wh)**2/p>340
        else:
            assert above>266000000
    assert 3200000*(69+(F(46)-69*F(".42955"))/F("1.45924"))<266000000
    assert 3200000/F("1.45924")>700000/F(".929")
    for j in range(1,14):
        assert min(486,2343//j)+1<=639-38*(j-1)
