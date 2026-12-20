"""Local oriented cubes and exact central-binomial loss coefficients."""
from collections import Counter
from fractions import Fraction as F
from itertools import product
from math import comb


def mass(n):
    return F(comb(n,n//2),2**n)


def strong(d, center, j, leaf):
    # leaf bits give the high x_j at y=0 and y=1.
    if leaf not in (1,2):
        return False
    return all((center>>x)&1 == (leaf&1)^((x>>j)&1) for x in range(2**d))


def test_orientation(d,center,leaves):
    n=2**(d+1)
    edges=[[] for _ in range(n)]
    for v in range(n):
        y=v>>d
        for j in range(d+1):
            if v>>j&1:
                continue
            high=(center>>v)&1 if j==d else (leaves[j]>>y)&1
            low=v if high else v+(1<<j)
            edges[low].append(low^(1<<j))
    # All strictly quality-increasing orientations must be acyclic.
    available=set(range(n))
    closure=[set() for _ in range(n)]
    lengths=[1]*n
    while available:
        v=next((u for u in available if not set(edges[u]) & available),None)
        if v is None:
            return "cycle"
        available.remove(v)
        for z in edges[v]:
            closure[v].update(closure[z]|{z})
            lengths[v]=max(lengths[v],1+lengths[z])
    if max(lengths)<=d+1:
        assert sum(strong(d,center,j,x) for j,x in enumerate(leaves))==1
        return "short"
    if d==1:
        # The four states contain the order of a Boolean square.
        assert any(len(row)==3 for row in closure)
        assert any(all(v==u or v in closure[u] for u in range(n)) for v in range(n))
    return "long"


def contexts(d):
    counts=Counter()
    result={}
    for center in range(2**(2**d)):
        for leaves in product(range(4),repeat=d):
            outcome=test_orientation(d,center,leaves)
            result[center,leaves]=outcome
            counts[outcome]+=1
    print(f"leaves={d} abstract orientations={dict(counts)}")
    freq=Counter()
    all_cases=0
    for center in range(2**(2**d)):
        # 4 means this external context has an unusable edge.
        for array in product(range(5),repeat=2*d):
            rows=[array[2*j:2*j+2] for j in range(d)]
            short=sum(result.get((center,choices))=="short" for choices in product(*rows))
            all_cases+=1
            if short==2**d:
                assert any(lo==hi and strong(d,center,j,lo)
                           and all(other==j or vals[0] in (0,3) and vals[1] in (0,3)
                                   for other,vals in enumerate(rows))
                           for j,(lo,hi) in enumerate(rows))
                continue
            assert 2*short<=2**d
            freq[2**d-short]+=1
    print(f"  maps={all_cases}, number of bad contexts at unclean centers={dict(freq)}")


def complements():
    paths=0
    for a in range(8):
        for seq in product((1,2,4),repeat=3):
            path=[a]
            for step in seq: path.append(path[-1]^step)
            if len(set(path))!=4: continue
            paths+=1
            b,c,d,e=sorted(set(range(8))-set(path))
            assert any((b^x).bit_count()==1 and (y^z).bit_count()==1
                       for x,y,z in [(c,d,e),(d,c,e),(e,c,d)])
    print("three-cube oriented paths with complement matching",paths)


def inequalities():
    total=0
    for a in range(16,251):
        assert F(7,8)*mass(a-2)<=F(14,15)*mass(a)
        # j is the number of bad stars; even/odd denominator estimates.
        for j in range(1,a+1):
            loss=1-mass(a+j)/mass(a)
            gap=j-a%2
            assert loss>=F(gap,2*a+3*j+2)
            assert min(loss,F(1,15))>=F(gap,15*a)
            total+=1
    print("exact checks of binomial losses",total)


if __name__=="__main__":
    contexts(1)
    contexts(2)
    complements()
    inequalities()
