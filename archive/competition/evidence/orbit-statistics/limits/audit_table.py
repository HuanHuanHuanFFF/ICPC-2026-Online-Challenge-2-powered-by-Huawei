"""Recompute the finite envelopes and check the unshifted marked matrices."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from math import factorial
from json import dumps
from random import Random

from envelope import SCALE,candidate_diagrams,responses
from markers import probability,numerator
from response import matched
from table import table,generate


def audit(n,bands,rng):
    count=Counter()
    buckets=defaultdict(list)
    for kind,d,g,c in candidate_diagrams(n):
        buckets[(kind,d)].append((g,c))
    for (kind,d),vectors in buckets.items():
        indices=set(range(len(vectors))) if n<=16 else set(rng.randrange(len(vectors)) for _ in range(6))|{0,len(vectors)-1}
        for idx in indices:
            g,c=vectors[idx]
            u=n-sum(c)
            parity=(n-len(c))%2
            A,B=responses(n,d,g,c,False)
            assert (A,B)==responses(n,d,g,c,True)
            count['unsimplified_response']+=1
            for q in sorted({parity,parity+2,u-((u+parity)%2)}):
                if q<0 or q>u or (q==0 and u):
                    continue
                rest=tuple(sorted((u//q+int(i<u%q) for i in range(q)))) if q else ()
                den=probability(tuple(sorted(c+rest)))*factorial(n)
                assert den>0 and den.denominator==1
                value=numerator(n,(d,g,rest))
                assert value==matched(n,d,g,rest)
                polynomial=[1]+[0]*u
                for step in rest:
                    for j in reversed(range(step,u+1)):
                        polynomial[j]-=polynomial[j-step]
                assert sum(a*b for a,b in zip(A,polynomial))==value*SCALE*(n+1)
                assert sum(a*b for a,b in zip(B,polynomial))==den*(n+1)
                count['unmarked_cycle_checks']+=1
                for z,v in bands.items():
                    if rest.count(1)<=z:
                        lo,hi=v[kind]
                        assert lo*den<=value*SCALE<=hi*den
                        count['within_interval']+=1
    return count


def run():
    old=table()
    rng=Random(20261220)
    total=Counter()
    for record in generate():
        n=record['m']
        limits=record['limits']
        assert {z:{k:list(t) for k,t in data.items()} for z,data in limits.items()}==old.pop(n)
        total['sizes']+=1
        total['fixed_caps']+=len(limits)
        total.update(audit(n,limits,rng))
    assert not old
    return dict(total)


if __name__=='__main__':
    print(dumps(run(),indent=2))
