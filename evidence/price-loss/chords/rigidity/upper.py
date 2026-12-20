"""Rational certificate for only the two surviving 500-task price-loss tuples."""
from fractions import Fraction as F
import json
from math import gcd
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from bounds import continuous,nexp,show,fees

L0,H0=10120013,3408509470013
D0=H0-L0
rho=F(L0,H0)
beta=F(".998")
t0=1+beta-rho
eps=F("2.583e-10")
floor=F("8.21392740923621")
dt=F("1.90e-10")
t1=t0-dt
taumax=F("1.63e-10")
bmax=F("2.64e-11")
umin=rho*(1-taumax)
umax=rho+bmax
wmin,wmax=F(".343618"),F(".343624")
Hmin=3407400000000
Dmin=3407300000000
Bmax=H0+1000
CAP=(10118764,3408073460267,1171086248851)
ROWS=[(171466,8,48401088,55994284,16631545),
      (171467,-21,48390137,55981615,16627879)]


def envelope():
    peak,weights=continuous(rho,t0)
    assert peak[1]-floor<eps
    assert peak[1]*F(99899999,99900000)<floor
    assert 100*nexp(1+beta)[0]+floor>F("21.77")
    assert continuous(umin,t0-(1-rho)*taumax)[0][1]<floor
    assert continuous(umax,t0-bmax)[0][1]<floor
    assert dt>taumax+bmax
    wlo,whi=weights[0],continuous(rho,t1)[1][1]
    a0,a1=wlo*t1,whi*t0
    gp=nexp(t0+a1)[0]*(1/nexp(a0)[1]-1-whi**2*(1/nexp(t0)[0]-1))
    g0=continuous(F(0),t1)[0][0]/100
    g1=continuous(F(0),t0)[0][1]/100
    assert 100*nexp(umax)[0]*(gp+g0)>F("9.8")
    assert 100*nexp(umax)[0]*((1-rho)*gp-rho*g1)>F("1.59")
    coef=100*nexp(umax+a1)[0]*(1-nexp(t1)[1])/t0
    assert coef>F("21.77")
    vmax=F("4.88e-6")
    assert coef*(1-vmax)*vmax**2/2>eps
    assert coef*(1-vmax)*t1**2/2>F("43.4")
    assert wlo-vmax/t1>wmin and whi+vmax/t1<wmax
    assert 100*(1-wmax)*nexp(umax+t0*wmax)[0]>F("32.9")
    assert 100*nexp(umax)[0]*(1-(1-wmin)*nexp(t1*wmin)[1])>F("66.8")
    low,high=nexp(t0)
    qmin=low-F("8e-12")
    qmax=high+F("3.6e-11")
    assert low-eps/F("32.9")>qmin and nexp(t1)[1]+eps/F("66.8")<qmax
    assert F(".1356")<qmin<qmax<F(".13561")
    assert (1-qmax)*49900000>43000000
    assert (eps+100*eps/F("66.8"))/(100*nexp(1+beta)[0])<F("6e-11")
    return wlo,whi,qmin,qmax


def tilts(wlo,whi,qmin,qmax):
    eta=t1-beta
    assert bmax/eta<F("2.65e-11") and taumax/eta<F("1.64e-10")
    alpha0,alpha1=F(".270"),F(".731")
    corner=F(".0002")
    assert qmin+(1-qmin)*alpha0-nexp(beta)[1]>corner
    assert 1-(1-qmin)*alpha1-nexp(eta)[1]>corner
    assert eta**2*nexp(t0)[0]/2>F(".067")
    err=(1+F("6e-11"))/(1-F("1.64e-10"))-1+F("2.65e-11")+F("8e-12")
    assert err<F("2.6e-10")<corner/499000
    cut=F("5e-9")
    assert F(".067")*cut*(1-cut)>err
    assert nexp(t1)[1]*(1+F("6e-11"))/(1-cut)<qmin+F(1,99900000)
    assert cut<F(1,99900000)
    assert beta-(1-alpha1)/alpha1>F(".629")
    assert eta*(1-alpha0)/alpha0-beta>F("1.705")
    delta=eps/F("21.77")
    dr=delta/F(".629")
    assert dr<F("1.9e-11")
    assert (wlo-F("4.88e-6")/t1-dr)*499000>171465
    assert (whi+F("4.88e-6")/t1+dr)*499000<171468
    assert dr*499000*49900000<471
    assert delta*499000*49900000/F("1.705")<176
    assert (delta+beta*dr)*Bmax<200


