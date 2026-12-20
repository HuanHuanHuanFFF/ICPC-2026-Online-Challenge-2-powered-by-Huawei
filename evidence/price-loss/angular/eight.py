"""Integer-grid separation at M=53139 and the two explicit near-frontier fixtures."""
from fractions import Fraction as F
import json

from bounds import neg, show
from contacts import prove, peak
from direct import Fixture


def arc(d):
    low,high=neg(d)
    a=d*low/(1-low)
    b=d*high/(1-high)
    return 100*((1-high)/d*neg(1-a)[0]-high),100*((1-low)/d*neg(1-b)[1]-low)


def obstruction():
    K=99800
    N=53138
    lower=F('1.8781136')
    upper=F(K,N)
    assert arc(lower)[1]<8 and arc(upper)[1]<F('8.000030')
    assert arc(F(K,N+1))[1]<8
    v,u=neg(upper)[0],neg(lower)[1]
    assert F('.15')<v<u<F('.16')
    assert 1/u>1+lower+lower**2 and 1/u>1+2*upper
    e0=(1/u-1)
    min_beta=((N+K)*lower/(1/neg(lower)[0]-1)+N*lower-K)/(1+lower)
    max_beta=K/e0
    assert min_beta>F('18010.35') and max_beta<F('18010.69')
    assert 1/upper-u/(1-u)>F('.2') and 1/lower-v/(1-v)<F('.5')
    for theta in [F('.2'),F('.5')]:
        assert 100*((theta+(1-theta)*u)*neg(theta*lower)[1]-v)<8
    assert F('.5')*neg(upper/2)[0]>F('.18')
    loss=100*F('.18')*F('.84')*F('.3')/117811
    assert loss>F('.000038') and arc(upper)[1]-loss<8
    return dict(beta=[show(min_beta),show(max_beta)],continuous_low=show(arc(lower)[1]),
                continuous_high=show(arc(upper)[1]),required_discrete_loss=show(loss),
                upper_exhibited=show(arc(upper)[1]-loss))


def fifty():
    f=Fixture('fifty')
    g=Fixture('dense')
    assert f.r==g.r and f.g==g.g and f.edges==g.edges and f.win==g.win
    assert all(a[1:]==b[1:] and a[0]==15693 for a,b in zip(f.jobs,g.jobs))
    row=peak(f.B,4200,50000)
    assert row['D_floor_12']>8209493409768
    return dict(data=row,source_sha256=f.sha)


if __name__=='__main__':
    assert __debug__
    candidate=prove('eight',4200,63,45,53124)
    assert candidate['sample']['D_floor_12']>8*10**12
    print(json.dumps(dict(eight=candidate,upper=obstruction(),fifty=fifty()),indent=2))
