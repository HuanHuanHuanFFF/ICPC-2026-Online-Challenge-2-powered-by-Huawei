"""The fixed uniform-quality grid: exact scalar upper bound and 3649 physical budgets."""
from fractions import Fraction as F
from math import log1p
from pathlib import Path
from hashlib import sha256
import json
import sys

from scores import exp_interval,raw,SCALE

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from bounds import neg

K=99800
BASE=9613997
HIGH=1075070183275
ETA=25*430886


def bracket_index(t):
    e,f=neg(t)
    k=K*e//(1-e)
    assert k<K*e/(1-e)<=K*f/(1-f)<k+1
    return k


def arc(t):
    e,f=neg(t)
    a,b=t*e/(1-e),t*f/(1-f)
    return 100*((1-f)*neg(1-a)[0]/t-f),100*((1-e)*neg(1-b)[1]/t-e)


def relaxed(m):
    n=m-1
    t=F(K,n)
    lower=bracket_index(t)
    j=lower+1
    a,b=neg(1-F(lower,n))
    c,d=neg(t)
    left=(100*(a/(t+F(lower,n))-d),100*(b/(t+F(lower,n))-c))
    # Floating log is used only to nominate endpoints. Verify both by rationals.
    base=10**14
    point=int(log1p(K/j)*base)
    lo,hi=F(point-1,base),F(point+2,base)
    assert 1<lo<hi<t
    assert neg(lo)[0]>F(j,K+j)>neg(hi)[1]
    right=(arc(lo)[0],arc(hi)[1])
    assert left[1]<right[0] or right[1]<left[0]
    winner=lower if left[0]>right[1] else j
    return winner,max(left[0],right[0]),max(left[1],right[1])


def real(m):
    b=-(-ETA*100000*(100*m-49)//(10000000-100*m+49))
    # The wide bound on all costs is not needed for a winner. The two supports
    # and every canonical row are affordable at even the smallest budget.
    assert BASE+ETA*53600<HIGH<=b<=10**15
    L=1/(F(ETA,b)+F(1,100000))
    t=F(998,1000)+F(HIGH-BASE,b)
    assert F('0.48999')<m-L<=F('0.49') and m-1<K/t<m
    assert BASE*100000 < b and HIGH-BASE==ETA*K-722
    assert F(662133420,b)>F('1e-5') and F(2486*9999,b)>F('1e-5')
    for x,y in [(F('.3'),F('.5')),(F('.5'),F('.7'))]:
        assert y*y/(2*L*(L+y))-x*x/(2*L*(L-x))>F('2.7e-11')
    assert F(1,L)-F(1,m)>F('1e-10')
    assert 100*L/K*neg(1+F(BASE,b)+F('1e-9'))[0]>18
    assert 100*neg(F(HIGH,b)+F('0.998'))[1]<16
    before=exp_interval(BASE,0,b)
    after=exp_interval(HIGH,499000,b)
    k=bracket_index(t)
    assert 2<k<m-2
    options=[]
    for j in [k-1,k,k+1,k+2,m-1,m]:
        r=m-j
        v=5*r-r%2
        w=raw(j,v,exp_interval(BASE+ETA*v//5,v,b))
        l,h=raw(j,0,before),raw(j,499000,after)
        options.append((w[0]-max(l[1],h[1]),w[1]-max(l[0],h[0]),j))
    options.sort(reverse=True)
    assert options[0][0]>max(x[1] for x in options[1:])
    a,z,j=options[0]
    return b,j,F(a,SCALE),F(z,SCALE)


def run():
    out=['M,budget,j_best,j_scalar,D_floor_12,D_ceil_12,U_floor_12,U_ceil_12']
    count=0
    max_loss=0
    worst=None
    best=(F(0),0)
    sample={}
    for m in range(49951,53600):
        jref,lb,ub=relaxed(m)
        b,j,lo,hi=real(m)
        assert hi<lb and ub-lb<F('1e-12')
        assert lo>8 if m<=53138 else hi<8
        count+=int(lo>8)
        extra=ub-lo
        if extra>max_loss:
            max_loss=extra
            worst=m
        best=max(best,(lo,m))
        rec=[m,b,j,jref,lo*10**12//1,-(-hi*10**12//1),lb*10**12//1,-(-ub*10**12//1)]
        if m in [49951,50000,51000,52000,53000,53138,53139,53599]:
            sample[m]=rec
        out.append(','.join(map(str,rec)))
    table=('\n'.join(out)+'\n').encode()
    summary=dict(rows=len(out)-1,above_eight=count,maximum_difference_ceiling_12=-(-max_loss*10**12//1),
                 largest_difference_M=worst,best_sample_M=best[1],sample=sample,table_sha256=sha256(table).hexdigest())
    return table,summary


if __name__=='__main__':
    assert __debug__
    table,data=run()
    assert table==(HERE/'frontier.csv').read_bytes()
    print(json.dumps(data,indent=2))
