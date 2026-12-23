"""Check the local path substitutions, signed orientations and divergence."""
from collections import Counter
from itertools import product,permutations
from fractions import Fraction as F
from math import comb
from random import Random


def triangle(rng,reverse):
    # States 0,1,2 are H, 3,4,5 are the three adjacent M, 6 is the antipode,
    # 7 the exceptional L. The directed edge graph has a missing matching.
    v=[-rng.randint(1,30) for _ in range(3)]+[rng.randrange(10) for _ in range(4)]
    v.append(sum(v[3:])-sum(v[:3]))
    first=[(j,3+(j+1)%3) for j in range(3)]
    last=[(3+j,7) for j in range(3)]
    omit=max(range(3,7),key=v.__getitem__)
    dist=v[7]-v[omit]
    matching=next(list(enumerate(perm)) for perm in permutations(set(range(3,7))-{omit})
                  if all(3+i!=x for i,x in enumerate(perm)))
    assert sum(v[y]-v[x] for x,y in matching)==dist
    short=min(matching,key=lambda e:v[e[1]]-v[e[0]])
    assert 1<=v[short[1]]-v[short[0]]<=dist/3
    assert all(v[t]-v[s]>=dist for s,t in last)
    if reverse:
        first=[(j,i) for i,j in first]
        last=[(j,i) for i,j in last]
        v=[-a for a in v]
        short=short[::-1]
    return dist,v,first,last,short


def substitute(small,target,limit):
    # Cross one target triangle with the background carriers. Each target
    # edge has one unit of flow for each background assignment.
    v=target[1]
    balance=Counter()
    out=Counter()
    moved=0
    count=8**(len(small)+1)
    def quality(state): return v[state[0]]+sum(t[1][x] for t,x in zip(small,state[1:]))
    for coords in product(range(8),repeat=len(small)):
        useful=[j for j,x in enumerate(coords) if x in small[j][4]][:limit]
        for long in [False,True]:
            for a,b in target[2+long]:
                orig=(a,)+coords
                goal=(b,)+coords
                path=[orig]
                if long and len(useful)==limit:
                    moved+=1
                    high=list(coords)
                    for j in useful:
                        if high[j]==small[j][4][0]:
                            high[j]=small[j][4][1]
                            path.append((a,)+tuple(high))
                    low=list(coords)
                    for j in useful: low[j]=small[j][4][0]
                    path.append((b,)+tuple(low))
                    for j in useful:
                        if coords[j]!=low[j]:
                            low[j]=coords[j]
                            path.append((b,)+tuple(low))
                    assert len(path)==limit+2 and path[-1]==goal
                else:
                    path.append(goal)
                for x,y in zip(path,path[1:]):
                    assert quality(y)>=quality(x)+1
                    out[x]+=1
                    balance[x]+=1
                    balance[y]-=1
    assert sum(balance.values())==0
    assert 2*sum(x*x for x in balance.values())==3*count
    direction=1 if v[7]>0 else -1
    assert all(value==direction*(1 if key[0]<3 else -3 if key[0]==7 else 0)
               for key,value in balance.items())
    p=sum(F(comb(len(small),j)*3**(len(small)-j),4**len(small))
          for j in range(limit,len(small)+1))
    assert F(moved,count)==F(3,8)*p
    assert F(sum(out.values()),count)==F(3,4)+F(3*limit,8)*p
    return p,max(out.values())


def initial():
    # The first, weaker two-group proposal: M antipode gets 1/4, each
    # normal M passes 5/12 to L. Six of eight carrier values are available.
    net=[F(3,4)]*3+[-F(1,4)]*4+[-F(5,4)]
    v=sum(x*x for x in net)/8
    q=(3*F(3,4)+F(5,4))/8
    assert v==q==F(7,16)
    assert 2*q+F(5,4)*F(6,8)/8==F(127,128)


if __name__=="__main__":
    initial()
    rng=Random(54201)
    for c in range(1,5):
        cap=0
        for mask in range(2**min(c+1,3)):
            triangles=sorted([triangle(rng,(mask>>(i%3))&1) for i in range(c+1)],key=lambda x:x[0])
            probability,mx=substitute(triangles[:-1],triangles[-1],min(2,c))
            cap=max(cap,mx)
        print(f"carriers={c} activation={probability} largest observed site outflow={cap}")
