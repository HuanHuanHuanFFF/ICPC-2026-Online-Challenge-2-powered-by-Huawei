"""Three-count family. Integer triples and exact binary projection oracles."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
from sys import path
import json

HERE=Path(__file__).resolve().parent
path.insert(0,str(HERE.parent))
from tiny import Cube


def predicted(k,d,r,width):
    D=k-r
    if width<=d:
        return 1
    if width==d+1:
        if D==2*d-2:
            return min(r,5)
        if D==2*d-1:
            return 3
        return 1
    j=min(d,D+1-width)
    return r if j<0 else max(2,min(r,2*d+1-2*j))


def weight(k,d,q,p,c):
    return (1-k)*q+(k+1)*p+c


def good(k,d,r,q,p,c):
    return q==p and 2*p+c<=k-r or (q,p,c)==(d+1,d,k-2*d-1)


def labelled(k,d,r):
    cube=Cube(k)
    A=(1<<(d+1))-1
    B=((1<<d)-1)<<(d+1)
    C=((1<<k)-1)^A^B
    F=0
    for mask in range(1<<k):
        q,p,c=[(mask&T).bit_count() for T in (A,B,C)]
        allowed=0<=weight(k,d,q,p,c)<=k-r
        assert allowed==good(k,d,r,q,p,c)
        F|=int(allowed)<<mask
    views=cube.closures(F)
    curve=[cube.radius(area) for area in views]
    assert max(t for t,Y in enumerate(views) if Y==cube.all)==d
    assert curve==[predicted(k,d,r,t) for t in range(k+1)],(k,d,r,curve)
    return [F.bit_count(),curve]


def first_missing(k,d,r,q,p,c):
    # Independent derivation of the size of a smallest missing subpattern
    # inside this corner, using only the partial ones/zeros extension test.
    if q+p+c==k:
        return k+1
    bad=k+1
    if q>p:
        bad=min(bad,d+1+(p==d))
    if p>q:
        bad=min(bad,d+2)
    D=k-r
    h=min(max(q,p),D//2+1)
    need=max(0,D+1-2*h)
    if need<=c:
        bad=min(bad,h+need+1)
    return bad


def count_layers(k,d,r):
    counts=Counter()
    high_count=0
    D=k-r
    maxsize=[0]*(k+2)
    m=k-2*d-1
    for q in range(d+2):
        for p in range(d+1):
            for c in range(m+1):
                allowed=0<=weight(k,d,q,p,c)<=D
                assert allowed==good(k,d,r,q,p,c)
                high_count+=int(allowed)
                bad=first_missing(k,d,r,q,p,c)
                assert allowed==(bad==k+1)
                counts[bad]+=1
                size=q+p+c
                if size<k:
                    maxsize[bad]=max(maxsize[bad],size)
    curve=[]
    for t in range(k+1):
        dist=k-max(maxsize[t+1:])
        # Every nonterminal survivor lies in the initial component under
        # step 1 for t<=d+1 and step 2 for larger t. The latter are exactly
        # on the q=p plane. The endpoint distance gives the remaining bound.
        curve.append(max(1 if t<=d+1 else 2,dist))
    assert curve==[predicted(k,d,r,t) for t in range(k+1)]
    return dict(k=k,d=d,r=r,counts=sum(counts.values()),high=high_count,
                missing=dict(sorted(counts.items())),first=curve.index(r),
                changes=[[t,x] for t,x in enumerate(curve) if not t or x!=curve[t-1]])


def verify():
    small=[]
    for k in range(6,12):
        for d in range(2,k//2):
            for r in range(3,k-2*d+3):
                small.append([k,d,r,*labelled(k,d,r)])
    examples=[count_layers(*triple) for triple in (
        (8,2,6),(250,62,126),(250,63,125),(250,63,126),
        (250,75,100),(250,80,80),(250,100,52))]
    total=sharp=0
    digest=sha256()
    for k in range(6,251):
        for d in range(2,k//2):
            for r in range(3,k-2*d+3):
                D=k-r
                w=D+2-max(0,d+1-r//2)
                assert predicted(k,d,r,w-1)<r==predicted(k,d,r,w)
                assert (w==D+2)==(r>=2*d+2)
                sharp+=w==D+2
                total+=1
                digest.update(f"{k} {d} {r} {w}\n".encode("ascii"))
    return dict(small=small,examples=examples,triples=total,sharp=sharp,
                triples_sha256=digest.hexdigest())


if __name__=="__main__":
    print(json.dumps(verify(),indent=2))
