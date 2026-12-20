"""Pointwise integer brackets for the fixed 100001 quality levels and the two bands."""
from fractions import Fraction as F
from pathlib import Path
import argparse
import json
import hashlib
import gzip
from dataclasses import replace

import fixture
import check_graph

HERE = Path(__file__).resolve().parent
SCALE = 10**25
BANDS = (5,171323)
MAX_TICK = 499000


def exp_bounds(tick,fee=500):
    """exp(-fee/10**15-tick/500000), degrees 27 and 26."""
    num,den = fee+2_000_000_000*tick, 10**15
    assert 0 < num < den
    a = b = term = 1
    for t in range(1,27):
        term *= -num
        a,b = a*t*den+term, b*t*den
    lo = (a*27*den-term*num)*SCALE//(b*27*den)
    hi = -(-a*SCALE//(b))
    assert 0<lo<=hi<=lo+2
    return lo,hi


def interval(lo,hi,den,places=18):
    base = 10**places
    a,b = lo*base//den,-(-hi*base//den)
    assert 0<=a<=b<=a+1
    return [f"{v//base}.{v%base:0{places}}" for v in (a,b)]


def expected(s,low,high,equal):
    if s<=(0 if low or equal else 19):
        return low
    if s>=(99800 if high or equal else 99780):
        return MAX_TICK
    return 5*s if s<=65536 else 5*s-2


def label(t):
    if t in (0,1,MAX_TICK):
        return "high" if t==MAX_TICK else "low"
    i = int(t%5==3)
    digit,r = divmod(t-BANDS[i],5)
    assert r==0 and 0<=digit<65536
    return i,digit


def certify(g,literal,low=0,high=0,equal=False):
    # Uniform upper bound for all discarded paths, against each proposed champion.
    a = F(100001,50_000_000)
    assert a*a/(2*(1-a))+F(1,50_000_000)<F(3,10**6)
    assert 16*(1-F(3,10**6)-1/(1+F(1,500)))>F(3,100)
    assert F(19,100000)**2/(2*(1-F(19,100000)))<F(1,50_000_000)
    assert F(20,100000)**2/2==F(1,50_000_000)
    assert low in (0,1) and high in (0,1) and low+high<=1
    ticks = [low,MAX_TICK]+[start+5*i for start in BANDS for i in range(65536)]
    fees = {}
    if equal:
        assert low==high==0
        for key in ("low","high",(0,0),(0,1),(1,0),(1,1)):
            fees[key] = g.judge(literal(key)).C
        assert fees["low"]==fees["high"]==7353
        assert all(7353<fees[k]<=7395 for k in fees if isinstance(k,tuple))
    def cost(r):
        if not equal:
            return 500
        key = label(r)
        return fees[key if isinstance(key,str) else (key[0],key[1]%2)]
    table = {r:exp_bounds(r,cost(r)) for r in ticks}
    assert len(table)==131074
    winners = set()
    hist = {"low":0,"high":0,"band0":0,"band1":0}
    counts = 0
    min_gap = max_end_gap = None
    other_gap_lower = other_end_upper = None
    def toll(t):
        if equal:
            return 0
        return low if t==low else high if t==MAX_TICK else 1
    for r in ticks[2:]:
        # All interior pairs lie strictly below the chord in (risk, gain).
        if equal:
            assert cost(r)>fees["low"]
        else:
            assert (100*r-1-99*low)*(MAX_TICK-low) < (100*MAX_TICK-high-99*low)*(r-low)
    examples = []
    for j in range(100001):
        s = 100000-j
        t = expected(s,low,high,equal)
        assert abs(500*j+100*t-toll(t)-50_000_000) <= 100_001
        # The real peak on each constant-fee band is 5s+1/100 (5s for equal).
        # Retain two on either side within each constant-fee sub-band.
        candidates = [low,MAX_TICK]
        for start in BANDS:
            for offset in ([0,5] if equal else [0]):
                base = start+offset
                step,n = (10,32768) if equal else (5,65536)
                k = max(0,min(n-1,(5*s-base)//step))
                candidates.extend(base+step*i for i in range(max(0,k-1),min(n,k+3)))
        assert t in candidates
        den = SCALE*(500*j+49_900_000)
        def score(r):
            coeff = 100*(500*j+100*r-toll(r))
            a,b = table[r]
            return a*coeff,b*coeff
        best_lo,best_hi = score(t)
        rivals = [(score(r),r) for r in candidates if r!=t]
        second_lo = max(bounds[0] for bounds,_ in rivals)
        second_hi = max(bounds[1] for bounds,_ in rivals)
        gap = best_lo-second_hi
        assert gap*10**10>den
        counts += len(rivals)
        if min_gap is None or gap*min_gap[2]<min_gap[0]*den:
            if min_gap:
                other_gap_lower = min_gap
            min_gap=(gap,best_hi-second_lo,den,j,t)
        elif other_gap_lower is None or gap*other_gap_lower[2]<other_gap_lower[0]*den:
            other_gap_lower=(gap,best_hi-second_lo,den,j,t)
        end_lo,end_hi = map(max,zip(score(low),score(MAX_TICK)))
        if max_end_gap is None or (best_lo-end_hi)*max_end_gap[2]>max_end_gap[0]*den:
            if max_end_gap and (other_end_upper is None or
                                max_end_gap[1]*other_end_upper[2]>other_end_upper[1]*max_end_gap[2]):
                other_end_upper=max_end_gap
            max_end_gap=(best_lo-end_hi,best_hi-end_lo,den,j,t)
        elif other_end_upper is None or (best_hi-end_lo)*other_end_upper[2]>other_end_upper[1]*den:
            other_end_upper=(best_lo-end_hi,best_hi-end_lo,den,j,t)
        winners.add(t)
        key = label(t)
        hist[key if isinstance(key,str) else f"band{key[0]}"]+=1
        if j in (0,200,220,221,34463,34464,58082,99980,99981,100000):
            chart = replace(g,Q=500*j,quality=(0,)+(j,)*500)
            actual = chart.judge(literal(key))
            assert actual.legal and actual.R==t
            assert F(best_lo,den)<=F(actual.score)<=F(best_hi,den)
            examples.append(dict(j=j,label=key,risk_milli=t,
                                 score=interval(best_lo,best_hi,den),
                                 endpoint_loss=interval(max(0,best_lo-end_hi),max(0,best_hi-end_lo),den)))
    assert len(winners)==99762+19*low+20*high+39*equal
    assert other_gap_lower[0]*min_gap[2]>min_gap[1]*other_gap_lower[2]
    assert other_end_upper[1]*max_end_gap[2]<max_end_gap[0]*other_end_upper[2]
    assert min_gap[1]*100<3*min_gap[2]
    return dict(qualities=100001,distinct=len(winners),histogram=hist,examples=examples,
                nearest_comparisons=counts,minimum_gap_j=min_gap[3],
                minimum_gap=interval(*min_gap[:3]),max_endpoint_loss_j=max_end_gap[3],
                max_endpoint_loss=interval(*max_end_gap[:3]))


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--record",action="store_true")
    parser.add_argument("--equal",action="store_true",help="the equal-endpoint fee variant")
    args=parser.parse_args()
    assert __debug__
    name="equal" if args.equal else "rotations"
    raw = gzip.decompress((HERE/f"{name}.in.gz").read_bytes())
    assert raw==fixture.graph(equal=args.equal)
    physical,g,literal = check_graph.audit(args.equal)
    results=certify(g,literal,equal=args.equal)
    output=(json.dumps(dict(graph=physical,results=results),indent=2)+"\n").encode()
    path=HERE/("equal.json" if args.equal else "results.json")
    if args.record and not path.exists():
        with path.open("xb") as f:
            f.write(output)
    assert output==path.read_bytes()
    print(hashlib.sha256(output).hexdigest())
    print({k:v for k,v in results.items() if k!="examples"})


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("run without -O")
    main()
