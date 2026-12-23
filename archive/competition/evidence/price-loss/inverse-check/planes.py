"""Independent rational checks for the published inverse constants and sharper planes."""
from pathlib import Path
from collections import Counter
import json
from enclosure import F,lo,hi,dec,interval

HERE=Path(__file__).resolve().parent
T=F('1.998')
BETA=F('.998')
RHO=F(10120013,3408509470013)
TOP=T-RHO
MIN=F('1.99799677')
LOWU=RHO*(1-F('.00000026'))
HIGHU=T-MIN
TARGET=F('8.213927')
EPS=F('.000000409495')
ONE=F(1)
PREVIOUS_W=[F('.343523'),F('.343718')]


def f(s,r):
    p=r+(1-r)*lo(-s)
    q=r+(1-r)*hi(-s)
    return p*lo(-s*r)-hi(-s),q*hi(-s*r)-lo(-s)


def peak_w(s):
    return 1/s-1/(lo(s)-1),1/s-1/(hi(s)-1)


def peak(s):
    # Read the extremal value directly from the maximizing weight.
    a,b=peak_w(s)
    return ((1-hi(-s))*lo(-s*b)/s-hi(-s),
            (1-lo(-s))*hi(-s*a)/s-lo(-s))


def old_proof():
    # Independent enclosures for every threshold used by INVERSE.md.
    gtop=peak(TOP)[1]
    K=100*hi(-RHO)*gtop
    assert K<TARGET+EPS
    for s in (BETA+(1-F('.00000026'))*(1-RHO),MIN):
        assert 100*hi(-LOWU)*peak(s)[1]<TARGET
    assert 100*49900*peak(T)[1]/((1-hi(-T))*TARGET)<57729
    a,b=PREVIOUS_W
    # g'(s)=exp(-s)-[(1-w^2)exp(-s)+w^2]exp(-sw).
    # Use equal subintervals to check the stated strict lower coefficient.
    lower=[]
    for i in range(16):
        x,y=[MIN+(TOP-MIN)*F(j,16) for j in (i,i+1)]
        l,h=peak_w(y)[0],peak_w(x)[1]
        lower.append(lo(-y)-((1-h*h)*hi(-x)+h*h)*hi(-x*l))
    deriv=min(lower)
    assert deriv>F('.0159854')
    assert 100*lo(-HIGHU)*((1-RHO)*deriv-RHO*gtop)>F('1.59')
    assert 100*lo(-HIGHU)*(deriv+peak(MIN)[0])>F('9.80')
    width=F('.0001941')
    a0=peak_w(TOP)[0]
    b0=peak_w(MIN)[1]
    assert a0-width/MIN>a and b0+width/MIN<b
    assert 100*lo(-HIGHU-TOP*b0)*(1-hi(-MIN))/TOP > F('21.77')
    for v in (-width,width):
        assert F('21.77')*(1-(1+v)*hi(-v))>EPS
    k=TARGET/(TARGET+EPS)
    assert k*lo(-TOP)>F('.135') and hi(-MIN)<F('.136')
    assert TARGET+100*k*lo(-T)>21
    pref=100*lo(-HIGHU-TOP*b)
    assert pref>50 and k*lo(-TOP)*pref>F('6.76')
    coef=F('.341')
    assert coef*(lo(MIN/2)-1)**2>1
    cap=EPS/F('1.59')
    assert cap<F('.000000258') and cap*TOP/(F('.000002')-cap)<F('.30')
    plus=max((1-a)/F('9.80'),(1+F('1.30')/BETA)*coef/F('6.76'),F(1,21))
    minus=max((b+(1-a)*RHO)/F('1.59'),(1+1/BETA)*coef/F('6.76'),1/(21*BETA))
    assert minus<F('.21618') and plus<F('.11616')
    offsets=((1-b)*RHO-minus*EPS,(1-a)*RHO+plus*EPS)
    assert offsets[0]>F('.000001860') and offsets[1]<F('.000001997')
    risks=499*(a-F('1.30')*coef*EPS/(F('6.76')*BETA)),499*(b+max(coef/F('6.76'),F(1,21))*EPS/BETA)
    assert risks[0]>F('171.417') and risks[1]<F('171.516')
    assert b+(1-b)*F('.136')<F('.434') and (1-lo(-TOP))/BETA<F('.867')
    assert max((1-a)*F('.136')/F('1.59'),(F('.867')*F('1.30')*coef-F('.135'))/F('6.76'))<F('.057')
    assert max(F('.434')/F('8.21'),F('.867')/21,
               (F('.867')*coef+F('.136'))/F('6.76'),F(1,50))<F('.064')
    assert F('.057')*EPS*57729<F('.001348') and F('.064')*EPS*57729<F('.001513')
    return dict(g_prime_lower=dec(deriv),risk=interval(risks),offset=interval(offsets),
                cap_ideal_upper=interval((100*lo(-RHO)*peak(TOP)[0],K)))


def envelope(j):
    r=F(j,499000)
    a,b=f(TOP,r)
    return 100*lo(-RHO)*a,100*hi(-RHO)*b