def physical():
    r1=rho+F("2.65e-11")
    assert rho+bmax/(1-taumax)<r1
    size,best,next_pair=fees()
    assert size==125750 and best[0]==rho<r1<next_pair[0]
    for a,b in ((499950000,0),(0,-499950000),(-9999,-9999*700001),
                (10014,5000001),(50001,650001)):
        assert F(L0+a,H0+b)>r1
    assert (r1-rho)*H0<91
    assert 91/(1-r1)<92
    assert rho*4860001-14>F(".42955")
    assert rho*4870001-13>F("1.45924")
    assert (r1-rho)*H0/F(".42955")<211
    assert rho*(650001-211)-1>F(".929")
    assert rho*(700001-211)-1>F("1.077")
    assert (r1-rho)*H0/F(".929")<99
    assert H0-4870013*211-700001*99>Hmin and Hmin-L0>Dmin
    assert F(H0,1)/(1-taumax)<Bmax
    assert 4860000-wmin*4859987<3200000
    assert 4870014-wmin*4869988<3200000 and 14+wmax*4870014<1680000
    assert F(3200000)/F(".42955")>F(700000)/F(".929")
    assert F(1680000)/F(".42955")>F(700000)/F(".929")
    for risk,jmin in [(171466,36),(171467,35)]:
        r=F(risk,499000)
        below=(r-F("1.9e-11"))*D0-500000000*2342-200
        above=500000000*2343-13*50000-(r+F("1.9e-11"))*D0-200
        assert below*F(".42955")>46*1680000
        assert above*F(".42955")>max(jmin*3200000,266000000*F(".42955"))
        assert (above+500000000)*F(".42955")>46*3200000


