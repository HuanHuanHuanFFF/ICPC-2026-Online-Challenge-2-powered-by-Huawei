"""The risk-only conclusion does not require the middle (equal) weight family."""
from pathlib import Path
import json
from enclosure import F,lo,hi,dec,interval
from planes import BETA,TOP,TARGET,EPS,RHO,peak,peak_w,envelope

HERE=Path(__file__).resolve().parent


def verify():
    d=F('.01')
    omega=(1-d,1+d)
    coarse=F('1.8')
    big=100*(peak(coarse)[1]+d*hi(-1))
    assert big<TARGET
    # At the two uncapped corners on the axes, even the smaller slope
    # gives a strict upper plane. The cap itself satisfies it by choice.
    assert hi(-F('.8'))<lo(-2)+(1-hi(-coarse))*(1-d)*F('.802')/F('2.01')
    correction=100*d*hi(-1)/((2*coarse-d*F('.198'))*coarse)
    assert correction<F('.057')
    derivative=F(1)
    for i in range(10):
        x,y=[coarse+F(j,50) for j in (i,i+1)]
        a,b=peak_w(y)[0],peak_w(x)[1]
        derivative=min(derivative,lo(-y)-((1-b*b)*hi(-x)+b*b)*hi(-x*a))
    assert derivative>F('.013')
    H_rate=100*lo(-F('.198'))*((1-RHO)*derivative-RHO)-correction
    b_rate=100*lo(-F('.198'))*peak(coarse)[0]
    assert H_rate>1 and b_rate>6
    # Now the risk grid excludes the noncorner part of the clipping edge.
    assert EPS<F('.00000041') and TOP-EPS>F('1.9979966')
    s=F('1.9979966')
    a,b=s-BETA,TOP-BETA
    l,h=lo(-TOP),hi(-s)
    step=F(1,499000)
    slopes=[]
    for w in omega:
        t=w*(1-h)/(w*b+BETA)
        u=w*(1-l)/(w*a+BETA)
        assert 0<t and 1-h-u*b>0
        assert hi(-a)<1-b*u
        assert hi(EPS-BETA)<l+a*t
        assert hi(EPS-BETA*step)<1-(1-l-a*t)*step
        slopes.append((t,u))
    L,R=F('.342'),F('.345')
    assert slopes[0][1]<l+L*(1-l) and h+R*(1-h)<slopes[1][0]
    assert L<peak_w(TOP)[0] and peak_w(s)[1]<R
    assert envelope(171418)[1]<TARGET and envelope(171516)[1]<TARGET
    return dict(coarse_upper=dec(big),correction=dec(correction),derivative_min=dec(derivative),
                H_rate=dec(H_rate),b_rate=dec(b_rate),slopes=[interval(v) for v in slopes])


if __name__=='__main__':
    values=verify()
    print(values)
    assert (HERE/'two_rays.json').read_bytes()==(json.dumps(values,indent=2)+'\n').encode('ascii')
