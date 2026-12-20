"""Frozen incidence for the axes candidate. There is no external input."""
from second import *
import itertools
import hashlib

A=HOT
C1=242587099112
FIXED=(15412000,485000)


def labels():
    ang=arrange({i:486+v for i,v in enumerate(A,1)},Y)
    chosen=dict(zip(SLOTS,[487,488]+[486+h for h in A if h not in (1,2)],strict=True))
    mid=arrange(chosen,Y[:9]+Y[10:51]+Y[9:10]+Y[51:])
    low,_,_,third=points()
    return low,ang,mid,third


def rails():
    q=labels()
    pos=[{v:i for i,v in enumerate(w,1)}for w in q]
    windows=[(0,0)]+[(min(t[x]for t in pos),max(t[x]for t in pos)) for x in range(1,501)]
    assert all(windows[i][0]==i for i in range(1,487))
    edges=[]
    hot=list(range(487,501))
    for u,v in itertools.combinations(hot,2):
        if all(row[u]<row[v] for row in pos):
            edges.append((u,v))
    # First six pairs may turn. The tenth cold can stay pending.
    cold=[[x for x in q if x!=10] for q in ([i,i+1]for i in range(1,12,2))]+[[v] for v in Y[12:]]
    for a,b in zip(cold,cold[1:]):
        edges.extend(itertools.product(a,b))
    edges.extend([(7,10),(8,10),(10,89)])
    for row in pos:
        assert all(row[u]<row[v] for u,v in edges)
    return windows,edges


def masks():
    present=labels()
    return [set(zip(q,q[1:])) for q in present]


def at(i):
    return ((10000 if i<=487 else 1)-(i in (1,2,3,15,487)),
            50000*(i>486)-87*(i==487)-2*(i==488))


def inspect():
    wins,edges=rails()
    q=labels()
    arcs=masks()
    print("DAG",len(edges))
    for i,z in enumerate(q):
        assert sorted(z)==q[0]
        print("order",i,bill(z),[(j,len(arcs[i]&arcs[j])) for j in range(4) if j!=i])
    print("H,U",arcs[1]&arcs[3],"M,U",arcs[2]&arcs[3])
    for row in q:
        print("".join(f"{i}:{v} "for i,v in enumerate(row,1) if v>486))
    # The first certification is global: check for any proper, divisible cut.
    for i,j in itertools.combinations(range(4),2):
        p,t=q[i],q[j]
        cuts=[]
        for k in range(1,500):
            if set(p[:k])==set(t[:k]) and (p[k-1]==t[k-1] or p[k]==t[k]) and p[:k]!=t[:k] and p[k:]!=t[k:]:
                cuts.append(k)
        print("divisible",i,j,cuts[:10])


if __name__=="__main__":inspect()
