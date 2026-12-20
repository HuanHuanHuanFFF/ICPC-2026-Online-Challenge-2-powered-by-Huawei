"""Two neighbouring-grid candidates for the endpoint-ratio relaxation."""
from fractions import Fraction as F
from pathlib import Path
from math import log1p
import csv
import json

from frontier import K,bracket_index,arc,neg

HERE=Path(__file__).resolve().parent
RHO=F(10120013,3408509470013)
MAX=F(999,500)-RHO


def common(d,rho):
    assert 1<d
    return neg((d-F(499,500))*rho/(1-rho))


def bound(m,rho):
    n=m-1
    t=min(F(999,500)-rho,F(K,max(1,n)))
    k=bracket_index(t)
    a,b=neg(t)
    xe=(t*a/(1-a),t*b/(1-b))
    xm=1-(n-k)*(1+t)/(K+n)
    assert not xe[0]<=xm<=xe[1]
    l,h=min(xm,xe[0]),min(xm,xe[1])
    assert 0<=l<=h<1
    p,q=common(t,rho)
    left=(100*p*(neg(1-l)[0]/(h+t)-b),100*q*(neg(1-h)[1]/(l+t)-a))
    # Certify two rational sides of a log without trusting floating rounding.
    unit=10**14
    trial=int(log1p(K/(k+1))*unit)
    lo,hi=F(trial-2,unit),F(trial+2,unit)
    assert 1<lo<hi<t
    assert neg(lo)[0]>F(k+1,K+k+1)>neg(hi)[1]
    right=(arc(lo)[0]*common(hi,rho)[0],arc(hi)[1]*common(lo,rho)[1])
    assert left[1]<right[0] or right[1]<left[0]
    return (k if left[0]>right[1] else k+1,
            max(left[0],right[0]),max(left[1],right[1]))


def run():
    assert 0<RHO<F(1,1500)
    assert F(K,49951)<MAX<F(K,49950)<F(999,500)
    for cap in (MAX,F(999,500)):
        k=bracket_index(cap)
        assert k==15656
        a,b=neg(cap)
        assert (K-49950*cap)/(1+cap)<a*(K+k)-k
        assert b*(K+k)-k<(K-49949*cap)/(1+cap)
    assert bracket_index(F(K,K-1))==58080
    assert F(58081,K+58081)<neg(F(1))[0]
    checks={1,49949,49950,49951,49952,50000,51000,52000,53000,53138,53139,
            53599,53600,65000,75000,87599,90000,99799,99800}
    scale=10**12
    sample={}
    worst=F(0),0
    with (HERE/'frontier.csv').open() as f:
        physical={int(r['M']):r for r in csv.DictReader(f)}
    assert set(physical)==set(range(49951,53600))
    for m in sorted(checks|set(physical)):
        j,lo,hi=bound(m,RHO)
        assert hi-lo<F(1,scale)
        if m in physical:
            row=physical[m]
            a,b,c=(F(int(row[k]),scale) for k in ('D_floor_12','D_ceil_12','U_floor_12'))
            assert a<=b<lo<hi<c
            worst=max(worst,(hi-a,m))
        if m in checks:
            i,x,y=bound(m,F(0))
            assert hi<x
            sample[m]=[j,lo*scale//1,-(-hi*scale//1),i,x*scale//1,-(-y*scale//1)]
    assert sample[1]==sample[49949]==sample[49950]
    assert sample[49951][2]<sample[49950][1]
    assert sample[53139][2]<8*scale<sample[53138][1]
    return dict(rho=str(RHO),scale=scale,largest_difference_M=worst[1],
                maximum_difference_upper=-(-worst[0]*scale//1),
                columns=['j_ratio','U_ratio_lo','U_ratio_hi','j_unconstrained','U_lo','U_hi'],
                sample=sample)


if __name__=='__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))