def screen(wlo,whi,qmin,qmax):
    zlo,zhi=nexp(t0)
    assert 1/(1-dt)-1-dt<F("1e-19")
    assert F("66.8")*zlo>F("1.59")
    included=[]
    rejected=[]
    for risk,jmin in [(171466,36),(171467,35)]:
        div=gcd(risk,499000)
        period=499000//div
        inv=pow(risk//div,-1,period)
        for l in range(-175,471):
            if l%div:
                continue
            first=43000000+(l//div*inv-43000000)%period
            for W in range(first,49900001,period):
                A=(risk*W-l)//499000
                assert A*499000+l==risk*W
                for N in range(max(49900000,-(-W//(1-qmin))),W//(1-qmax)+1):
                    q,w=1-F(W,N),F(A,W)
                    b=F(jmin,Bmax)
                    penalty=F("9.8")*b+F("32.9")*max(0,zlo*(1+b)-q)
                    penalty+=F("1.59")*max(0,q/zhi-1-b-F("1e-19"))
                    penalty+=F("43.4")*max(0,wlo-w,w-whi)**2
                    penalty+=F("21.77")*F(abs(l),499000*W)*(F(".629") if l>=0 else F("1.705"))
                    if penalty<eps:
                        included.append((risk,l,W,N,A))
                    else:
                        rejected.append(penalty)
    assert included==ROWS
    return {"scalar_count":len(included)+len(rejected),"survivors":included,
            "least_excluded_penalty":show(min(rejected),min(rejected))}


def log_q(q):
    x=(1-q)/(1+q)
    term=x
    value=F(0)
    for i in range(230):
        value+=2*term/(2*i+1)
        term*=x*x
    high=value+2*term/(461*(1-x*x))
    scale=10**40
    return F(value*scale//1,scale),F(-(-high*scale//1),scale)


def critical():
    L,H,M=CAP
    risk,l,W,N,A=ROWS[0]
    q,w=1-F(W,N),F(A,W)
    assert q<nexp(t0-F(36,H0))[0]
    assert H-L==3408063341503 and M-L==1171076130087
    assert W*(M-L)-A*(H-L)==-17177479
    p=q+F(A,N)
    top=nexp(F(M,H)+F(risk,500000))
    high=nexp(1+beta)
    cap=(100*(p*top[0]-high[1]),100*(p*top[1]-high[0]))
    assert cap[0]>floor
    j=L-rho*H
    T=M-L-w*(H-L)
    assert (T+(1-w)*j)*H0/H<F("29.536")
    assert 1-w>F(".65638")
    assert F(269,731)*F(8*D0,499000*W)<F(".4155")
    risk,l,W,N,A=ROWS[1]
    q,w=1-F(W,N),F(A,W)
    assert q>nexp(t0-F(91,Hmin))[1]
    assert F(73,27)*F(21*Dmin,499000*W)>F("8.005")
    eta=log_q(q)[0]-beta
    assert eta>F(".999996")
    u0=eta*rho/(1-rho)
    t=eta*w+F(risk,500000)
    unperturbed=100*nexp(u0)[1]*((q+F(A,N))*nexp(t)[1]-q)
    assert (unperturbed-cap[0])*H0/eta/F("21.77")<F("24.13")
    assert cap[0]/F("21.77")>F(".377")
    assert F(".434")*F(".344")<nexp(F("1.32"))[0]
    assert F(".343")<wmin*(1-rho-F("2.65e-11"))-F(200,Hmin)
    assert rho+F("2.65e-11")+wmax+F(200,Hmin)<F(".344")
    assert 1-F(".343")+beta*(1-F(".343"))<F("1.32")
    assert F(".13561")+F(".865")*wmax<F(".434")
    assert (F(".1356")+F(".864")*wmin)*nexp(F(".344")+beta*F(".344"))[0]>F(".13561")
    assert F("8.005")+F(".377")*46>F("24.13")
    assert F(".65638")*46-F(".4155")>F("29.536")
    return show(*cap,n=35)


def integers(row):
    # The only loops are over the small scalar inequalities of the stated theorem.
    risk,_,W,N,A=row
    first=risk==171466
    lo=F("-.4155") if first else F("8.005")
    bound=F("29.536") if first else F("24.13")
    rate=F(".65638") if first else F(".377")
    witness=[]
    counts=[0]*4
    assert 108*42955>4600000 and 32*145924>4600000
    assert 50*92900>4600000 and 43*107700>4600000
    assert 3200000*(69+(F(46)-69*F(".42955"))/F("1.45924"))<266000000
    assert 3200000/F("1.45924")>700000/F(".929")
    for u in range(1,14):
        assert min(486,2343//u)+1<=639-38*(u-1)
    for s in range(32):
        for d in range(70,108-s):
            for j in range(min(12*s,46)+1):
                for e in range(50):
                    base=42955*d+145924*s+100000*j+92900*e
                    if base>4600000:
                        break
                    for E in range(43):
                        charge=base+107700*E
                        if charge>4600000:
                            break
                        hi=bound-rate*F(charge,100000)
                        if hi<=lo:
                            break
                        D=D0-4859987*d-4870000*s-j-e*(650000-s)-E*(700000-d-s)
                        for k in range(14):
                            xf=min(486,(2343-k)//(k+1))
                            whole=50000*(23430000-k*(1+e))
                            if (whole-10000*(d*xf+487*s+70*E)-j)*W-A*(D+12*s)>=hi*W:
                                continue
                            counts[0]+=1
                            for b in range(E+1):
                                const=whole+(k+b)*d-j
                                G0=(const*W-A*(D+12*s)-hi*W)//(10000*W)+1
                                G1=((const+(12+e+E)*s)*W-A*D-lo*W)//(10000*W)
                                for G in range(G0,G1+1):
                                    counts[1]+=1
                                    step=s if j==0 and s else 1
                                    for z in range(0,12*s+1,step):
                                        for v in range(0,(12+e+E)*s+1,step):
                                            if j==0 and v<min(e+b,k)*s:
                                                continue
                                            dmid=const-10000*G+v
                                            raw=dmid*W-A*(D+z)
                                            if not lo*W<raw<hi*W:
                                                continue
                                            counts[2]+=1
                                            low_rank=max(0,v-(e+E)*s)
                                            maxG=d*xf+min(487*s,639*s-38*low_rank)+5*(14*b+(E-b)*k)
                                            if G>maxG:
                                                continue
                                            counts[3]+=1
                                            L=L0-14*d-13*s+j-e-E
                                            assert (L,L+D+z,L+dmid)==CAP
                                            witness.append([d,s,j,e,E,k,b,z,v,G])
    assert witness==([[87,2,0,1,4,0,1,14,0,42387]] if first else [])
    return dict(risk=risk,counts=counts,scalar_tuple=witness)


def run():
    arc=envelope()
    tilts(*arc)
    physical()
    stage=screen(*arc)
    exact=critical()
    screen_rows=[integers(row) for row in ROWS]
    positions=[]
    for f1 in range(487):
        f2,rem=divmod(42382-87*f1,2)
        if rem==0 and 0<=f2<=f1 and f1+f2<=2343<=f1+13*f2:
            positions.append((487-f1,488-f2))
    assert positions==[(9,90),(7,177),(5,264)]
    return {"grid":stage,"fee_screen":screen_rows,"first_two_hot_positions":positions,
            "fee_tuple":CAP,"upper_bound":exact}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))



