"""Independent audit of the single fixed all-legal constant-cost text fixture."""
from fractions import Fraction as F
from hashlib import sha256
from math import factorial, prod
from pathlib import Path
import gzip
import json


FIXED = Path(__file__).resolve().parents[2]/'panel-identification/transfer/rotations.in.gz'


def millis(text):
    a, _, b = text.partition(b'.')
    assert 1<=len(a)<=3 and a.isdigit() and len(b)<=3
    return int(a)*1000+int(b.ljust(3,b'0'))


def profile():
    data = gzip.decompress(FIXED.read_bytes())
    digest = sha256(data).hexdigest()
    assert digest == '77aa96954a683a93fe1ec08d3b93fd87607af444b8db2e73e88237f0549f4c38'
    tok = iter(data.split())
    assert [int(next(tok)) for _ in range(3)] == [500,1,10**15]
    for _ in range(500):
        assert [millis(next(tok)),int(next(tok)),int(next(tok)),int(next(tok))] == [58082,0,1,1]
    gain,risk = [[[millis(next(tok)) for _ in range(500)] for _ in range(500)] for _ in range(2)]
    assert all(0<=s<=100000 for row in gain for s in row)
    assert all(0<=r<=1000 for row in risk for r in row)
    assert all(risk[i][i]==gain[i][i]==0 for i in range(500))
    defect = [[100*r-s for r,s in zip(risk[i],gain[i])] for i in range(500)]
    assert {x for row in defect for x in row}=={0,1,100000}
    assert int(next(tok)) == 0
    win = [(int(next(tok))-1,int(next(tok))) for _ in range(500)]
    assert next(tok,None) is None
    blocks = [list(range(i,j)) for i,j in sorted(set(win))]
    assert [i for block in blocks for i in block]==list(range(500))
    for block in blocks:
        assert all(win[i]==(block[0],block[-1]+1) for i in block)
    assert blocks[0]==[0] and blocks[-1]==[499]
    assert len(blocks)==26

    # No use of named channels or the asserted bit weights. Every simple path
    # in each physically checked induced cycle has one of these two senses.
    row = {(0,0):1}
    counts = []
    for index, group in enumerate(blocks[1:],1):
        if len(group)==1:
            candidates = [(group[0],group[0],0,0)]
        else:
            edges = {u:[i for i in group if i!=u and defect[u][i]<100000] for u in group}
            assert all(len(e)==2 and all(u in edges[v] for v in e) for u,e in edges.items())
            starts = [v for v in group if any(defect[u][v]<100000 for u in blocks[index-1])]
            stops = [u for u in group if any(defect[u][v]<100000 for v in blocks[index+1])]
            candidates = []
            for first in starts:
                for second in edges[first]:
                    seq = [first,second]
                    while len(seq)<len(group):
                        left,right = edges[seq[-1]]
                        seq.append(left if left!=seq[-2] else right)
                    assert sorted(seq)==group and first in edges[seq[-1]]
                    if seq[-1] in stops:
                        r,d = [sum(tab[u][v] for u,v in zip(seq,seq[1:])) for tab in [risk,defect]]
                        candidates.append((first,seq[-1],r,d))
            assert len(candidates)==6
        # Coefficient of X^t counts prefixes at this tail and defect with
        # risk t. Disjoint supports certify that 0/1 bit storage is exact.
        acc = {}
        for (prev,old),support in row.items():
            for first,last,r,d in candidates:
                if defect[prev][first]==100000:
                    continue
                key = last, old+d+defect[prev][first]
                values = support << (r+risk[prev][first])
                before = acc.get(key,0)
                assert not (before & values), (index,key,(before & values).bit_length()-1)
                acc[key] = before | values
        counts.append(sum(y.bit_count() for y in acc.values()))
        row = acc
    series = ((1 << (5*65536))-1)//31
    assert row == {(499,0):1 | (1<<499000), (499,1):(series<<5) | (series<<171323)}
    return dict(sha256=digest, legal_count=str(prod(factorial(len(group)) for group in blocks)),
                no_default_prefix_counts=counts, final_defects={d:v.bit_count() for (_,d),v in row.items()})


def exp_bounds(x):
    term = total = F(1)
    for i in range(1,10):
        term *= -x/i
        total += term
    return total,total-term


def gap():
    n = 50_000_000
    low = lambda b: F(b*b,2*n*(n+b))
    high = lambda b: F(b*b,2*n*(n-b))
    tick = F(1,n)
    assert high(9500)<tick and F(10000**2,2*n*n)==tick
    # Every case except s=20 against the low endpoint.
    bounds = [
        100000*tick-tick-high(100000),          # paths using any default arc
        tick-high(9500),                         # low endpoint beats either band, s<=19
        low(200000)-high(100000),                # other endpoint on the two tails
        low(201)-high(1),                        # band A vs another band row
        low(299)-high(201),                      # band B vs another band row
        low(10500)-tick-high(201),               # either band vs the nearer endpoint
        low(201),                                # high endpoint vs bands up to s=99800
        tick,                                    # high endpoint when s>99800
    ]
    assert min(bounds)>F('8.07e-12')
    assert F(100*(n-100000),99900000)*F(4,11)>18
    assert 18*min(bounds)/(1+min(bounds))>F('1.45e-10')
    special = F(10000**2,2*n*n)+F(10000**3,3*n**3)-tick-high(1)
    assert 49*special/(1+special)>F('1.30e-10')
    j = 99980
    def value(t,d):
        coeff = F(100*(500*j+100*t-d),500*j+49900000)
        return tuple(coeff*x for x in exp_bounds(F(500,10**15)+F(t,500000)))
    a,b = value(100,1)
    c,d = value(0,0)
    assert a>49
    assert F('1.33463477e-10') < a-d <= b-c < F('1.33463478e-10')
    assert int(a*10**10+F(1,2))==int(b*10**10+F(1,2))
    assert int(c*10**10+F(1,2))==int(d*10**10+F(1,2))
    earned = set()
    for s in range(100001):
        k = 0 if s<=19 else 499000 if s>=99780 else 5*s if s<=65536 else 5*s-2
        earned.add(k)
    assert len(earned)==99762
    return dict(distinct=len(earned), closest_j=j, closest_gap=[float(a-d),float(b-c)],
                best_plus_runner_rounded_ticks=[int(a*10**10+F(1,2)),int(c*10**10+F(1,2))],
                all_other_comparisons_above='1.45e-10')


if __name__=='__main__':
    assert __debug__
    print(json.dumps(dict(matrix=profile(),margins=gap()),indent=2))
