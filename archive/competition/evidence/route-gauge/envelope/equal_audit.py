"""Reconstruct price-endpoint equality from physical windows, not a proposed code."""
from collections import Counter,defaultdict
from fractions import Fraction as F
from gzip import decompress
from hashlib import sha256
from math import factorial

from check import HERE, Graph, native_bytes, exp_neg, show


def chart():
    raw=decompress((HERE.parents[1]/"panel-identification/transfer/equal.in.gz").read_bytes())
    g=Graph.parse(raw)
    assert native_bytes(raw,tuple(range(1,501)))==(raw,(0,0))
    assert g.n==500 and g.L==1 and g.B==10**15 and not g.edges
    assert all(g.p[i]==g.q[i]==1 for i in range(1,501))
    assert g.windows[1]==(1,1) and g.windows[500]==(500,500)
    blocks=sorted(set(g.windows[2:500]))
    assert blocks[0]==(2,18) and blocks[-1][1]==499 and len(blocks)==24
    assert all(b+1==c for (_,b),(c,_) in zip(blocks,blocks[1:]))
    assert all(g.windows[i]==(l,r) for l,r in blocks for i in range(l,r+1))
    assert {i for i in range(1,501) if g.O[i]}==set(range(2,19))-{3,4,5}
    assert sum(g.O)==14
    low=g.n+sum(g.n+1-j for j in range(5,19))
    high=g.n+sum(g.n+1-j for j in range(2,16))
    assert (low,high)==(7353,7395)
    print("equal physical",sha256(raw).hexdigest(),"costs",low,high)
    def allowed(u,v):
        return u!=v and g.G[u][v]==100*g.R[u][v]
    for i in range(1,501):
        for j in range(1,501):
            if i!=j and not allowed(i,j):
                assert g.G[i][j]==0 and g.R[i][j]==1000
    # Store every labelled path's (tick, first-window cost); never merge rows.
    prev={1:[(0,g.n)]}
    for a,b in blocks+[(500,500)]:
        n=b-a+1
        for i in range(a,b+1):
            for j in range(a,b+1):
                assert allowed(i,j)==((i-j)%n in (1,n-1) and i!=j)
        nxt=defaultdict(list)
        for s in range(a,b+1):
            for sign in ((1,-1) if n>1 else (1,)):
                word=tuple(a+(s-a+sign*k)%n for k in range(n))
                ticks=sum(g.R[x][y] for x,y in zip(word,word[1:]))
                cost=sum((501-a-k)*g.O[x] for k,x in enumerate(word))
                for last,rows in prev.items():
                    if allowed(last,s):
                        add=ticks+g.R[last][s]
                        nxt[word[-1]].extend((r+add,c+cost) for r,c in rows)
        prev=nxt
    final=prev[500]
    assert len(final)==len({r for r,c in final})==131074
    assert sorted(r for r,c in final if c==low)==[0,499000]
    assert min(c for _,c in final)==low
    print("paths",len(final),"cost histogram",sorted(Counter(c for r,c in final).items()))
    return dict(final)


def classify(table):
    scale=10**32
    B=10**15
    N=500000
    sorted_ticks=sorted(table)
    maxstep=max(v-u for u,v in zip(sorted_ticks,sorted_ticks[1:]))
    assert maxstep<=5 and sorted_ticks[:2]==[0,5] and sorted_ticks[-2:]==[498998,499000]
    assert 100*exp_neg(F(499000,N)+F(7353,B))[0]>36
    # x=5j+r. Unlisted arcs have risk >= 1000 in excess of the gain rate.
    endpoint_loss=F(1000**2,2*N*(N-1000))
    assert 36*(1-endpoint_loss-F(500,501))>F(1,100)
    assert 36*(1-endpoint_loss)*F(4,2*N*N+4)>F(2,10**10)
    good=F(9,2*N*(N-3))+F(42,B)
    bad=F(121,2*N*(N+11))
    assert 36*(bad/(1+bad)-good)>F(2,10**10)
    lookup={}
    for x in range(N-10,N+11):
        for c in set(table.values()):
            t=1-F(x,N)-F(c-7353,B)
            assert abs(t)<F(1,10000)
            z=F(scale*x,N)
            h=sum(t**k/factorial(k) for k in range(10))
            e=2*abs(t)**10/factorial(10)
            lookup[x,c]=z*(h-e)//1,-((-z*(h+e))//1)
    winners={0,499000}
    worst=None
    for j in range(201,100000):
        ranks=[]
        for off in range(-10,11):
            r=N+off-5*j
            if r in table:
                ranks.append((*lookup[N+off,table[r]],r))
        ranks.sort(reverse=True)
        lo,_,r=ranks[0]
        assert r not in winners
        winners.add(r)
        gap=lo-max(q[1] for q in ranks[1:])
        assert 36*gap*10**10>scale
        if worst is None or worst>gap:
            worst=gap
    assert len(winners)==99801
    print("distinct",len(winners),"interior raw gap >",show(F(36*worst,scale),20))


if __name__=="__main__":
    assert __debug__
    classify(chart())
