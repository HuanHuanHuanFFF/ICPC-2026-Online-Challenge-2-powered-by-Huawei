"""Read only the two designated bundles. Do not execute any archived code."""
from collections import Counter
import csv
from decimal import Decimal, localcontext
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations,permutations
import json
from math import gcd,prod
from pathlib import Path
import tarfile


ARCHIVE = (Path(__file__).resolve().parents[2] /
           'validation/relay-verification-20261220/continuation-sealed.tar.gz')


def det(rows):
    n = len(rows)
    def term(p):
        parity = sum(p[i]>p[j] for i in range(n) for j in range(i+1,n))
        return (-1)**parity * prod(rows[i][j] for i,j in enumerate(p))
    return sum(term(p) for p in permutations(range(n)))


def support4():
    grouped = Counter()
    partition_values = []
    tried = 0
    for k in range(1,5):
        for labels in combinations(range(1,15),k):
            tried += 1
            incidence = [[(s>>i)&1 for s in labels] for i in range(4)]
            for rows in combinations(incidence,k):
                denominator = det(rows)
                if denominator:
                    break
            if not denominator:
                continue
            numerators = [det([r[:j]+[1]+r[j+1:] for r in rows]) for j in range(k)]
            if not all(v*denominator>0 for v in numerators):
                continue
            if not all(sum(x*v for x,v in zip(row,numerators)) == denominator for row in incidence):
                continue
            w = [F(a,denominator) for a in numerators]
            signature = min(tuple(sorted((''.join(str(1+i) for i,j in enumerate(perm) if (s>>j)&1),a)
                                         for s,a in zip(labels,w))) for perm in permutations(range(4)))
            grouped[signature] += 1
            if all(a==1 for a in w):
                partition_values.append(prod(1+F(sum(x for j,x in enumerate([2,2,-3,-1]) if (s>>j)&1),400)
                                             for s in labels))
    assert tried == 1470 and sum(grouped.values())==41 and len(grouped)==9
    assert len(partition_values)==14 and max(partition_values)==F(159999,160000)
    assert sorted(v for key,v in grouped.items() if any(w!=1 for _,w in key)) == [1,4,4,6,12]
    classes = {' '.join(f'{s}({v})' for s,v in key):count for key,count in sorted(grouped.items())}
    return dict(tried=tried, classes=classes, vertices=sum(classes.values()),
                ordinary=len(partition_values),best=str(max(partition_values)))


def e_minus(x):
    # Alternating Taylor interval for the frozen costs.
    s = t = F(1)
    for i in range(1,24):
        t = -t*x/i
        s += t
    return s,s-t


def cycle_fan(rows):
    assert len(rows)==498
    h = [100*k for k in range(1,499)]
    r = [k*1251-k*(k+1)//2 for k in range(498)]
    assert all(gcd(k,499)==1 for k in range(1,499))
    assert r[-1]==497994 and all(2*r[k]>r[k-1]+r[k+1] for k in range(1,497))
    intervals = [e_minus(F(499,10**6)+F(v,500000)) for v in r]
    special = None
    with localcontext() as ctx:
        ctx.prec = 64
        costs = [(-Decimal(499)/10**6-Decimal(x)/500000).exp() for x in r]
        for i, row in enumerate(rows):
            assert (int(row['step']),int(row['edge_quality']),int(row['risk_milli']))==(i+1,h[i],r[i])
            q = int(row['q_milli_per_task'])
            assert 0<=q<=100000
            total = Decimal(q)*499/1000
            scores = [100*(total+v)*e/(total+49800) for v,e in zip(h,costs)]
            best,runner = sorted(range(498),key=scores.__getitem__,reverse=True)[:2]
            assert best==i and runner+1 == int(row['runner_step'])
            assert abs(scores[i]-Decimal(row['menu_best_score'])) < Decimal('1e-57')
            amount = F(499*q,1000)
            for j in [i-1,i+1]:
                if 0<=j<498:
                    assert (amount+h[i])*intervals[i][0]>(amount+h[j])*intervals[j][1]
            if i==173:
                special = str(scores[i]-max(scores[0],scores[-1]))
                assert Decimal('2.42676989')<Decimal(special)<Decimal('2.42676991')
    for a in [707,708]:
        lo,hi = e_minus(F(a-1,500000))
        left,right = e_minus(F(a,500000))
        if a==707:
            assert 1/lo+right<2
        else:
            assert 1/hi+left>2
    assert 516*707+516*515//2<=498000<517*707+517*516//2
    return dict(rows=498,positive_support=[1,498],score_pairs=498**2,step_174_advantage=special,
                integer_first_increment=708,restricted_span_bound=517)


def run():
    digest = sha256(ARCHIVE.read_bytes()).hexdigest()
    assert digest=='41a1d41aac8b95573ac6193243dcb3882ec32c86b1fc66ef86ad7ed69b30995a'
    with tarfile.open(ARCHIVE,'r:gz') as tar:
        files = {}
        for prefix,name in [('geometry/cycle-fan/','MANIFEST.sha256'),('ultra/','FOUR-PARTITION.sha256')]:
            for line in tar.extractfile(prefix+name).read().decode().splitlines():
                expected, member = line.split()
                data = tar.extractfile(prefix+member).read()
                assert sha256(data).hexdigest()==expected
                files[prefix+member] = expected
        rows = list(csv.DictReader(tar.extractfile('geometry/cycle-fan/rows.csv').read().decode().splitlines()))
    return dict(archive_sha256=digest,checked_members=files,cycle_fan=cycle_fan(rows),four_partition=support4())


if __name__=='__main__':
    assert __debug__
    print(json.dumps(run(),indent=2))
