"""Symbolic local sign test for the two forced five- and six-dimensional patterns."""
from collections import Counter
from itertools import product
import json
from math import factorial


def orientation(s):
    if s==1:
        return ({(0,1):x} for x in (-1,1))
    # 1,2 are the two incomparable partial states. The two sums
    # (0->1)+(1->3) and (0->2)+(2->3) must both equal 0->3.
    return ({(0,1):x,(0,2):y,(0,3):z,(1,3):p,(2,3):q}
            for x,y,z,p,q in product((-1,1),repeat=5)
            if (x!=p or x==z) and (y!=q or y==z))


def endpoints(k,upper):
    full=(1<<k)-1
    for i in range(k):
        for j in range(k):
            if i==j:
                continue
            if upper:
                yield 1<<i,full^(1<<j)
            elif i<j:
                yield 0,full^(1<<i)^(1<<j)


def tests(k,parts,upper):
    # The SAME group of directed moves must have one sign everywhere.
    # Never identify (before,after) with a different source or target.
    ans=set()
    for x,y in endpoints(k,upper):
        assert x&y==x and (x^y).bit_count()==k-2
        moved=[]
        shift=0
        for j,size in enumerate(parts):
            mask=(1<<size)-1
            a,b=(x>>shift)&mask,(y>>shift)&mask
            if a!=b:
                moved.append((j,a,b))
            shift+=size
        assert shift==k and len(moved)>=2
        for choose in range(1,(1<<len(moved))-1):
            left,right=[],[]
            bits=0
            for u,step in enumerate(moved):
                if choose>>u&1:
                    left.append(step)
                    bits|=(step[1]^step[2])<<sum(parts[:step[0]])
                else:
                    right.append(step)
            for mid in (x^bits,y^bits):
                if upper:
                    assert 2<=mid.bit_count()<=k-2
                else:
                    assert 1<=mid.bit_count()<=k-3
            ans.add((tuple(left),tuple(right)))
    return sorted(ans,key=lambda c:(len(c[0]),len(c[1]),c))


def contradiction(profile,pairs):
    required={}
    for a,b in pairs:
        stamps=[profile[j][u,v] for j,u,v in a]
        if min(stamps)!=max(stamps):
            continue
        sign=stamps[0]
        if all(profile[j][u,v]==sign for j,u,v in b):
            return 'same'
        if required.get(b,-sign)!=-sign:
            return 'opposite_demands'
        required[b]=-sign
    return None


def check(k,e,upper):
    parts=[2]*e+[1]*(k-2*e)
    pairs=tests(k,parts,upper)
    cases=Counter(contradiction(profile,pairs) for profile in product(*(orientation(x) for x in parts)))
    assert not cases[None],(k,e,upper,cases)
    assert sum(cases.values())==18**e*2**(k-2*e)
    return dict(k=k,edges=e,pattern='one' if upper else 'empty',splits=len(pairs)//2,
                labelled=factorial(k)//(factorial(k-2*e)*factorial(e)*2**e),counts=cases)


def run():
    rows=[check(k,e,c) for k in (5,6) for e in range(k//2+1) for c in (False,True)]
    return dict(profiles=sum(sum(r['counts'].values()) for r in rows),cases=rows)


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    print(json.dumps(run(),indent=2))
