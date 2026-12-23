"""Checks by direct labellings, literal incidences, exact rational arithmetic."""

from collections import Counter
from fractions import Fraction as F
from itertools import permutations,product
from math import factorial
from json import dumps,loads
from random import Random
from functools import partial

from markers import orbit_lengths,diagram,numerator,probability
from response import matched
from pieces import HERE
from ports import mul,signbit,kernel_value,perms
from higher import apply_pairing
from envelope import partitions,probes,candidate_diagrams,responses
from contract import assess
from bounds import interval
from host import improve
from joint import cross


def marker_test():
    total=Counter()
    for n in range(2,8):
        labels=list(range(n))
        orders=[]
        for line in permutations(labels):
            b=[0]*n
            sigma=[0]*n
            for i,x in enumerate(line):
                b[x]=line[(1-i)%n]
                sigma[x]=line[(i+1)%n]
            tags=[1] if b[0]==0 else [2] if b[0]==1 else []
            if n>=3 and b[0]==0 and b[1]==2:
                tags.append(3)
            if n>=4 and b[0]==1 and b[2]==3:
                tags.append(4)
            if tags:
                orders.append((sigma,tags))
        for image in permutations(labels):
            p=dict(enumerate(image))
            counts=Counter()
            for sigma,tags in orders:
                v,s=image[sigma[0]],1
                while v:
                    s+=1
                    v=image[sigma[v]]
                if s==n:
                    counts.update(tags)
            total['base_permutations']+=1
            total['labelled_cases']+=factorial(n)
            for r in range(1,1+min(4,n)):
                pattern=diagram(p,list(range(r)))
                assert counts[r]==numerator(n,pattern)==matched(n,*pattern)
                total['marker_equalities']+=1
    return total


def permutation(lengths):
    v=[]
    for s in lengths:
        q=len(v)
        v.extend(q+(j+1)%s for j in range(s))
    return tuple(v)


def shape(p):
    return tuple(sorted(orbit_lengths(dict(enumerate(p)))))


def port_test():
    rng=Random(20261220)
    sizes=[]
    for r in range(1,9):
        classes=[(s,permutation(s)) for s in partitions(r)]
        long=[(0,)+p for p in permutations(range(1,r))]
        long=[tuple(dict(zip(p,p[1:]+p[:1]))[x] for x in range(r)) for p in long]
        # Central group convolution twice with the long-cycle indicator.
        conv={s:Counter(shape(mul(v,c)) for c in long) for s,v in classes}
        K={s:kernel_value(v) for s,v in classes}
        left={s:sum(k*K[u] for u,k in mult.items()) for s,mult in conv.items()}
        for s,mult in conv.items():
            assert sum(k*left[u] for u,k in mult.items())==int(len(s)==1)
        # Compare compressed subset sums with literal rational entries.
        checks=0
        for parity in range(min(2,r)):
            feasible=[p for p in perms(r) if signbit(p)==parity]
            targets=[p for p in perms(r) if signbit(p)==((r-1-parity)%2)]
            vals={p:rng.randint(-5000,5000) for p in rng.sample(feasible,min(29,len(feasible)))}
            chosen=rng.sample(targets,min(31,len(targets)))
            direct=apply_pairing(r,vals,chosen)
            for q in chosen:
                assert direct[q]==factorial(r)*factorial(r-1)*sum(K[shape(mul(p,q))]*v for p,v in vals.items())
                checks+=1
        sizes.append((r,len(classes),checks))
    return sizes


def small_case(w):
    n=len(w)
    g=[[i for i,c in enumerate(w) if c==j] for j in range(1+max(w))]
    total=accepted=0
    witness=None
    observed=[0,0,0]
    for tails in product(*(permutations(v[1:]) for v in g)):
        circles=[(x[0],)+t for x,t in zip(g,tails)]
        total+=1
        q={x:(y+1)%n for part in circles for x,y in zip(part,part[1:]+part[:1])}
        if not len(list(orbit_lengths(q)))==1:
            continue
        if witness is None:
            flat=[x for part in circles for x in part]
            witness={'lengths':[len(x) for x in g], 'p':[flat.index((x+1)%n) for x in flat]}
        for shifts in product(*(range(len(x)) for x in g)):
            accepted+=1
            mid=[0]*n
            for part,h in zip(circles,shifts):
                for i,x in enumerate(part):
                    mid[x]=(part[(1+2*h-i)%len(part)]+1)%n
            for x,y in enumerate(mid):
                if x==y:
                    observed[0]+=1
                elif x<y and mid[y]==x:
                    observed[1+(w[x]!=w[y])]+=1
    if witness is None:
        return None
    mult=1
    for v in g:
        mult*=len(v)
    return witness,F(accepted,total*mult),[F(a,accepted) for a in observed],accepted


def color_test():
    raw=loads((HERE.parent/'crosscheck/color_exact.json').read_bytes())['details']
    total=Counter()
    limits={m:probes(m,list(range(m+1))) for m in range(7,10)}
    for word,prob,expected in raw:
        result=small_case(tuple(map(int,word)))
        if result is None:
            assert prob=='0'
            continue
        w,ratio,target,count=result
        assert ratio==F(prob) and sum(target)==F(expected)
        full=assess(w)
        assert F(full['mass_ratio'])==ratio and not full['unresolved']
        assert list(map(F,full['certain']))==target
        total['exact_profiles']+=1
        total['accepted_axis_labellings']+=count
        limited=assess(w,cuts=2)
        if limited['unresolved']:
            lo,hi,_=interval(w,limited,limits,partial(improve,three=True),cross)
            assert lo<=sum(target)<=hi
            total['forced_local_bounds']+=1
    return total


def response_test():
    t=0
    for n in range(4,17):
        for k,d,g,c in candidate_diagrams(n):
            assert responses(n,d,g,c,True)==responses(n,d,g,c,False)
            t+=1
    return t


def run():
    return dict(marker=marker_test(),port=port_test(),small=color_test(),responses=response_test())


if __name__=='__main__':
    print(dumps(run(),indent=2))
