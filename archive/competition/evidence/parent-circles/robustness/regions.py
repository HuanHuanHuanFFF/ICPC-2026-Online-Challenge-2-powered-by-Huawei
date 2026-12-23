"""Fixed representative words for the four residual re-pairings. Label 500 stays last."""
from itertools import product
from collections import Counter
from pathlib import Path
import json

from triples import K, BASE, B, O, P, alternatives, outcome

HERE=Path(__file__).resolve().parent
SHAPES=list(alternatives(list(range(6))))


def inputs():
    for line in (HERE/"residual.txt").read_text().splitlines():
        if line.strip():
            shape,*slot,gap=map(int,line.split())
            s=[v-1 for v in slot]
            y=s+[K+t for t in s]
            changed=[(y[a],y[b]) for a,b in SHAPES[shape]] + [BASE[0]]
            bounds=[0]+s+[K]
            normal=[BASE[a+1:b] for a,b in zip(bounds,bounds[1:])]
            assert outcome(changed+sum(normal,[])) == (1,gap)
            yield (shape,slot),changed,normal,bounds


def materialize(chosen):
    p=list(range(1,501))+[0]
    for a,b in chosen:
        p[a],p[b]=p[b],p[a]
    v=p[0]
    route=[]
    while v:
        route.append(v)
        v=p[v]
    return route if len(route)==500 else None


def price(route):
    cost,tokens=0,1
    for v in route:
        cost+=tokens*P[v]+O[v]
        tokens+=O[v]
    return cost-B


def encode(route,edges):
    assert sorted(route)==list(range(1,501))
    successor=dict(zip([0]+route,route+[0]))
    assert successor[500]==0
    mask=0
    for i,(u,v) in enumerate(edges):
        if successor[u]==v+1:
            assert successor[v]==u+1
            mask |= 1 << i
        else:
            assert successor[u]==u+1 and successor[v]==v+1
    return mask


def regions(changed,normal,bounds):
    for mask in range(256):
        edges=[e for i,e in enumerate(changed) if mask>>i&1]
        edges += [s[0] for i,s in enumerate(normal,4) if mask>>i&1]
        word=materialize(edges)
        if word is None:
            continue
        loc={v:i for i,v in enumerate(word)}
        # Positions 1..k-1, excluding the two fixed ends of each segment.
        segments = []
        for l,r in zip(bounds,bounds[1:]):
            positions=[]
            for i in range(l+2,r):
                x,y=sorted((loc[i],loc[i+K]))
                positions.append((x,y,i))
                word[x],word[y]=i,i+K
            assert all(b[0]==a[0]+1 and b[1]==a[1]+1 for a,b in zip(positions,positions[1:]))
            assert positions[-1][0]<positions[0][1]
            segments.append(positions)
        yield mask,word,segments


def representatives():
    results=[]
    for label,changed,normal,bounds in inputs():
        edges=changed+sum(normal,[])
        result={"label":label}
        hist=Counter()
        choices=[([],s,s[:1],s[-1:],s[1:],s[:-1]) for s in normal]
        for pattern in product(range(6),repeat=4):
            common=sum((choices[i][v] for i,v in enumerate(pattern)),[])
            for mask in range(16):
                selected=common+[e for i,e in enumerate(changed) if mask>>i&1]
                if len(selected)%2 or len(selected) in (0,K):
                    continue
                loops,gap=outcome(selected)
                hist["boundary_even"]+=1
                if loops==1:
                    hist["boundary_single"]+=1
                    if gap<=0:
                        hist["boundary_affordable"]+=1
                        result.setdefault("boundary_witness",[pattern,mask,len(selected),gap])
        for code,word,slots in regions(changed,normal,bounds):
            hist["regions"]+=1
            for assignment in product((0,1,2),repeat=4):
                copy=word[:]
                for mode,positions in zip(assignment,slots):
                    for x,y,i in positions:
                        if mode and (i%2 == mode-1):
                            copy[x],copy[y]=copy[y],copy[x]
                bits=encode(copy,edges)
                hist["physical_tests"]+=1
                if bits.bit_count() in (0,K):
                    continue
                delta=price(copy)
                if delta<=0:
                    hist["physical_affordable"]+=1
                    result.setdefault("physical_witness",[code,assignment,bits.bit_count(),delta])
        result["counts"]=hist
        results.append(result)
    return results


if __name__=="__main__":
    print(json.dumps(representatives(),indent=2))
