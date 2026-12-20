"""Retain every needed distance exactly. Only larger unqueried distances are censored."""

from array import array
from hashlib import sha256
from itertools import combinations
from json import dumps

from clusters import components


def encode(obj):
    return (dumps(obj,sort_keys=True,separators=(',',':'))+'\n').encode()


def distances(data,rows):
    """rows sorted by numerical mask. Its bits refer to SHA order, first SHA at bit 0."""
    m=data['n']-1
    n=len(data['readings'])
    masks=[0]*n
    offset=0
    for s,size,*_ in rows:
        current=((1<<size)-1)<<offset
        users=int(s,16)
        while users:
            bit=users&-users
            masks[bit.bit_length()-1]|=current
            users-=bit
        offset+=size
    assert all(x.bit_count()==m for x in masks)
    d=[array('H',[0])*n for _ in masks]
    nearest=[m+1]*n
    for i,j in combinations(range(n),2):
        v=m-(masks[i]&masks[j]).bit_count()
        d[i][j]=d[j][i]=v
        if v<nearest[i]:
            nearest[i]=v
        if v<nearest[j]:
            nearest[j]=v
    sets=components(d,m//20)
    groups={i:g for g,x in enumerate(sets) for i in x}
    threshold=max(2,m//10)
    pairs=[[i,j,d[i][j]] for i,j in combinations(range(n),2)
           if d[i][j]<=threshold or groups[i]==groups[j] or d[i][j]==max(nearest[i],nearest[j])]
    return dict(pairs=pairs,threshold=threshold,rows=n,m=m,
                signature=sha256(encode([r[:2] for r in rows])).hexdigest(),
                distance_sha=sha256(encode([list(x) for x in d])).hexdigest())
