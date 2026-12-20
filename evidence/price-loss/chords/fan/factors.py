"""All local precedence options for the 53 explicitly defined triple blocks."""
from itertools import permutations
import json
from fractions import Fraction as F
from blocks import P,Q
from verify import CH,CL,N,W,show,nexp


def factors():
    rules=[]
    for mask in range(8):
        edges=[edge for i,edge in enumerate(((1,2),(1,3),(2,3))) if mask&(1<<i)]
        orders=[v for v in permutations((1,2,3)) if all(v.index(a)<v.index(b) for a,b in edges)]
        low=[v for v in orders if v[0]!=3]
        terms=[0]*3
        for v in low:
            terms[sum(x==i+2 for i,x in enumerate(v))]+=1
        rules.append(dict(arrows=edges,polynomial=terms,p=len(low),q=len(orders)))
    return rules


def product(rules,local):
    assert len(local)==53
    true=4561920
    coeff=[1]
    for i,opt in enumerate(local):
        current=rules[opt]
        true*=current["p" if i<len(P) else "q"]
        next_coeff=[0]*(len(coeff)+2)
        for degree,x in enumerate(coeff):
            for power,term in enumerate(current["polynomial"]):
                next_coeff[degree+power]+=x*term
        coeff=next_coeff
    degree=max(i for i,x in enumerate(coeff) if x)
    assert all(z for z in coeff[:degree+1])
    return true,coeff,min(89,degree)


def score(k):
    value=nexp(F(CL,CH)+F(k,250))
    return tuple(100*F(N-W+47200*k,N)*z for z in value)


def run():
    rules=factors()
    used={0:{"p":4,"q":6},1:{"p":2,"q":3},2:{"p":3,"q":3},3:{"p":2,"q":2},
          4:{"p":3,"q":3},5:{"p":1,"q":1},6:{"p":2,"q":2},7:{"p":1,"q":1}}
    assert all(rules[i][s]==z for i,r in used.items() for s,z in r.items())
    assert len(P)==25 and len(Q)==28
    l1,c1,k1=product(rules,[2]*53)
    l2,c2,k2=product(rules,[4]*53)
    assert l1==l2==4561920*3**53 and sum(c1)==sum(c2)==3**53
    assert k1==53 and k2==89 and score(k1)[1]<score(k2)[0]
    counts=[]
    for i in range(29):
        count,poly,best=product(rules,[0]*25+[1]*i+[3]*(28-i))
        assert count==4561920*4**25*3**i*2**(28-i)
        if i:
            assert previous==poly
        previous=poly
        counts.append(count)
    assert len(set(counts))==29
    return {"rules":rules,"same_counts":{"true":l1,"supported":sum(c1)+2,
            "best_n":[k1,k2],"score_bounds":[show(*score(k)) for k in (k1,k2)]},
            "same_visible_multiset":{"smallest":counts[0],"largest":counts[-1],
            "ratio":str(F(counts[-1],counts[0]))}}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
