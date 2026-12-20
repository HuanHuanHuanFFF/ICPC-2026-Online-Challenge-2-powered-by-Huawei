"""Independent audit for the proposed 500-task price-loss extremum."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from enclosure import lo, hi, dec, interval

L0, H0 = 10120013, 3408509470013
D0 = H0-L0
rho = F(L0, H0)
r1 = rho+F("2.65e-11")
beta = F(499,500)
t0 = 1+beta-rho
t1 = t0-F("1.90e-10")
threshold = F("8.21392740923621")
eps = F("2.583e-10")
umax = F(".000003")
wlo, whi = F(".343620555948"), F(".343620555962")
WMIN, WMAX = F(".343618"), F(".343624")
qlo = lo(-t0)-F("8e-12")
qhi = hi(-t0)+F("3.6e-11")
BMAX, HMIN = H0+1000, 3407400000000
TAU, BIAS = F("1.63e-10"), F("2.64e-11")
DR = F("1.91e-11")
CANDIDATE = (10118764,3408073460267,1171086248851)
TICKS = ((171466,8,48401088,55994284,16631545),
         (171467,-21,48390137,55981615,16627879))
QMAX = 99900000


def peak(s,u):
    left = 1/s-1/(lo(s)-1)
    right = 1/s-1/(hi(s)-1)
    a = 100*lo(-u)*((1-hi(-s))*lo(-s*right)/s-hi(-s))
    b = 100*hi(-u)*((1-lo(-s))*hi(-s*left)/s-lo(-s))
    return a,b


def corners():
    # Contributions from unordered pairs with equal and different types.
    runner = None
    near = []
    count = 0
    for h in range(1,501):
        for k in range(h+1):
            cold, plain = 500-h,h-k
            fixed = (cold+k)*10000+plain+50000*h
            same = 50000*(10000*k*(k-1)//2+plain*(plain-1)//2)
            l = fixed+same+50000*k*plain
            g = fixed+same+500000000*(cold*h+plain*k)
            if l*H0==g*L0:
                assert (l,g)==(L0,H0)
            elif runner is None or runner[0]*g>l*runner[1]:
                runner = (l,g,h,k)
            if l*r1.denominator<=g*r1.numerator:
                near.append((h,k,l,g))
            count+=1
    assert count==125750 and near==[(14,1,L0,H0)]
    # Lower bounds on C_L-r1 C_H with one coordinate retained.
    budget = r1*H0-L0
    assert 90<budget<91
    gap = 50000*9999
    assert min(gap, r1*gap, 9999*(700001*r1-1))>budget
    assert 10014-5000001*r1>budget
    assert 50001-650001*r1>budget
    dd = 4860001*rho-14
    ds = 4870001*rho-13
    assert dd>F(".42955") and ds>F("1.45924")
    assert budget/dd<211
    assert rho*(650001-14*211)>1
    assert 92*(1-r1)>budget
    assert rho*(650001-211)-1>F(".929")
    assert rho*(700001-211)-1>F("1.077")
    assert budget/F(".929")<99
    assert H0-211*4870013-99*700001>HMIN
    assert H0/(1-TAU)<BMAX
    return dict(corners=count, retained=near, second=runner,
                budget=dec(budget), unit_d=dec(dd), unit_s=dec(ds))


def losses():
    peak0 = peak(t0,rho)
    assert peak0[1]<threshold+eps
    assert peak0[1]*(1-F(1,QMAX))<threshold
    assert peak(t0-F(1,500000),rho)[1]<threshold
    # Start on a wide interval without using any derivative estimates.
    assert peak(t0-(1-rho)*F("1e-7"),rho*(1-F("1e-7")))[1]<threshold
    a,b = F("1.997996"),F("1.997998")
    assert peak(a,rho*(1-F("1e-7")))[1]<threshold
    scale = 100*lo(-F(".000004"))
    x,y = F(".343620"),F(".343622")
    assert 1/b-1/(lo(b)-1)>x and 1/a-1/(hi(a)-1)<y
    gp = lo(-b*(1+y))*(lo(a*x)-1-y*y*(hi(b)-1))
    g0 = (x+(1-x)*lo(-b))*lo(-b*y)-hi(-a)
    assert scale*(g0+gp)>F("9.8")
    assert scale*((1-rho)*gp-rho)>F("1.59")
    assert eps/F("1.59")<TAU and eps/F("9.8")<BIAS
    assert rho+BIAS<umax and rho+BIAS/(1-TAU)<r1
    assert TAU+BIAS<t0-t1
    assert 1/t0-1/(lo(t0)-1)>wlo
    assert 1/t1-1/(hi(t1)-1)<whi
    assert threshold+100*lo(-1-beta)>F("21.77")
    curv=scale*(1-hi(-a))*lo(-b*y)/b
    cut = F("4.88e-6")
    assert curv*(1-cut)*cut*cut/2>eps
    assert curv*(1-cut)*a*a/2>F("43.4")
    assert wlo-cut/a>WMIN and whi+cut/a<WMAX
    assert scale*(1-WMAX)*lo(-b*WMAX)>F("32.9")
    assert scale*(1-(1-WMIN)*hi(-a*WMIN))>F("66.8")
    assert lo(-t0)-eps/F("32.9")>qlo
    assert hi(-t1)+eps/F("66.8")<qhi
    assert (1-qhi)*49900000>43000000
    return dict(peak=interval(peak0,35), broad_derivative_b=dec(scale*(g0+gp)),
                broad_derivative_tau=dec(scale*((1-rho)*gp-rho)),
                penalty_w=dec(curv*(1-cut)*a*a/2))


def tilted():
    # No clipped abscissae. Check the actual winners in three rectangles.
    eta0, eta1 = t1-beta,t0-beta
    assert (eps+100*eps/F("66.8"))/(100*lo(-1-beta))<F("6e-11")
    al, ar = -F("2.65e-11"), 1+F("1.64e-10")
    assert BIAS/eta0 < -al and TAU/eta0 < ar-1
    aa, ab = F(".2699"),F(".7311")
    def tilt(o,eta):
        return o*eta/(o*eta+beta)
    assert aa<tilt(F(".369"),eta0) and tilt(F("2.713"),eta1)<ab
    assert tilt(F(".369"),eta1)<F(".270")<tilt(F(3,8),eta0)
    assert tilt(F(8,3),eta1)<F(".731")<tilt(F("2.713"),eta0)
    d = F(1,499000)
    cut = F("1e-8")
    gaps = {}
    for (x,y,desc) in [
        ((al,ar),(d,1-d),"inside"),
        ((cut,ar),(F(0),),"zero_risk"),
        ((al,1-cut),(F(1),),"full_risk")]:
        row = []
        for u in x:
            for r in y:
                cap = (1+F("6e-11"))*hi(max(eta0*(u-1),eta1*(u-1))+beta*(r-1))
                plane = min(q+(1-q)*(p*u+(1-p)*r) for q in (qlo,qhi) for p in (aa,ab))
                row.append(plane-cap)
        assert min(row)>0
        gaps[desc]=[dec(z) for z in row]
    # At r=0, a<=cut, quality is at most q. At r=1 and a<1, at most 1-1/N.
    assert (1+F("6e-11"))*hi(eta0*(cut-1)-beta)<qlo+F(1,QMAX)
    assert max(-al,cut)<F(1,QMAX)
    L,R=beta*F(5,3),beta*F(5,8)
    delta=eps/F("21.77")
    assert delta/R<DR and delta/L<DR
    assert (delta+beta*DR)*BMAX<110
    assert (wlo-F("4.88e-6")/t1-DR)*499000>171465
    assert (whi+F("4.88e-6")/t1+DR)*499000<171468
    assert delta*499000*49900000/L<179 and delta*499000*49900000/R<475
    return gaps


def displacement():
    # Directly bound the shift of M from the corner word.
    assert 14+WMAX*4870013<1680000
    assert 4860000-WMIN*4859987<3200000
    assert 4870012-WMIN*4869988<3200000
    unit=F(".42955")
    assert 1680000/unit>700000/F(".929")
    assert 3200000/unit>700000/F(".929")
    table={}
    for m,c in [(171466,F("36.699")),(171467,F("35.782"))]:
        gap_up = (F(m,499000)-DR)*D0-110-500000000*2342
        gap_down = 500000000*2343-650000-110-(F(m,499000)+DR)*D0
        assert unit*gap_up>1680000*46
        assert unit*gap_down>3200000*c
        assert unit*(gap_down+500000000)>3200000*46
        assert gap_down>266500000
        table[m]=dict(under=dec(unit*gap_up/1680000),over=dec(unit*gap_down/3200000))
    # For J<46 and n=2343 the displacement implies these bounds on d,s,e+E,j.
    assert 3200000*(73+(46-73*unit)/F("1.45924"))<266500000
    assert 3200000*((46-10*F("1.45924"))/unit+10)<266500000
    assert 3200000*(46-13*F(".929"))/unit+13*700000<266500000
    assert 3200000*(46-11)/unit<266500000
    assert 108*unit>46
    assert 3200000/F("1.45924")>700000/F(".929")
    # k>=5 gives at most 389 cold tasks after K since 6x+5<=2343.
    assert 3890000-WMIN*4859987<2230000
    assert 2230000/unit>3200000/F("1.45924")
    assert 2230000*46/unit<266500000
    return table


def tick_audit():
    # Scan every W. N deviates by <0.01 from a fixed rational prediction.
    den = 1-F(".13560662728")
    assert max(abs(den+qlo-1),abs(den+qhi-1))*QMAX/den<F(".01")
    assert 1/(1-F("1.9e-10"))-1-F("1.9e-10")<F("1e-19")
    assert F("66.8")*lo(-t0)>F("1.59")
    ledger=[]
    nres=[]
    for m,cut in [(171466,F("36.699")),(171467,F("35.782"))]:
        count=0
        for W in range(43000000,49900001):
            l=(W*m+178)%499000-178
            if l>474:
                continue
            count+=1
            N=round(W/den)
            q=1-F(W,N)
            if not qlo<=q<=qhi:
                continue
            A=(W*m-l)//499000
            w=F(A,W)
            assert 499000*A+l==W*m
            b=cut/BMAX
            xi=max(b,q/hi(-t0)-1-F("1e-19"))
            fee=F("1.59")*xi+F("8.21")*b
            kink=F("32.9")*max(0,lo(-t0)*(1+b)-q)
            curv=F("43.4")*max(0,wlo-w,w-whi)**2
            tr=F("21.77")*abs(w-F(m,499000))*beta*(F(5,3) if l<0 else F(5,8))
            cost=fee+kink+curv+tr
            ledger.append((cost,(m,l,W,N,A),fee,kink,curv,tr))
        nres.append(count)
    ledger.sort()
    assert len(ledger)==48
    assert sum(49900000<=t[1][3] for t in ledger)==46
    assert all(-175<=t[1][1]<=470 for t in ledger)
    assert tuple(t[1] for t in ledger if t[0]<eps)==TICKS
    assert ledger[2][0]>F("2.73e-10")
    return dict(residual_counts=nres,
                rows=[list(k)+[dec(z,33) for z in (fee,kink,curv,tr,cost)]
                      for cost,k,fee,kink,curv,tr in ledger])


def cap():
    m,l,W,N,A=TICKS[0]
    LM,HM,MM=CANDIDATE
    qm=1-F(W,N)
    pm=qm+F(A,N)
    target = -F(MM,HM)-F(m,500000)
    lower=100*(pm*lo(target)-hi(-1-beta))
    upper=100*(pm*hi(target)-lo(-1-beta))
    assert lower>threshold
    assert interval((lower,upper),35)==["8.21392740925238021186335303223527826",
                                         "8.21392740925238021186335303223527827"]
    assert qm*hi(-F(LM,HM))<lo(-1-beta)
    # A uniform tangent estimate in X=B-H and J=L-rho H. No logarithms.
    du=F("3e-10")
    assert TAU+F(110+91,HMIN)<du
    parts=[]
    for m,l,W,N,A in TICKS:
        q=1-F(W,N)
        w=F(A,W)
        x=w+(1-w)*rho
        sl=100*q*lo(-rho)
        sh=100*lo(-1-beta)
        sm=100*(q+F(A,N))*hi(-x-F(m,500000))
        theta=F(1) if l>0 else (x*sm-rho*sl)/(sh-rho*sl)
        assert 0<theta<=1
        assert x*sm<sh
        assert x*sm<=theta*sh+(1-theta)*rho*sl
        rate=1-w-(1-theta)*sl/sm
        gap=sm*(1+du*du)-theta*sh-(1-theta)*sl-lower
        lim=gap*BMAX/sm
        assert gap>0
        minT=F(-l,499000*W)*beta*(F(3*BMAX,8) if l>0 else F(8*HMIN,3))
        assert rate>(F(".65638") if l>0 else F(".377"))
        assert lim<(F("29.536") if l>0 else F("24.124"))
        assert minT>(F("-.423") if l>0 else F("7.886"))
        assert (lim-minT)/rate<46
        parts.append(dict(risk=m,weight_H=dec(theta), rate=dec(rate),
                          T_infimum=dec(minT), relative_ceiling=dec(lim)))
    return dict(cap=interval((lower,upper),46),necessary=parts)


if __name__=="__main__":
    result=dict(corners=corners(), budget=losses(), slopes=tilted(),
                displacement=displacement(), ticks=tick_audit(), cap=cap())
    text=json.dumps(result,indent=2)+"\n"
    dst=HERE/"verify.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as dest:
            dest.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())

