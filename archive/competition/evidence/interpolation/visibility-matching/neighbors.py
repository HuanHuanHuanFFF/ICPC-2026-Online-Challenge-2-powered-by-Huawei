"""The same listed exact-level charts, now around a changing physical edge."""
from collections import Counter, defaultdict
from functools import lru_cache
from hashlib import sha256
from itertools import product, combinations_with_replacement
from pathlib import Path
from math import gcd
import argparse
import json

HERE=Path(__file__).resolve().parent
EDGES=((0,1),(0,2),(1,3),(2,3))


def panel(d,p,q,u,c):
    t=d-4
    m,n=p+t+u,q+t-u
    if m<p or n<q:
        return
    c["sizes"]+=1
    r=p+q
    level=defaultdict(list)
    for x,y in product(range(m+1),range(n+1)):
        level[q*x+p*y].append((x,y))
    # Each four-bit face leaves t+dim ordinary positions to prescribe.
    required={}
    cover={}
    for j in range(5):
        patterns=[(a,b,h,t+j-a-b-h) for a,b,h in product(range(t+j+1),repeat=3)
                  if a+b<=m and a+b+h<=t+j and t+j-a-b<=n]
        required[j]=(1<<len(patterns))-1
        cover[j]={s:sum(1<<i for i,(a,b,h,k) in enumerate(patterns)
                        if any(x>=a and m-x>=b and y>=h and n-y>=k for x,y in terms))
                  for s,terms in level.items()}
    valid=sorted(k for k in level if cover[0][k]==required[0])
    def complete(j,rows):
        mask=0
        for v in rows:
            mask |= cover[j][v]
        return mask==required[j]
    dist={(a,b):min(abs(x-z)+abs(y-w) for x,y in level[a] for z,w in level[b]) for a,b in product(valid,repeat=2)}
    adjacent={(a,b) for a,b in product(valid,repeat=2) if complete(1,(a,b))}

    @lru_cache(None)
    def square(row):
        return all((row[i],row[j]) in adjacent for i,j in EDGES) and complete(2,row)

    @lru_cache(None)
    def two(first,second):
        return all(square((first[i],first[j],second[i],second[j])) for i,j in EDGES) and complete(3,first+second)

    for a,b in adjacent:
        if a>=b or dist[a,b]<r-1:
            continue
        c["candidate_special_edges"]+=1
        def safe(i,j,z):
            if z not in valid:
                return False
            return (dist[a,z]+i.bit_count()+j>=r or dist[b,z]+(i^1).bit_count()+j>=r)
        next_pairs=[(x,y) for x,y in adjacent if (a,x) in adjacent and (b,y) in adjacent
                    and safe(2,0,x) and safe(3,0,y) and complete(2,(a,b,x,y))]
        c["first_faces"]+=len(next_pairs)
        for x,y in next_pairs:
            root=(a,b,x,y)
            def shifted(j):
                for v in valid:
                    row=tuple(k+v-a for k in root)
                    if all(safe(i,j,z) for i,z in enumerate(row)) and square(row):
                        yield row
            near=[row for row in shifted(1) if two(root,row)]
            if not near:
                continue
            far=list(shifted(2))
            c["parallel_choices"]+=len(near)
            for f,g in combinations_with_replacement(near,2):
                for h in far:
                    if not two(f,h) or not two(g,h):
                        continue
                    matrix=(root,f,g,h)
                    cols=list(zip(*matrix))
                    if not all(square(col) for col in cols):
                        continue
                    if not all(complete(3,cols[i]+cols[j]) for i,j in EDGES):
                        continue
                    if not complete(4,root+f+g+h):
                        continue
                    c["full_visibility"]+=1
                    # By the same-status check, each full four-bit assignment
                    # already has one color. A close pair between two such fibers
                    # forces their colors to agree too.
                    labels=root+f+g+h
                    reached={0}
                    for _ in range(15):
                        reached|={i for i in range(16) if any(dist[labels[i],labels[j]]+(i^j).bit_count()<r for j in reached)}
                    if 1 not in reached:
                        raise AssertionError((d,p,q,u,matrix))


def run():
    out={}
    for d in range(4,7):
        c=Counter()
        for r in range(4,11):
            for p in range(1,r//2+1):
                if gcd(r,p)==1:
                    for u in (-1,0,1):
                        panel(d,p,r-p,u,c)
        out[str(d)]=dict(c)
        print(d,c,flush=True)
    return out


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--create",action="store_true")
    args=parser.parse_args()
    raw=(json.dumps(run(),indent=2)+"\n").encode()
    out=HERE/"neighbors.json"
    if args.create and not out.exists():
        with out.open("xb") as f:f.write(raw)
    assert out.read_bytes()==raw
    print(sha256(raw).hexdigest())
