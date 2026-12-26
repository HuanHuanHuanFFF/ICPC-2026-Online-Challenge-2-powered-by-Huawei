#!/usr/bin/env python3
"""Distinguish the 25 eight-element templates by exact graph isomorphism.
No census of arbitrary orders, no third-party modules. Py3.8+.
Pass --json for all unlabelled representatives (zero-based cover pairs).
"""
from collections import Counter
from itertools import permutations, product
import json
import sys

N = 8
def templates():
    def both(tag, e, a):
        yield tag, e, a
        yield tag+"*", [(y,x) for x,y in e], a
    # Type A: p,q < x < a; x < y,z; b < y, c < z.  A={a,b,c}.
    p,q,x,a,b,c,y,z=range(N)
    core=[(p,x),(q,x),(x,a),(x,y),(x,z),(b,y),(c,z)]
    for t, add in [('0',[]),('1',[(p,b)]),('2s',[(p,b),(p,c)]),('2d',[(p,b),(q,c)])]:
        yield from both("A"+t,core+add,[a,b,c])
    # Types B,C: four lower points, two upper points, A={a,b}.
    p,q,s,t,a,b,y,z=range(N)
    core=[(p,t),(q,t),(s,t),(t,a),(t,y),(t,z),(b,y),(b,z)]
    for i,extra in enumerate([[],[(p,b)]]):
        yield from both("B"+str(i),core+extra,[a,b])
    p,q,t,s,a,b,y,z=range(N)
    core=[(p,t),(q,t),(t,s),(s,a),(b,y),(y,z),(t,y),(s,z)]
    for i,extra in enumerate([[],[(p,b)]]):
        yield from both("C"+str(i),core+extra,[a,b])
    # Types D,E: p,q < x ; y < r,s ; x < a, b < y.
    p,q,x,a,b,y,r,s=range(N)
    core=[(p,x),(q,x),(x,a),(b,y),(y,r),(y,s)]
    for k,v in product(range(2),repeat=2):
        yield "D"+str(k)+str(v),core+[(x,y)]+([(p,b)] if k else [])+([(a,r)] if v else []),[a,b]
    for k in range(2):
        yield from both("E21-"+str(k),core+[(x,r),(x,s),(p,y)]+([(q,b)] if k else []),[a,b])
    yield "E22",core+[(x,r),(x,s),(p,y),(q,y)],[a,b]

def canonical(edges):
    """Canonical directed cover-graph adjacency over all labelings.
    Sorting by (in,out) degree is sound, then permute each tie block fully.
    """
    ed=set(edges); classes={}
    for v in range(N):
        key=(sum((u,v) in ed for u in range(N)),sum((v,u) in ed for u in range(N)))
        classes.setdefault(key,[]).append(v)
    best=None
    for parts in product(*(permutations(classes[key]) for key in sorted(classes))):
        names=sum(parts,())
        code=tuple(sum(1<<j for j,y in enumerate(names) if (x,y) in ed) for x in names)
        best=code if best is None or code<best else best
    return best

def properties(edges):
    V=set(range(N)); ed=set(edges)
    suc={v:{w for x,w in ed if x==v} for v in V}
    minima=V-{y for x,y in ed}; maxima={x for x in V if not suc[x]}
    paths=[]
    def dfs(seq):
        if seq[-1] in maxima:
            paths.append(tuple(seq))
        else:
            for v in suc[seq[-1]]:
                assert v not in seq
                dfs(seq+[v])
    for v in minima: dfs([v])
    gt={(seq[i],seq[j]) for seq in paths for i in range(len(seq)) for j in range(i+1,len(seq))}
    assert all(not any((x,z) in gt and (z,y) in gt for z in V) for x,y in ed)
    gap=N+len(paths)-len(minima)-len(maxima)-len(ed)
    bad=[]; width=0
    for s in range(1<<N):
        A={v for v in V if s>>v&1}
        if any(x in A and y in A for x,y in gt):continue
        width=max(width,len(A))
        if any(not any((x,y) in gt or (y,x) in gt for y in A) for x in V-A):continue
        upper=sum(sum(v in seq for seq in paths)-1 for v in A)
        if gap>upper: bad.append((sorted(A),upper))
    return gap,bad,width,len({len(seq) for seq in paths})==1

if __name__=='__main__':
    seen=set(); out=[]; count=Counter(); size=Counter(); pure=maximum=both=0
    for name,edges,marked in templates():
        key=canonical(edges)
        assert key not in seen, name
        seen.add(key)
        gap,bad,w,is_pure=properties(edges)
        assert len(bad)==1 and bad[0][0]==sorted(marked), (name,bad,marked)
        imax=len(marked)==w
        pure+=is_pure; maximum+=imax; both+=is_pure and imax
        size[len(marked)]+=1; count[len(edges)]+=1
        out.append(dict(template=name,n=N,covers=sorted(edges),A=sorted(marked),Delta=gap,U=bad[0][1],width=w,pure=is_pure))
    assert len(seen)==25 and count=={7:3,8:8,9:11,10:3} and size=={3:8,2:17}
    assert (maximum,pure,both)==(9,12,7)
    if '--json' in sys.argv: print(json.dumps(out,indent=2))
    else: print('25 nonisomorphic templates; each has exactly one violating antichain.\n'
                'by cover count:',dict(sorted(count.items())),'\nby marked size:',dict(sorted(size.items())),
                '\nmaximum/pure/both:',maximum,pure,both)
