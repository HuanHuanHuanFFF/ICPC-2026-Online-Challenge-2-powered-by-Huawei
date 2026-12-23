"""Signed moments for one fixed color and up to four prescribed reflection labels."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from functools import lru_cache
from itertools import combinations
from math import factorial


def orbit_lengths(p):
    seen=set()
    for x in p:
        if x in seen:
            continue
        v=x
        m=0
        while v not in seen:
            m+=1
            seen.add(v)
            v=p[v]
        assert v==x
        yield m


@lru_cache(maxsize=None)
def probability(shape):
    n=sum(shape)
    weights=Counter({0:1})
    for length in shape:
        weights.update({k+length:(1 if length%2 else -1)*c for k,c in weights.items()})
    return F(sum(c*factorial(k)*factorial(n-k) for k,c in weights.items()),factorial(n+1))


def diagram(p,pins):
    """Induced return on pins, number of free vertices on each link, other cycles."""
    ix={x:i for i,x in enumerate(pins)}
    assert len(ix)==len(pins)
    dest,gaps,used=[],[],set(pins)
    for x in pins:
        y=p[x]
        g=0
        while y not in ix:
            used.add(y)
            y=p[y]
            g+=1
        dest.append(ix[y])
        gaps.append(g)
    loops=tuple(sorted(orbit_lengths({x:p[x] for x in p if x not in used})))
    return tuple(dest),tuple(gaps),loops


@lru_cache(maxsize=None)
def choices(r):
    labels=tuple(range(r))
    return [(j,tuple(x for x in labels if x not in j),sum(1<<x for x in j))
            for cnt in range(r+1) for j in combinations(labels,cnt)]


@lru_cache(maxsize=None)
def sign(order):
    return (-1)**sum(x>y for i,x in enumerate(order) for y in order[i+1:])


class Partial:
    """Accumulate marked minors. Store (1-x)^2 times each polynomial, x=-z."""

    def __init__(self,n,r,loops=()):
        self.r,self.free,self.loops=r,n-r,loops
        self.data=defaultdict(lambda:[0]*(n-r+3))

    def add(self,dest,gaps,weight=1):
        r=self.r
        for src,others,j in choices(r):
            ys=tuple(dest[x] for x in src)
            i=sum(1<<x for x in ys)
            power=sum(gaps[x] for x in src)
            v=weight*sign(ys)
            # Both row and column consist only of selected pins and common free labels.
            f=self.data[i,0,j,0]
            f[power]+=v
            f[power+1]-=2*v
            f[power+2]+=v
            if not self.free:
                continue
            # Extra anonymous row and column. The common-label subtraction is in finish().
            f=self.data[i,1,j,1]
            if self.loops:
                f[power]+=sum(self.loops)*v
                f[power+1]-=sum(self.loops)*v
            for g in gaps:
                if g>=2:
                    f[power]+=(g-1)*v
                    f[power+1]-=g*v
                    if power+g<len(f):
                        f[power+g]+=v
            for x in src:
                g=gaps[x]
                if g:
                    f[power-g]-=v
                    f[power]+=2*v
                    if power+g<len(f):
                        f[power+g]-=v
            # One missing pin row. The free terminal must be on that interval.
            for idx,x in enumerate(src):
                gx=gaps[x]
                if not gx:
                    continue
                replaced=ys[:idx]+(r,)+ys[idx+1:]
                row=i^(1<<dest[x])
                t=power-gx
                u=weight*sign(replaced)
                f=self.data[row,1,j,0]
                f[t]+=u
                f[t+1]-=u
                f[power]-=u
                f[power+1]+=u
                for w in others:
                    gw=gaps[w]
                    if not gw:
                        continue
                    u=weight*sign(replaced+(dest[w],))
                    f=self.data[row|(1<<dest[w]),1,j,1]
                    f[t]+=u
                    f[power]-=u
                    f[t+gw]-=u
                    f[power+gw]+=u
            # One extra pin row supplied from the free part.
            for x in others:
                g=gaps[x]
                if g:
                    u=weight*sign(ys+(dest[x],))
                    f=self.data[i|(1<<dest[x]),0,j,1]
                    f[power]+=u
                    f[power+1]-=u
                    f[power+g]-=u
                    f[power+g+1]+=u

    def finish(self):
        f=self.free
        for key,a in self.data.items():
            for _ in range(2):
                for j in range(1,f+1):
                    a[j]+=a[j-1]
            for length in self.loops:
                for j in range(f,length-1,-1):
                    a[j]-=a[j-length]
        for (i,b,j,c),a in self.data.items():
            if b and c:
                other=self.data.get((i,0,j,0))
                if other:
                    for d in range(f):
                        a[d]+=(d+1)*other[d+1]
        return {key:v[:f+1-key[1]-key[3]] for key,v in self.data.items() if f>=key[1]+key[3]}


@lru_cache(maxsize=None)
def coordinate(n,r):
    """For r=1,3 pin 0 is fixed. The other marks are consecutive prescribed pairs."""
    col=Partial(n,r)
    if r%2 and not n%2:
        return {}
    c={x:(x+1)%n for x in range(n)}
    for h in range(n):
        if bool(h)==bool(r%2) or (n%2==0 and h%2==0):
            continue
        start=[0] if r%2 else [0,h]
        for u in range(n if r>2 else 1):
            marks=start if r<=2 else start+[u,(h-u)%n]
            if len(set(marks))==r:
                dest,gaps,loops=diagram(c,marks)
                col.add(dest,gaps,1+(n%2==0))
    return col.finish()


@lru_cache(maxsize=65536)
def numerator(n,pattern):
    dest,gaps,loops=pattern
    r=len(dest)
    f=n-r
    other=coordinate(n,r)
    if not other:
        return 0
    old=Partial(n,r,loops)
    old.add(dest,gaps)
    total=0
    for (i,a,j,b),left in old.finish().items():
        if i&1:
            continue
        right=other.get((j,b,i,a))
        if right is None:
            continue
        for q,(u,v) in enumerate(zip(left,right,strict=True)):
            if u and v:
                total+=(-1)**(q+i.bit_count()+a)*factorial(q)*factorial(f-q-a-b)*u*v
    assert total>=0
    return total


def odds(p,pins):
    n=len(p)
    normal=probability(tuple(sorted(orbit_lengths(p))))*factorial(n)
    assert normal.denominator==1 and normal>0
    v=numerator(n,diagram(p,pins))
    assert v<=normal
    return F(v,int(normal))
