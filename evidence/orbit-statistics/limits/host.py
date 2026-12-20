"""One extra color left unexposed. Bound its effect by a likelihood ratio."""

from fractions import Fraction as F
from functools import lru_cache
from itertools import combinations,product
from math import factorial
from json import dumps

from markers import probability,orbit_lengths
from ports import caps
from envelope import partitions
from bounds import run


@lru_cache(maxsize=None)
def likelihood(m,t,r):
    if m>18:
        return F(min(m,max(2,t)+r)+2,max(2,t))
    low,high={},{}
    for parts in partitions(m):
        s=m-parts.count(1)
        if s<t or (m-len(parts))%2:
            continue
        v=probability(parts)
        low[s]=min(low.get(s,v),v)
        high[s]=max(high.get(s,v),v)
    return max(high[s]/low[u] for s in high for u in low if abs(s-u)<=r)


def improve(base,c,vertices,i,edges,scores,weights,idx,three=False):
    result=(min,max)[idx](scores)
    if min(scores)==max(scores):
        return result
    sub={x:base[x] for x in vertices}
    tx=[x for x in vertices if c[base[x]]!=i]
    ty=[x for x,y in base.items() if c[x]!=i and c[y]==i]
    heads=[base[y] for y in ty]
    r=len(tx)
    m=len(vertices)
    e=len(edges)
    occupied={x for x,y in edges}
    terms=e if m%2==0 else 0
    if m>3:
        terms+=e*(e-1)//2-(sum(y in occupied for x,y in edges) if m%2==0 else 0)
    M=(F(terms)+weights)/(m if m%2 else m//2)
    assert M>0
    feasible=[]
    for (perm,p),score in zip(caps(sub,tx,heads,1),scores,strict=True):
        mass=probability(tuple(sorted(orbit_lengths(p))))*factorial(m)
        assert mass.denominator==1 and mass>0
        feasible.append((perm,int(mass),int(mass)*score))
    for h in {c[base[x]] for x in tx}|{c[x] for x in ty}:
        size=sum(c[x]==h for x in base)
        t=sum(c[x]==c[y]==h and x!=y for x,y in base.items())
        groups={}
        for perm,count,num in feasible:
            free=[(a,b) for a,b in enumerate(perm) if c[base[tx[a]]]!=h and c[ty[b]]!=h]
            for f in range(min(r-1,len(free))+1):
                for selected in combinations(free,f):
                    bucket=groups.setdefault(selected,[0,0,[]])
                    bucket[0]+=count
                    bucket[1]+=num
                    if three and r-f==3:
                        bucket[2].append((count,num))
        possible=[]
        for selected,(den,num,entries) in groups.items():
            mu=num/den
            n=r-len(selected)
            k=likelihood(size,t,n) if n>2 else F(1)
            assert 0<=mu<=M
            if entries:
                assert len(entries)==3
                classes=[(den-2*x,num-2*y) for x,y in entries]
                assert all(x>=0 and 0<=y<=x*M for x,y in classes)
                possible.append((min,max)[idx](sum(a*y for a,(x,y) in zip(v,classes))/
                    sum(a*x for a,(x,y) in zip(v,classes)) for v in product((F(1),k), repeat=3)))
                continue
            if idx:
                possible.append(M*k*mu/(M+(k-1)*mu))
            else:
                possible.append(M*mu/(k*M-(k-1)*mu))
        result=(max,min)[idx](result,(min,max)[idx](possible))
    return result


if __name__=='__main__':
    print(dumps(run(improve),separators=(',',':')))
