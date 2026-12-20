"""Exact two-population level checks around a split pair at one seam configuration."""
from collections import Counter, defaultdict
from functools import lru_cache
from hashlib import sha256
from itertools import product, combinations_with_replacement
from math import gcd
from pathlib import Path
import argparse
import json

HERE=Path(__file__).resolve().parent
EDGES=((0,1),(0,2),(1,3),(2,3))


def mass_cases(d,p,q,u,stats):
    s=d-4
    L=p+q-1
    m=p+s+u
    n=q+s-u
    if m<p or n<q:
        return
    stats["sizes"]+=1
    levels=defaultdict(list)
    for x,y in product(range(m+1),range(n+1)):
        levels[q*x+p*y].append((x,y))
    required={}
    cover={}
    for t in range(s,d+1):
        req=[]
        for a,b,c in product(range(t+1),repeat=3):
            e=t-a-b-c
            if e>=0 and a+b<=m and c+e<=n:
                req.append((a,m-b,c,n-e))
        required[t]=(1<<len(req))-1
        cover[t]={k:sum(1<<i for i,(a,b,c,e) in enumerate(req)
                         if any(a<=x<=b and c<=y<=e for x,y in terms))
                  for k,terms in levels.items()}
    valid={k for k,v in cover[s].items() if v==required[s]}
    layer=cover[s+1]
    edge={(a,b) for a,b in product(valid,repeat=2) if layer[a]|layer[b]==required[s+1]}
    def covers(terms,t):
        v=0
        for k in terms:
            v|=cover[t][k]
        return v==required[t]

    @lru_cache(None)
    def square(a,b,c,e):
        return ((a,b) in edge and (a,c) in edge and (b,e) in edge and (c,e) in edge
                and covers((a,b,c,e),s+2))

    for root in sorted(valid):
        if len(levels[root])<2:
            continue
        for A,B in zip(levels[root],levels[root][1:]):
            assert abs(A[0]-B[0])+abs(A[1]-B[1])==L+1
            stats["candidate_adjacent_levels"]+=1
            def not_between(k,special):
                for x,y in levels[k]:
                    if special+max(abs(x-a)+abs(y-b) for a,b in (A,B))<=L:
                        return False
                return True
            # Exchanging labels within a pair and the two pairs preserves all tests.
            near=[k for k in sorted(valid) if (root,k) in edge and not_between(k,1)]
            far=[k for k in sorted(valid) if not_between(k,2)]
            starts=[(root,a,b,c) for a,b in combinations_with_replacement(near,2)
                    for c in far if square(root,a,b,c)]
            stats["edge_faces"]+=len(starts)
            stats["paired_faces"]+=len(starts)*(len(starts)+1)//2
            for left,right in combinations_with_replacement(starts,2):
                table=[tuple(x+y-root for x in left) for y in right]
                if not all(square(*row) for row in table[1:]):
                    continue
                if not all(square(*col) for col in list(zip(*table))[1:]):
                    continue
                if not all(square(table[a][c],table[b][c],table[a][e],table[b][e])
                           for (a,b),(c,e) in product(EDGES,repeat=2)):
                    continue
                stats["all_dimension_two"]+=1
                if not all(covers((*mat[a],*mat[b]),s+3)
                           for mat in (table,list(zip(*table))) for a,b in EDGES):
                    continue
                if not covers((v for row in table for v in row),d):
                    continue
                stats["full_visibility"]+=1
                words={(4*i+j,x,y) for i,row in enumerate(table)
                       for j,k in enumerate(row) for x,y in levels[k]}
                seen={(0,*A)}
                stack=[(0,*A)]
                while stack:
                    k,x,y=stack.pop()
                    add={v for v in words-seen if (k^v[0]).bit_count()+abs(x-v[1])+abs(y-v[2])<=L}
                    seen.update(add)
                    stack.extend(add)
                if (0,*B) not in seen:
                    raise AssertionError((d,p,q,u,A,B,table))


def run():
    out={}
    for d in range(4,7):
        c=Counter()
        for r in range(4,11):
            for p in range(1,1+r//2):
                q=r-p
                if gcd(p,q)==1:
                    for u in (-1,0,1):
                        mass_cases(d,p,q,u,c)
        out[str(d)]=dict(c)
        print(d,c,flush=True)
    return out


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--create",action="store_true")
    args=parser.parse_args()
    blob=(json.dumps(run(),indent=2)+"\n").encode()
    path=HERE/"layers.json"
    if args.create and not path.exists():
        with path.open("xb") as f:f.write(blob)
    assert blob==path.read_bytes()
    print(sha256(blob).hexdigest())
