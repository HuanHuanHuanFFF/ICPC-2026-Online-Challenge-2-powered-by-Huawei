"""Regroup the sparse coefficients in Partial.add by affine arguments."""

from collections import Counter,defaultdict
from functools import lru_cache
from itertools import product

from markers import Partial
from response import weights


def layout(r,x,y):
    if r==4:
        return (x,0,y,0)
    if r==3:
        return (0,x,0)
    return (x,y)


def sparse(dest,x,y,u):
    r=len(dest)
    gaps=layout(r,x,y)
    temp=Partial(r+sum(gaps)+u,r,(u,))
    temp.add(dest,gaps)
    powers={a*x+b*y+d:(a,b,d) for a,b,d in product(range(3),repeat=3)}
    assert len(powers)==27
    return Counter({(key,powers[j]):v for key,t in temp.data.items()
                    for j,v in enumerate(t) if v})


@lru_cache(maxsize=None)
def template(dest):
    # Every coefficient is affine in x,y,u, with argument ax+by+d.
    # The separated sample exponents are distinct even after each increment.
    tables=[sparse(dest,6+i,30+j,50+k) for i,j,k in ((0,0,0),(1,0,0),(0,1,0),(0,0,1))]
    result=[]
    for key,pow in set().union(*tables):
        q,x,y,u=[c[key,pow] for c in tables]
        x-=q
        y-=q
        u-=q
        result.append((key,pow,(q-6*x-30*y-50*u,x-u,y-u,u)))
    return result


@lru_cache(maxsize=8)
def arrays(n,dest):
    f=n-len(dest)
    w=weights(n,len(dest))
    data=defaultdict(lambda:[0]*(f+1))
    for key,(a,b,d),(base,x,y,u) in template(dest):
        if not key in w:
            continue
        source=w[key]
        for i,scale in enumerate((base+u*f,x,y)):
            if not scale:
                continue
            target=data[a,b,i]
            for j in range(f+1):
                target[j]+=scale*source[j+d]
    return [(a,b,c,v) for (a,b,c),v in data.items() if any(v)]


def weighted(n,dest,gaps):
    x,y=(gaps[1],0) if len(dest)==3 else (gaps[0],gaps[-2] if len(dest)==4 else gaps[1])
    u=n-len(dest)-sum(gaps)
    answer=[0]*(u+1)
    for a,b,c,v in arrays(n,dest):
        factor=(1,x,y)[c]
        start=a*x+b*y
        if factor==1:
            for j in range(min(u+1,len(v)-start)):
                answer[j]+=v[start+j]
        elif factor:
            for j in range(min(u+1,len(v)-start)):
                answer[j]+=factor*v[start+j]
    return answer
