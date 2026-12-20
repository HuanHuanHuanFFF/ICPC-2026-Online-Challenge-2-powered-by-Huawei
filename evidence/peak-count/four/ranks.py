"""Exact four-group rank inequalities; ordinary package flow on small weighted layers."""
from itertools import product,combinations
from collections import Counter
from math import prod
import json
from pathlib import Path
import sys


def shapes():
    for a in range(5):
        for b in range(1+a//2):
            yield "+"*(a-b)+"-"*b+"0"*(4-a)


def cover(signs):
    atoms=[((3,0),(3,1),(1,1),(1,2)) if s!="0" else ((2,0),(4,1),(2,2))
           for s in signs]
    nodes=[''.join(map(str,t)) for t in product(*(range(len(t)) for t in atoms))]
    weights={v:prod(a[int(i)][0] for i,a in zip(v,atoms)) for v in nodes}
    level={v:sum(a[int(i)][1] if s!="-" else 2-a[int(i)][1]
                 for i,a,s in zip(v,atoms,signs)) for v in nodes}
    arcs=[]
    for v in nodes:
        for i,s in enumerate(signs):
            for a,b in (("01","12") if s=="0" else ("01","02","13")):
                if s=="-": a,b=b,a
                if v[i]==a:
                    arcs.append((v,v[:i]+b+v[i+1:]))
    return weights,level,arcs


def create(path):
    from networkx import DiGraph,maximum_flow
    all_rows={}
    for signs in shapes():
        weights,level,arcs=cover(signs)
        rows=[]
        for h in range(8):
            net=DiGraph()
            for u,v in arcs:
                if level[u]==h:
                    net.add_edge("s",u,capacity=weights[u])
                    net.add_edge(v,"t",capacity=weights[v])
                    net.add_edge(u,v,capacity=4096)
            _,used=maximum_flow(net,"s","t")
            rows.extend([u,v,num] for u,row in used.items() for v,num in row.items()
                        if num>0 and u!="s" and v!="t")
        all_rows[signs]=rows
    path.write_text(json.dumps(all_rows,separators=(",",":"))+"\n",encoding="ascii",newline="\n")


def check(path):
    rows=json.loads(path.read_text(encoding="ascii"))
    for signs in shapes():
        weights,level,arcs=cover(signs)
        arcs=set(arcs)
        size=Counter()
        for u,q in weights.items():
            size[level[u]]+=q
        inside,outside=Counter(),Counter()
        for u,v,x in rows[signs]:
            assert (u,v) in arcs and level[u]+1==level[v] and isinstance(x,int) and x>0
            inside[v]+=x
            outside[u]+=x
        top=max(size,key=size.get)
        for u,q in weights.items():
            assert 0<=inside[u]<=q and 0<=outside[u]<=q
            if level[u]<top: assert outside[u]==q
            if level[u]>top: assert inside[u]==q
        assert sum(size.values())==4096
        print(signs,"layers",[size[h] for h in range(9)],"bound",size[top],
              "nonzero transport entries",len(rows[signs]))


def multiply(f,g):
    ans=[0]*(len(f)+len(g)-1)
    for i,x in enumerate(f):
        for j,y in enumerate(g): ans[i+j]+=x*y
    return ans


def split(special,reverse,chains):
    ans=0
    for keep in product((0,1),repeat=special):
        for length in chains:
            polynomial=[1]*length
            for _ in range(3-special): polynomial=multiply(polynomial,[2,4,2])
            for i,bit in enumerate(keep):
                if bit:
                    polynomial=multiply(polynomial,[3,3,1] if i<reverse else [1,3,3])
            ans+=max(polynomial)
    return ans


if __name__=="__main__":
    path=Path(__file__).with_name("adjacent.json")
    if "--produce" in sys.argv and not path.exists(): create(path)
    check(path)
    for m in range(4):
        for t in range(m//2+1):
            for chains in [[2,2,2,1],[4,2,2]]:
                val=split(m,t,chains)
                assert val<1120
                print(f"rest {m} special {t} reversed, marked chains {chains}: {val}")
