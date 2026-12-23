"""Cross-check the native triangle k=216 by direct integer rows and exact binary64 steps."""
from pathlib import Path
from fractions import Fraction as F
from collections import Counter
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from grid_precision import count,margin
from region import W,A,HI,N,D,CH,m,box,t0

CL,CM = 10118764,1171086248851
M = 500000
LOW = 7593196
assert N==LOW+W and D==CH-CL
data = [(LOW,CL,0),(N,CH,HI),(LOW+47200*216-200000,CL,432000),(LOW+A,CM,m)]


def rnd(x):
    # Round a normal rational to 53 significant bits. Zero is exact.
    if not x:
        return F(0)
    v = abs(x)
    e = v.numerator.bit_length()-v.denominator.bit_length()
    if v<F(2)**e:
        e -= 1
    assert -1022<=e<1023 and F(2)**e<=v<F(2)**(e+1)
    step = F(2)**(e-52)
    return round(x/step)*step


def normalized(i,j,s):
    assert rnd(F(i,s))==F(i,s) and rnd(F(j,s))==F(j,s)
    result = []
    for g,c,r in data:
        q = rnd(F(g,N))
        fee = rnd(F(i,s)*rnd(F(c,CH)))
        risk = rnd(F(j,s)*rnd(F(r,M)))
        first = rnd(rnd(q-fee)-risk)
        second = rnd(q-rnd(fee+risk))
        raw = rnd(rnd(q-rnd(rnd(F(i,s)*c)/CH))-rnd(rnd(F(j,s)*r)/M))
        assert first==g/N-(i/s)*(c/CH)-(j/s)*(r/M)
        result.append((first,second,raw))
    return tuple(values[-1]-max(values[:-1]) for values in zip(*result))


def direct(bits):
    s = 2**bits
    lo,hi = s*2066//10000,s*2072//10000+1
    assert F(lo,s)<box(216)[2]*M/N<t0*M/N<F(hi,s)
    # Smallest integer beating H and largest integer beating L.
    den_right = N*(CM-CL)*M
    den_left = N*(CH-CM)*M
    top = A*s*CH*M
    base = (W-A)*s*CH*M
    risk_right = m*N*CH
    risk_left = (HI-m)*N*CH
    pts = []
    for j in range(lo,hi+1):
        x = (base-risk_left*j)//den_left+1
        if x*den_right>=top-risk_right*j:
            continue
        # Each surviving positive segment fits between adjacent grid columns.
        assert (x+1)*den_right>=top-risk_right*j
        if margin(216,F(x,s),F(j,s))>0:
            pts.append((x,j))
    assert len(pts)==count(216,s,s,True)
    return pts


def audit(bits):
    s = 2**bits
    pts = direct(bits)
    answers = []
    cache = {}
    for b in range(29,bits+1):
        freq = [Counter() for _ in range(3)]
        first = {}
        split = {}
        three = 0
        scale = 2**(bits-b)
        for x,y in pts:
            if x%scale or y%scale:
                continue
            i,j = x//scale,y//scale
            gap = margin(216,F(x,s),F(y,s))
            assert gap>0
            if (x,y) not in cache:
                cache[x,y] = normalized(i,j,2**b)
            diffs = cache[x,y]
            for series,delta in zip(freq,diffs):
                series[(delta>0)-(delta<0)] += 1
            if len({(g>0)-(g<0) for g in diffs})==3:
                three += 1
                if not split:
                    split = dict(i=i,j=j,exact=str(gap),rounded=[str(g) for g in diffs])
            if diffs[0]<0 and not first:
                first = dict(i=i,j=j,exact=str(gap),rounded=[str(g) for g in diffs])
        groups = [[g[-1],g[0],g[1]] for g in freq]
        assert sum(groups[0])==count(216,2**b,2**b,True)
        answers.append(dict(bits=b,classes=groups,counter=first,three=three,split=split))
    assert len(cache)==len(pts)
    assert max(x+y for x,y in pts)<s
    assert 2**40*N*CH*M<2**127<2**41*N*CH*M
    return answers


if __name__=="__main__":
    print(json.dumps(audit(40),indent=2))