def planes():
    # Rectangle vertices. The upper level r=1 is separated by one millirisk
    # from the rest. Its clipping point has cost u+s-beta.
    step=F(1,499000)
    A0,A1=MIN-BETA,TOP-BETA
    H0=T-MIN-LOWU
    ell0,ell1=lo(-TOP),hi(-MIN)
    assert H0<F('.000000261') and H0<BETA*step
    slopes=[]
    for w in (F(3,8),F(8,3)):
        a0=w*(1-ell1)/(w*A1+BETA)
        a1=w*(1-ell0)/(w*A0+BETA)
        assert a0>0 and A1*a1<1-ell1
        assert hi(-A0)<1-A1*a1
        assert hi(H0-BETA)<ell0+A0*a0
        assert hi(H0-BETA*step)<1-(1-ell0-A0*a0)*step
        slopes.append((a0,a1))
    p,q=slopes
    assert p[1]<F('.23609') and F('.62899')<q[0]<q[1]<F('.629')
    assert F(1,4)+F(3,4)*ell0>p[1] and F(1,2)+F(1,2)*ell1<q[0]
    assert F(1,4)<peak_w(TOP)[0]<peak_w(MIN)[1]<F(1,2)
    # d/ds f(s,r) >= exp(-3) r^2 (exp(s/2)-1)(3-exp(s/2)).
    universal=lo(-3)*F(1,16)*(lo(MIN/2)-1)*(3-hi(TOP/2))
    assert universal>0 and (1-RHO)*universal>RHO
    assert envelope(171418)[1]<TARGET and envelope(171516)[1]<TARGET
    assert F(171466,499000)<peak_w(TOP)[0] and peak_w(TOP)[1]<F(171467,499000)
    assert envelope(171466)[1]<envelope(171467)[0]
    lower,upper=F(171419,499000),F(171515,499000)
    k=TARGET/(TARGET+EPS)
    assert k>F('.9999999')
    assert lower+(1-lower)*ell0>F('.43254') and upper+(1-upper)*ell1<F('.43272')
    min_gap=min(F('.43254')-p[1],q[0]-F('.43272'))
    assert 100*lo(-1-BETA*upper)>26 and EPS/(26*k*min_gap)<F('.000000081')
    assert 100*lo(-HIGHU-TOP*upper-F('.000000081'))>F('50.32')
    assert F('50.32')*k*min_gap>F('9.875')
    assert max((1-lower)/F('9.81'),ONE/F('9.875'))<F('.1013')
    assert max((upper+(1-upper)*RHO)/F('1.597'),ONE/F('9.875'))<F('.2153')
    assert max((1-lower)*ell1/F('1.597'),p[1]/F('9.875'))<F('.0558')
    assert max(q[1]/F('9.875'),F('.43272')/F('8.21'),1/F('50.32'))<F('.0637')
    return dict(tilt_small=interval(p),tilt_large=interval(q),rate=dec(universal),
                low_excluded=interval(envelope(171418)),high_excluded=interval(envelope(171516)),
                lo_allowed=interval(envelope(171419)),hi_allowed=interval(envelope(171515)),
                maximum=interval(envelope(171467)))


def charges():
    # Replacing (H,b) by the ideal vertex at a fixed ACTUAL risk.
    lo_H=lo_b=10
    windows={}
    for j in range(171419,171516):
        r=F(j,499000)
        fLo=f(MIN,r)[0]
        fHi=f(TOP,r)[1]
        ds=lo(-TOP*(1+r))*(lo(MIN*r)-1-r*r*(hi(TOP)-1))
        a_H=100*lo(-HIGHU)*((1-RHO)*ds-RHO*fHi)
        a_b=100*lo(-HIGHU)*(ds+fLo)
        lo_H=min(lo_H,a_H)
        lo_b=min(lo_b,a_b)
        assert a_H>F('1.597') and a_b>F('9.81')
        limit=envelope(j)[1]-TARGET
        assert 0<limit<EPS
        w_lo=(1-r)*RHO-F('.2153')*limit
        w_hi=(1-r)*RHO+F('.1013')*limit
        gain=(-F('.0637')*limit*57729,F('.0558')*limit*57729)
        span=1000*(gain[1]-gain[0])
        windows[j]=(limit,w_lo,w_hi,*gain,span,-(-span//1))
    minimum=min(z[1] for z in windows.values())
    maximum=max(z[2] for z in windows.values())
    gain_min=min(z[3] for z in windows.values())
    gain_max=max(z[4] for z in windows.values())
    per=Counter(z[-1] for z in windows.values())
    rows={k:tuple(j for j,z in windows.items() if z[-1]==k) for k in (1,2,3)}
    return dict(H_rate=dec(lo_H),b_rate=dec(lo_b),offset=interval((minimum,maximum)),
                gain_offset=interval((gain_min,gain_max)),ticks=per,classes=rows),windows


if __name__=='__main__':
    data=dict(previous=old_proof(),planes=planes())
    data['charges'],windows=charges()
    print(json.dumps(data,indent=2))
    assert (HERE/'planes.json').read_bytes()==(json.dumps(data,indent=2)+'\n').encode('ascii')
    table=['risk_milli\tremaining_max\tfee_low\tfee_high\tgain_low\tgain_high\twidth_milli_max\tgrid_count_max']
    for j,(v,c0,c1,g0,g1,span,count) in windows.items():
        fields=[j,interval((v,v))[1],*interval((c0,c1)),*interval((g0,g1)),interval((span,span))[1],count]
        table.append('\t'.join(map(str,fields)))
    assert (HERE/'windows.tsv').read_bytes()==('\n'.join(table)+'\n').encode('ascii')
