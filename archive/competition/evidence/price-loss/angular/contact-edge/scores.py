"""Fixed all-legal input: compare exact monetary formulas and all uniform grid contacts."""
from fractions import Fraction as F
from hashlib import sha256
import json

from read import Layout,core,phase_word


K=99800
M=53138
SCALE=10**18


def exp_interval(cost,risk,budget):
    # Degrees 28 and 29 bracket exp(-x), x in [0,2].
    p=500000*cost+budget*risk
    q=500000*budget
    assert 0<=p<=2*q
    a=b=term=1
    for k in range(1,29):
        term*=-p
        a,b=a*q*k+term,b*q*k
    return (29*q*a-p*term,29*q*b,a,b)


def raw(j,r,factors):
    a,b,c,d=factors
    num=100*(5*j+r)*SCALE
    den=5*(K+j)
    lo=a*num//(b*den)
    hi=-(-c*num//(d*den))
    assert hi-lo<=2
    return lo,hi


def run():
    g=Layout()
    opts,report=core(g)
    base=report['low'][0]
    top=report['high'][0]
    direct=sha256()
    for m in range(53600):
        word=phase_word(g,opts,m)
        c,quality,risk=g.bill(word)
        t=5*m-m%2
        assert (c,quality,risk)==(base+5*g.total*t,100*t,t)
        assert all(24<=i<47 for i in word[:2])
        direct.update(f'{m},{c},{quality},{risk}\n'.encode())
    swapped=phase_word(g,opts,35128)
    swapped[0],swapped[1]=swapped[1],swapped[0]
    assert g.bill(swapped)==(378413699197,17564000,175641)
    assert g.p[274+67]==10000
    L=1/(F(25*g.total,g.budget)+F(1,100000))
    assert F('53137.509')<L<F('53137.510')
    assert F(base,g.budget)<F('.000008')
    d1=min(h*h/(2*L*(L+h))-a*a/(2*L*(L-a))
           for h,a in [(F('.5'),F('.3')),(F('.7'),F('.5'))])
    d2=F('.8')*(1/L-F(1,M))
    # Nonstandard low-suffix words pay at least one of the three surcharges.
    d3=min(F(1,500000),F(min(g.o[:24])*9999,g.budget),
           F(report['prefix']['least_prefix'][0],g.budget))-F(1,2*L*(L-1))
    assert d3>d2>d1>F('2.8e-11')
    assert 19*d1/(1+d1)>F('5.3e-10')
    loexp=exp_interval(base,0,g.budget)
    hiexp=exp_interval(top,499000,g.budget)
    seen=set()
    mind=100*SCALE
    highs=[]
    trace=sha256()
    for j in range(100001):
        m=max(0,M-j)
        if m:
            seen.add(m)
        t=5*m-m%2
        cost=base+5*g.total*t
        value=raw(j,t,exp_interval(cost,t,g.budget) if m else loexp)
        low=raw(j,0,loexp)
        high=raw(j,499000,hiexp)
        assert value[0]>19*SCALE and high[1]<16*SCALE
        if m:
            assert value[0]>low[1]
        gap=(value[0]-max(low[1],high[1]),value[1]-max(low[0],high[0]))
        highs.append((gap,j,m,value,low,high))
        mind=min(mind,value[0])
        trace.update(f'{j},{m},{value[0]},{value[1]}\n'.encode())
    assert len(seen)==M
    peak=max(highs)
    assert all(peak[0][0]>entry[0][1] for entry in highs if entry is not peak)
    assert peak[1]==18010 and peak[0][0]>8*SCALE
    c1,g1,r1=g.bill(phase_word(g,opts,peak[2]))
    report.update(M=M,L=str(L),charges=[c1,g1,r1],scale=SCALE,min_log_bound=str(d1),
                  winner_floor=mind,peak=peak,physical_sha256=direct.hexdigest(),grid_sha256=trace.hexdigest())
    return report


if __name__=='__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))
