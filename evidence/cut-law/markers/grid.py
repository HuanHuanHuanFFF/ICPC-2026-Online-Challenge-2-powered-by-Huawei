"""Direct log-loss enclosures, with a second rational test for raw score gaps."""
from decimal import Decimal, localcontext
from fractions import Fraction as F
from hashlib import sha256
import json
from math import factorial

from physical import Physical,rows

N=500000
UNIT=10**27
OUT=10**24


def loss(k,b):
    z=F((b+1600*N)*k+1600*N*N,b*N)
    assert abs(z)<F(1,400)
    centre=sum((-z)**d/d for d in range(2,13))
    error=abs(z)**13/(13*(1-abs(z)))
    return (centre-error)*UNIT*b//1,(centre+error)*UNIT*b//1+1


def direct_score(g,j,tick,extra):
    # Degree 26/27 alternating bounds with integer common denominator.
    a=g.base+1600*tick+extra
    p,q=a*N+tick*g.budget,g.budget*N
    assert 0<=p<q
    num=den=power=1
    for k in range(1,27):
        power*=-p
        num=num*k*q+power
        den*=k*q
    top=100*OUT*(5*j+tick)
    bottom=(5*j+499000)
    low=top*(27*q*num-power*p)//(27*q*den*bottom)
    high=top*num//(den*bottom)+1
    assert low<=high and high-low<=2
    return low,high


def inspect():
    g=Physical()
    table,phys=rows(g)
    b=g.budget
    by_k={k:loss(k,b) for k in range(-1021,22)}
    records=sha256()
    winners=set()
    seen=0
    maximum_runner=0
    least_lower=None
    smallest=None
    closest=None
    exact=0
    count=0
    separated=10**90
    for j in range(100001):
        pivot=N-5*j
        anchor=min(pivot,499000)
        options=[]
        for r in range(max(0,anchor-20),min(499000,anchor+20)+1):
            if r not in table:
                continue
            lo,hi=by_k[r-pivot]
            for e,c,m,z in table[r]:
                options.append((lo+e*UNIT,hi+e*UNIT,r,e,c,m,z))
        options.sort()
        a,h,*details=options[0]
        u,v,r2,e2,*_=options[1]
        assert h<u
        # Any tied runner has the same actual penalty and tick, or a strictly
        # separated bound. The top two are certified on the entire complement.
        for item in options[2:]:
            if item[0]<=v:
                assert item[2:4]==(r2,e2)
        outside=[UNIT*b//500]
        if anchor>=21:
            outside.append(by_k[anchor-21-pivot][0])
        if anchor+21<=499000:
            outside.append(by_k[anchor+21-pivot][0])
        assert min(outside)>v
        separated=min(separated,min(outside)-v)
        r,e,c,m,z=details
        winners.add((c,m,z))
        records.update(f'{j} {c} {m} {z} {r} {e}\n'.encode())
        if j in [0,1,199,200,201,202,203,58082,99998,99999,100000]:
            assert g.bill(g.chart(c,m,z))==(g.base+1600*r+e,r,r)
        maximum_runner=max(maximum_runner,v)
        gap=u-h
        if least_lower is None or gap<least_lower:
            least_lower=gap
        # All winning raw scores exceed 36. Discard this grid point only
        # when it cannot attain the smallest already certified gap.
        if smallest is None or 36*OUT*gap<=smallest*(b*UNIT+gap):
            low,high=direct_score(g,j,r,e)
            lo2,hi2=direct_score(g,j,r2,e2)
            raw_lower,raw_upper=low-hi2,high-lo2
            assert raw_lower>OUT//10**10
            if closest is None or raw_lower<closest:
                closest=raw_lower
            if smallest is None or raw_upper<smallest:
                smallest=raw_upper
                best=dict(j=j,first=details,second=list(options[1][2:]),first_interval=[low,high],
                          second_interval=[lo2,hi2],best_lower=raw_lower,best_upper=raw_upper)
            exact+=1
        count+=len(options)
        seen+=1
    assert maximum_runner<UNIT*b//100000
    y=F(g.base,b)+1+F(1,100000)
    assert 100*sum((-y)**k/factorial(k) for k in range(14))>36
    assert closest==best['best_lower'] and smallest-closest<=4
    for name in ['first','second']:
        r,e,c,m,z=best[name]
        assert g.bill(g.chart(c,m,z))==(g.base+1600*r+e,r,r)
        a,h=best[name+'_interval']
        assert (a+OUT//(2*10**10))//(OUT//10**10)==(h+OUT//(2*10**10))//(OUT//10**10)
        best[name+'_rounded']=(a+OUT//(2*10**10))//(OUT//10**10)
    assert best['first_rounded']>best['second_rounded']
    assert len(winners)==99802
    assert records.hexdigest()=='bcd1a1dd7ea5f5c36b30422bcd16c4c7f80615a5e34a2a0315adc48556f35fa7'
    with localcontext() as ctx:
        ctx.prec=36
        return dict(physical=phys,grid=seen,distinct=len(winners),winner_sha=records.hexdigest(),
                    options=count,raw_tests=exact,raw_scale=OUT,
                    min_log_lower=str(Decimal(least_lower)/(UNIT*b)),
                    max_runner_loss_upper=str(Decimal(maximum_runner)/(UNIT*b)),
                    outside_margin_lower=str(Decimal(separated)/(UNIT*b)),
                    minimum_raw_gap=[str(Decimal(x)/OUT) for x in (closest,smallest)],tight=best)


if __name__=='__main__':
    assert __debug__
    print(json.dumps(inspect(),indent=2))
