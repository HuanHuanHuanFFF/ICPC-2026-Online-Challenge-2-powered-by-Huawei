"""Finite interval arithmetic for omitted, unmarked return cycles."""

from functools import lru_cache
from itertools import product
from math import comb,factorial
from markers import Partial
from response import weights

SCALE=10**12


@lru_cache(maxsize=None)
def mask_limits(u,z):
    b=min(u,z)
    count=[1]
    for d,m in ((1,b),(2,(u-b)//2)):
        updated=[0]*(u+1)
        for i,x in enumerate(count):
            if x:
                for j in range(m+1):
                    updated[i+d*j]+=x*comb(m,j)
        count=updated
    result=[1]
    total=0
    for q in range(1,1+u//2):
        total+=count[q]
        result.append(min(total,comb(u,q)))
    return result


def normalize(u,sign,vals):
    if not u:
        return vals
    return [vals[q]+sign*vals[u-q] if 2*q!=u else (vals[q] if sign==1 else 0)
            for q in range(u//2+1)]


@lru_cache(maxsize=512)
def denominators(n,cycles):
    """Use (m+1)! p as the denominator throughout."""
    u=n-sum(cycles)
    vs=[(-1)**q*factorial(q)*factorial(n-q) for q in range(n+1)]
    for d in cycles:
        vs=[x-y for x,y in zip(vs,vs[d:])]
    return normalize(u,(-1)**(n-len(cycles)),vs)


def responses(n,dest,gaps,cycles,sparse=False):
    r=len(dest)
    u=n-r-sum(gaps)
    assert sum(cycles)+u==n
    if sparse:
        from stencil import weighted
        vals=weighted(n,dest,gaps)
    else:
        old=Partial(n,r,(u,))
        old.add(dest,gaps)
        w=weights(n,r)
        vals=[0]*(u+1)
        for key,data in old.data.items():
            if key not in w:
                continue
            v=w[key]
            for i,c in enumerate(data):
                if c:
                    for q in range(min(u+1,len(v)-i)):
                        vals[q]+=c*v[i+q]
    if u:
        center=vals[u//2]
        vals=[v-center for v in vals]
    numer=normalize(u,(-1)**(n-len(cycles)),vals)
    return [x*(n+1)*SCALE for x in numer],denominators(n,cycles)


def majorize(n,cycles,z,A,B):
    u=n-sum(cycles)
    if u==0 and (n-len(cycles))%2:
        return None
    if u and (u+min(u,z))//2 < 2-(n-len(cycles))%2:
        return None
    middle=(A[0]+B[0]//2)//B[0]
    error=sum(limit*abs(x-y*middle) for x,y,limit in zip(A,B,mask_limits(u,z),strict=True))
    norm=2*factorial(n+1)//(n+2)
    width=(error+norm-1)//norm
    return max(0,middle-width),min(SCALE,middle+width)


def candidate_diagrams(n):
    if n%2==0:
        for m in range(2,n+1):
            for d in range(1,1+m//2):
                yield ('adjacent' if d==1 else 'pair'),(1,0),(d-1,m-d-1),(m,)
        for l in range(1,n//2+1):
            for m in range(l,n-l+1):
                yield 'pair',(0,1),(l-1,m-1),(l,m)
    else:
        for m in range(3,n+1):
            yield 'triple',(1,2,0),(0,m-3,0),(m,)
    for m in range(4,n+1):
        for d in range(2,m//2+1):
            yield 'four',(1,2,3,0),(d-2,0,m-d-2,0),(m,)
    for m in range(2,n//2+1):
        for l in range(m,n-m+1):
            yield 'four',(3,2,1,0),(m-2,0,l-2,0),(m,l)


def partitions(n,least=1):
    if not n:
        yield ()
    for i in range(least,n+1):
        for seq in partitions(n-i,i):
            yield (i,)+seq


@lru_cache(maxsize=None)
def tails(u,sign):
    data=[]
    for lengths in partitions(u):
        if (-1)**len(lengths)!=sign:
            continue
        poly=[1]+[0]*(u//2)
        for l in lengths:
            for i in reversed(range(l,1+u//2)):
                poly[i]-=poly[i-l]
        data.append((lengths.count(1),[(i,x) for i,x in enumerate(poly) if x]))
    return data


def exact_limits(n,c,zs,A,B):
    bounds={}
    for f,poly in tails(n-sum(c),(-1)**(n-len(c))):
        if f>max(zs):
            continue
        u=sum(A[j]*x for j,x in poly)
        v=sum(B[j]*x for j,x in poly)
        assert u>=0 and v>0
        lo,hi=bounds.get(f,(SCALE,0))
        bounds[f]=(min(lo,u//v),max(hi,(u+v-1)//v))
    for z in zs:
        data=[interval for i,interval in bounds.items() if i<=z]
        if data:
            yield z,(min(x for x,_ in data),max(y for _,y in data))


def probes(n,zs,exact_u=18):
    result={z:{} for z in zs}
    for kind,d,g,c in candidate_diagrams(n):
        A,B=responses(n,d,g,c,sparse=True)
        if n-sum(c)<=exact_u:
            limits=exact_limits(n,c,zs,A,B)
        else:
            limits=((z,majorize(n,c,z,A,B)) for z in zs)
        for z,interval in limits:
            if interval:
                lo,hi=result[z].get(kind,(SCALE,0))
                result[z][kind]=(min(lo,interval[0]),max(hi,interval[1]))
    for z,limits in result.items():
        if n%2==0:
            limits['pair']=(min(limits['pair'][0],limits['adjacent'][0]),
                            max(limits['pair'][1],limits['adjacent'][1]))
        upper=(SCALE*(1+(n%2==0))+n-1)//n
        for key,(lo,hi) in list(limits.items()):
            assert 0<=lo<=hi and lo<=upper,(n,z,key,lo,hi)
            limits[key]=(lo,min(upper,hi))
    return result
