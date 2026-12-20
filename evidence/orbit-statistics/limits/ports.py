"""Conditional statistics for the prescribed color cuts. Adjacent pairs retain labels."""

from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from itertools import combinations, permutations
from math import comb, factorial

from markers import orbit_lengths


def parity(p):
    return (len(p)-sum(1 for _ in orbit_lengths(p)))%2


def mul(x,y):
    return tuple(x[t] for t in y)


@lru_cache(maxsize=None)
def perms(r):
    return tuple(permutations(range(r)))


@lru_cache(maxsize=None)
def signbit(perm):
    return sum(x>y for i,x in enumerate(perm) for y in perm[i+1:])%2


@lru_cache(maxsize=None)
def kernel_value(perm):
    r=len(perm)
    c=Counter({0:1})
    for m in orbit_lengths(dict(enumerate(perm))):
        c.update({q+m:-v for q,v in c.items()})
    total=0
    running=0
    for q in range(r):
        running+=c[q]
        total+=comb(r-1,q)**2*running
    return F(total,factorial(r)*factorial(r-1))


@lru_cache(maxsize=None)
def kernel(r):
    return {(x,y):kernel_value(mul(x,y)) for x in perms(r) for y in perms(r)
            if signbit(x)^signbit(y)==(r-1)%2}


def sector(p,color):
    labels=sorted({color[x] for x in p})
    if len(labels)==1:
        return None,0
    pairs=Counter((color[x],color[y]) for x,y in p.items() if color[x]!=color[y])
    best=None
    size=len(labels)
    for length in range(1,size//2+1):
        for choice in combinations(labels,length):
            if 2*length==size and choice[0]!=labels[0]:
                continue
            selected=set(choice)
            count=sum(c for (i,j),c in pairs.items() if i in selected and j not in selected)
            if count<=2:
                return selected,count
            item=(count,length,choice)
            if best is None or item<best:
                best=item
    return set(best[-1]),best[0]


def caps(part,tails,heads,k):
    r=len(tails)
    joint={x:y for x,y in part.items() if x not in tails}
    required=parity(joint|dict(zip(tails,heads)))^((k-1)%2)
    for perm in perms(r):
        if signbit(perm)==required:
            yield perm, joint|{x:heads[j] for x,j in zip(tails,perm)}


def split_at(p,color,left):
    a={x:y for x,y in p.items() if color[x] in left}
    b={x:y for x,y in p.items() if color[x] not in left}
    tx=[x for x,y in a.items() if y in b]
    ty=[x for x,y in b.items() if y in a]
    assert len(tx)==len(ty)>0
    first=caps(a,tx,[b[y] for y in ty],len(left))
    second=caps(b,ty,[a[x] for x in tx],len({color[x] for x in b}))
    return len(tx),first,second


def scan(p,color,limit,seen,leaves,budget=350):
    key=tuple(sorted(p.items()))
    if key in seen:
        return seen[key]
    if len(seen)>=budget:
        return False
    left,r=sector(p,color)
    if left is None:
        leaves.add(key)
        seen[key]=True
    elif not r:
        seen[key]=True
    elif r>limit:
        seen[key]=False
    else:
        _,aa,bb=split_at(p,color,left)
        seen[key]=all(scan(part,color,limit,seen,leaves,budget) for group in (aa,bb) for _,part in group)
    return seen[key]
