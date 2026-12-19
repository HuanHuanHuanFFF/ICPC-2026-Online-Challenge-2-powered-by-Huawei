"""Finite substitution, not a permutation or scheduling solver: the only six words are literals."""
from itertools import combinations
from math import prod
from statistics import median
import json
sets=[('21435','31245','41325'),('34125','42135','23145')]
def indexed(word):
    assert set(word)==set('12345') and len(word)==5
    return tuple(word.index(k)+1 for k in '12345')
def count(words):
    positions=[indexed(w) for w in words]
    # Explicitly test each of the fifteen intervals at each task; no permutations are sought.
    per=[sum(all(l<=p[i]<=r for p in positions) for l in range(1,6) for r in range(l,6)) for i in range(5)]
    return per,prod(per)
rows=[]
for words in sets:
    positions=[indexed(w) for w in words]
    med=list(map(int,map(median,zip(*positions))))
    mprod=prod(m*(6-m) for m in med)
    details={}
    for k in range(1,4):
        for record in combinations(words,k):
            per,total=count(record)
            details['+'.join(record)]={'per_task':per,'total':total}
    singles=[count((w,))[1] for w in words]
    pairs=list(combinations(words,2))
    pair_counts=[count(p)[1] for p in pairs]
    prefix_intersections=[[len(set(a[:k])&set(b[:k])) for k in range(1,6)] for a,b in pairs]
    t=count(words)[1]
    assert singles==[14400]*3 and pair_counts==[1440]*3
    assert prod(pair_counts)==t*t*mprod
    assert prefix_intersections==[[0,1,2,4,5]]*3
    rows.append(dict(words=words,prefix_intersections=prefix_intersections,position_medians=med,
                     median_product=mprod,triple=t,details=details))
assert [r['triple'] for r in rows]==[320,360]
print(json.dumps(rows,indent=2))
