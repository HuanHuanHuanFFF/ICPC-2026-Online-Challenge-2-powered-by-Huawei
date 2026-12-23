"""Exhaust the eight fixed types on 2..6 coordinates."""
from collections import Counter
from itertools import combinations_with_replacement
import json


def read(g,k):
    d0=d1=d=k
    for m in range(1,1<<k):
        a=m.bit_count()
        if a>max(d0,d1):continue
        hits={x&m for x in g}
        if 0 not in hits:d0=min(d0,a-1)
        if m not in hits:d1=min(d1,a-1)
        if len(hits)!=1<<a:d=min(d,a-1)
    remaining=dict.fromkeys(g,k+1)
    cur=g[0]
    r=1
    for _ in range(len(g)-1):
        del remaining[cur]
        for v in remaining:
            remaining[v]=min(remaining[v],(cur^v).bit_count())
        cur=min(remaining,key=remaining.get)
        r=max(r,remaining[cur])
    return d0,d1,d,r


def check(k):
    items=[(0,-1),(1,0),(1,4),(1,7),(2,9),(2,17),(4,22),(7,56)]
    seen=set()
    stats=Counter()
    for rows in combinations_with_replacement(items,k):
        weights=[0]
        prices=[0]
        for w,t in rows:
            weights+=[x+w for x in weights]
            prices+=[x+t for x in prices]
        scores=[p-w*w for p,w in zip(prices,weights)]
        stats['tables']+=1
        for threshold in sorted(set(scores)):
            g=tuple(i for i,x in enumerate(scores) if x>=threshold)
            stats['thresholds']+=1
            if g in seen:continue
            seen.add(g)
            stats['different']+=1
            d0,d1,d,r=read(g,k)
            assert r<=max(1,k-d0-d1+2)<=max(1,k-2*d+2)
            if r>1:
                stats['disconnected_at_one']+=1
                stats['sharp']+=r==k-d0-d1+2
                stats['asymmetric_sharp']+=r==k-d0-d1+2 and d0!=d1
    return dict(stats)


if __name__=='__main__':
    a,b=3,12
    red=[a]+[a^(1<<i) for i in range(4)]
    assert all((x&b) not in (x,b) and (x^b).bit_count()>=3 for x in red)
    assert read(red+[b],4)[2:]==(2,3)
    print(json.dumps({'red':red,'blue':b,'checks':[check(k) for k in range(2,7)]},indent=2))
