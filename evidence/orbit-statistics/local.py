"""Exact color-pair and color-triple contrast without the second-end condition."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from itertools import combinations
from json import loads, dumps

from flows import HERE
from colors import word


def local(w):
    n = len(w)
    count = Counter(w)
    edges = Counter((x,w[(i+1)%n]) for i,x in enumerate(w))
    triples = Counter((x,w[(i+1)%n],w[(i+2)%n]) for i,x in enumerate(w))
    l = {i: m if m % 2 else m-1 for i,m in count.items()}
    one, same, cross, odd, odd_cross = (F(0) for _ in range(5))
    for i, m in count.items():
        e = edges[i,i]
        one += F(e, l[i])
        if m % 2:
            odd += F(e, l[i])
        if m > 2:
            same += F(e*(e-1)//2 - (triples[i,i,i] if m%2==0 else 0), l[i]*(l[i]-2))
    for i,j in combinations(count, 2):
        pairs = edges[i,j]*edges[j,i]
        if count[i]%2 == 0:
            pairs -= triples[j,i,j]
        if count[j]%2 == 0:
            pairs -= triples[i,j,i]
        x = F(pairs, l[i]*l[j])
        cross += x
        if count[i]%2 and count[j]%2:
            odd_cross += x
    return dict(one=one, two=same+cross, short=one+same+cross, same_two=same, two_cross=cross,
                odd_one=odd, odd_cross=odd_cross)


def report():
    data = loads((HERE/'orders.json').read_bytes())['pairs']
    totals = defaultdict(Counter)
    entries = []
    for r in data:
        v = local(word(r))
        tag = 'REC' if r['panel']=='REC' else r['member']
        totals[tag].update(v)
        entries.append([str(x) for x in v.values()])
    return dict(summary={tag:{k:float(x) for k,x in vals.items()} for tag,vals in totals.items()},
                columns=list(v), profiles=entries)


if __name__ == '__main__':
    print(dumps(report(), separators=(',', ':')))
