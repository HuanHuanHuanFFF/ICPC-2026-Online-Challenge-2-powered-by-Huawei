"""Explicit all-legal example, uniform base quality and three fixed marker slots."""
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from instances import render


def free(k):
    if k<=47:
        return k
    if k<=271:
        return 2*k-47
    return 496+2*(k-272)


def graph(j=18010):
    # Zero-based program labels: X 0..23, F 24..46, G 47..49, B 50..273,
    # Y 274..497, W 498..499. Positions are one-based.
    weights = [(kind,i,t) for kind,row in enumerate([
        [5*i-i%2 for i in range(8)],
        [200*i for i in range(10)],
        [40*i for i in range(5)]]) for i,t in enumerate(row)]
    weights.sort(key=lambda x:-x[2])
    triggers = [2486]+[4900]*16+[50000]*7
    jobs = [(o,1) for o in triggers]
    jobs += [(0,1+5*w) for _,_,w in weights]
    jobs += [(0,p) for p in (5001,10000,5002)]
    jobs += [(0,9999)]*224
    jobs += [(0,1+min(9999,max(0,232993-9999*(68-k)))) if k<=68 else (0,1)
             for k in range(1,225)]
    jobs += [(0,1),(0,1)]
    windows = [(1,free(248+i)) for i in range(24)]
    windows += [(1,500)]*26
    windows += [(free(i+24),free(i+48)) for i in range(224)]
    windows += [(48+2*i,48+2*i) for i in range(224)]
    windows += [(497,497),(499,499)]
    edges = [(i,i+1) for i in [*range(23),47,48,*range(50,273)]]
    arcs = {}
    def set_edge(u,v,w):
        assert (u,v) not in arcs and u!=v
        arcs[u,v]=(100*w,w) if w>=0 else (0,1)
    for i in range(23):
        set_edge(i,24+i,1000)
        set_edge(24+i,i+1,1000)
    set_edge(23,274,1000)
    for i in range(224):
        set_edge(274+i,50+i,1000)
        if i<223:
            set_edge(50+i,275+i,1000)
    for x in range(24,50):
        set_edge(273,x,1000)
        for y in range(24,x):
            set_edge(x,y,-1)
        if x!=49:
            set_edge(x,50,-1)
        kind,_,w=weights[x-24] if x<47 else (x-47,None,[1000,2000,1000][x-47])
        set_edge(x,498,w if kind==0 else -1)
        set_edge(498,x,w//2 if kind==1 else -1)
        set_edge(x,499,w//2 if kind==1 else -1)
        set_edge(499,x,w if kind==2 else -1)
    assert len(windows)==len(jobs)==500
    return render(500*j,1,1221457089659,jobs,arcs,edges,windows,uniform=True)
