"""One-color endpoint and reflection moments. Evaluate the signed-minor identity."""

from collections import Counter
from functools import lru_cache
from itertools import combinations
from math import factorial

from markers import coordinate,probability,Partial


@lru_cache(maxsize=512)
def weights(n,r):
    f=n-r
    table={}
    for (j,b,i,a),v in coordinate(n,r).items():
        if i&1:
            continue
        table[i,a,j,b]=[(-1)**(s+i.bit_count()+a)*factorial(s)*factorial(f-s-a-b)*x
                        for s,x in enumerate(v)] + [0]*(a+b+3)
    for (i,a,j,b),v in list(table.items()):
        if a and b:
            z=table.setdefault((i,0,j,0),[0]*(f+4))
            for s in range(1,f+1):
                z[s]+=s*v[s-1]
    for v in table.values():
        for _ in range(2):
            for s in reversed(range(f)):
                v[s]+=v[s+1]
    return table


@lru_cache(maxsize=96)
def shifted(n,r,loops):
    if not loops:
        return weights(n,r)
    result={key:list(vals) for key,vals in weights(n,r).items()}
    for t in loops:
        for vals in result.values():
            for j in range(n-r-t+1):
                vals[j]-=vals[j+t]
    return result


@lru_cache(maxsize=65536)
def matched(n,dest,gaps,loops):
    r=len(dest)
    if r%2 and n%2==0:
        return 0
    w=shifted(n,r,loops)
    old=Partial(n,r,loops)
    old.add(dest,gaps)
    total=0
    for key,v in old.data.items():
        v2=w.get(key)
        if v2:
            total+=sum(x*y for x,y in zip(v,v2) if x)
    assert total>=0
    return total


def labels(p):
    lookup={}
    lengths=[]
    for v in p:
        if v not in lookup:
            x,m=v,0
            while x not in lookup:
                lookup[x]=(len(lengths),m)
                x,m=p[x],m+1
            assert x==v
            lengths.append(m)
    return lookup,lengths


def one_color(p,edges,tokens):
    """Only edges in the actual old circle count. Capping arcs are never observations."""
    n=len(p)
    pos,size=labels(p)
    mass=probability(tuple(sorted(size)))*factorial(n)
    assert mass.denominator==1 and mass>0
    mass=int(mass)
    extra={i:tuple(sorted(size[:i]+size[i+1:])) for i in range(len(size))}

    def pair(x,y):
        if n%2:
            return mass//n
        if x==y:
            return 0
        i,s=pos[x]
        j,t=pos[y]
        if i==j:
            d=(s-t)%size[i]
            d=min(d,size[i]-d)
            return matched(n,(1,0),(d-1,size[i]-d-1),extra[i])
        rest=tuple(sorted(v for u,v in enumerate(size) if u not in (i,j)))
        a,b=sorted((size[i],size[j]))
        return matched(n,(0,1),(a-1,b-1),rest)

    singles=sum(pair(x,y) for x,y in edges)
    # Distances in each capped permutation cycle classify the two-pair diagrams.
    coords=Counter()
    for x,y in edges:
        assert p[x]==y and x!=y
        coords[pos[x][0]]+=1
    twos=0
    for i,j in combinations(coords,2):
        rest=tuple(sorted(v for u,v in enumerate(size) if u not in (i,j)))
        a,b=sorted((size[i],size[j]))
        num=matched(n,(3,2,1,0),(a-2,0,b-2,0),rest)
        twos+=coords[i]*coords[j]*num
    for i,num in coords.items():
        if num<2:
            continue
        m=size[i]
        coordinates={pos[x][1] for x,y in edges if pos[x][0]==i}
        for d in range(1,1+m//2):
            count=sum((u+d)%m in coordinates for u in coordinates)
            if 2*d==m:
                count//=2
            if not count:
                continue
            if d==1:
                assert m>2
                num=matched(n,(1,2,0),(0,m-3,0),extra[i])
            else:
                num=matched(n,(1,2,3,0),(d-2,0,m-d-2,0),extra[i])
            twos+=count*num
    free={key:pair(key[1],key[2]) for key in tokens}
    assert all(0<=x<=mass for x in free.values())
    return (mass,singles,twos,0),free
