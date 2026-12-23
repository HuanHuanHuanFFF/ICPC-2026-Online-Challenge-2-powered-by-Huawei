"""Independent exact rank tests for small, naturally labelled posets."""
from collections import Counter
from itertools import combinations,permutations
from math import gcd
from pathlib import Path
import json


def rank(rows):
    # Integral row operations and primitive reduction. No modulus.
    pivots = {}
    for line in rows:
        row = list(line)
        for j,x in enumerate(row):
            if not x:
                continue
            if j not in pivots:
                scale = gcd(*row)
                pivots[j] = [v//scale for v in row]
                break
            basis = pivots[j]
            for k in range(j,len(row)):
                row[k] = basis[j]*row[k]-x*basis[k]
    return len(pivots)


def check(n):
    ids = tuple(range(n))
    tuples = list(permutations(ids))
    pairs = list(combinations(ids,2))
    adj = [set(zip(w,w[1:])) for w in tuples]
    rel = [set(combinations(w,2)) for w in tuples]
    totals = Counter()
    for mask in range(1<<len(pairs)):
        P = {xy for i,xy in enumerate(pairs) if mask>>i&1}
        if any((x,y) in P and (y,z) in P and (x,z) not in P for x,y,z in combinations(ids,3)):
            continue
        totals['posets'] += 1
        valid = [i for i,r in enumerate(rel) if P<=r]
        totals['orders'] += len(valid)
        E = sorted(set.union(*(adj[i] for i in valid)))
        free = sorted(set(pairs)-P)
        edge = [[int(e in adj[i]) for e in E] for i in valid]
        order = [[int(z in rel[i]) for z in free] for i in valid]
        ar = rank(edge)
        both = rank([a+b for a,b in zip(edge,order)])
        # All path row/column identities, including their dependencies.
        rows = [[(n-1)*int(a==x)-1 for a,b in E] for x in ids if any(a==x for a,b in P)]
        cols = [[(n-1)*int(b==y)-1 for a,b in E] for y in ids if any(b==y for a,b in P)]
        assert ar==len(E)-rank(rows+cols), P
        H = {x:{y for y in ids if y!=x and (x,y) not in P and (y,x) not in P} for x in ids}
        sentinels = len({tuples[i][0] for i in valid})+len({tuples[i][-1] for i in valid})
        isolated = sum(not v for v in H.values())
        assert ar==len(E)+sentinels-2*n+isolated
        triangle = [(x,y) for x,y in free if H[x]&H[y]]
        low = [y for y in ids if len(H[y])==2 and tuple(sorted(H[y])) in free]
        assert both-ar==len(triangle)-len(low), P
        hidden = []
        for x,y in set(free)-set(triangle):
            X = {x}|{b for a,b in P if a==x}
            Y = {y}|{a for a,b in P if b==y}
            for i in valid:
                value = sum((a in X and b in Y)-(a in Y-{y} and b in X-{x}) for a,b in adj[i])
                assert value==int((x,y) in rel[i])
                totals['nontriangle_identity_checks'] += 1
            hidden.append([int(z==(x,y)) for z in free])
        for y in low:
            x,z = sorted(H[y])
            prev = {y}|{a for a,b in P if b==y}
            after = {y}|{b for a,b in P if a==y}
            for i in valid:
                value = sum((a==x and b in prev)+(a in after and b==z)+((a,b)==(x,z))
                            for a,b in adj[i])
                assert value==int((x,y) in rel[i])+int((y,z) in rel[i])
                totals['degree_two_identity_checks'] += 1
            hidden.append([int((a,b) in ((x,y),(y,z)))-int((b,a) in ((x,y),(y,z))) for a,b in free])
        assert rank(hidden)==len(hidden)==len(free)-both+ar
    return dict(n=n,**totals)


if __name__=='__main__':
    data = [check(n) for n in range(2,6)]
    print(data)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
