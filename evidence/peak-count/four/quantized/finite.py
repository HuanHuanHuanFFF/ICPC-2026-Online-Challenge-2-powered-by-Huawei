"""Independent arithmetic for a fixed 14-slot window and four five-group score tables."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from itertools import product,pairwise
from math import comb
from json import dumps


def window():
    cases=0
    for low in range(-5,6):
        for high in range(low,6):
            if high-low>8:
                continue
            freeze=int(low==-5)
            for r in range(low,high+1):
                d=7-r-freeze
                assert 2<=d<=11
            cases+=1
    by_count=defaultdict(Counter)
    for word in product(range(4),repeat=6):
        q=sum(x.bit_count() for x in word)
        partial=sum(x in (1,2) for x in word)
        by_count[q,partial][word[0]]+=1
    for q in range(1,12):
        modes=(1,) if q%2 else (0,2)
        tags=[by_count[q,m] for m in modes]
        values=[sum(F(row[u],sum(row.values())) for row in tags)/len(modes) for u in range(4)]
        assert values==[F(x,12) for x in (11-q,1,1,q-1)]
    cut=comb(14,7)
    assert cut==3432
    N=631490
    assert N-2==2*92*cut
    for energy in (83,92):
        loss=F(2*energy,64*N)
        assert loss<F(1,64*cut) and loss<F(2*(energy+1),64*(N+220))
        assert 1-loss>F(99,100)
    assert F(7,8)*N/(N-1)<F(88,100)
    assert F(7,8)**500*1001<F(88,100)
    return dict(rank_intervals=cases,pair_configurations=sum(sum(c.values()) for c in by_count.values()),
                largest_layer=cut,first_N=N,first_g=N//2+2)


def formulas():
    for n in range(3,150):
        B,U,V,W=[comb(2*n,n-t) for t in range(4)]
        base=2**(n+2)*comb(2*n+4,n+2)
        mixed=2**n*(26*B+28*U+7*V+3*W)
        same=2**n*(19*B+31*U+13*V+W)
        den=(n+1)*(n+2)*(n+3)
        assert (base-mixed)*den==2**n*B*(n-1)*(19*n+12)
        assert (base-same)*den==2**n*B*2*(2*n+1)*(7*n+15)
        assert base>mixed>same
    a,b=F(8,17)+F(2,1000),F(9,17)-F(2,1000)
    assert a/F(99,100)<b/F(101,100)
    return dict(checked_n=[3,149],in_radius=str(a),out_radius=str(b))


def order_interval(x,center):
    # log((1+u) exp(-u)) with a two-sided geometric remainder bound.
    u=F(x-center,center)
    assert abs(u)<F(1,100)
    total=-sum((-u)**j/j for j in range(2,19))
    error=abs(u)**19/(19*(1-abs(u)))
    return total-error,total+error


def five(mixed,reverse):
    scale=8*17*5000
    center=1000*scale
    labels=list(product((0,1),repeat=3))
    f=[]
    code=[]
    ordinary=[]
    rank=[]
    for x,y,z in labels:
        f.append((x==y)+(y==z)+(z==x)+x+y+z-3)
        code.append((0,-1,0,1)[x+y+z])
        rank.append((x^y)+z-1)
        ordinary.append(rank[-1]*scale+((x^z)+(y^z))*(scale//5000))
    s1,s2,c=(11,-9,2) if mixed else (6,4,-3)
    if reverse:
        s1,s2=s2,s1
        if mixed:
            s1,s2,c=-s1,-s2,-c
    unit=scale//(17 if mixed else 8)
    coefficients=[[s*unit*t for t in f] for s in (s1,s2)]+[ordinary]*3
    for table in coefficients:
        assert sum(t*(-1)**j.bit_count() for j,t in enumerate(table))==0
        for x,y in ((1,2),(1,4),(2,4)):
            assert table[0]+table[x+y]!=table[x]+table[y]
        assert all(table[i]!=table[i^b] for i in range(8) for b in (1,2,4))
    scores=[]
    target=[]
    for n in range(1<<15):
        states=[n>>(3*j)&7 for j in range(5)]
        x,y,*others=states
        weight=center+c*unit+sum(t[i] for t,i in zip(coefficients,states))
        scores.append(weight)
        if mixed:
            shift=-(y==7 and x!=7) if reverse else int(x==7 and y!=7)
            expected=code[x]-code[y]+shift
        else:
            expected=code[x]+code[y]+int((y if reverse else x)==7)
        target.append(expected+sum(rank[i] for i in others)==0)
    ordering=sorted((*order_interval(x,center),x) for x in set(scores))
    assert all(a[1]<b[0] for a,b in pairwise(ordering))
    index={v:i for i,(_,_,v) in enumerate(ordering)}
    values=[index[v] for v in scores]
    count=0
    for state,w in enumerate(values):
        actual=w>max(values[state^(1<<j)] for j in range(15))
        assert actual==target[state]
        count+=actual
    assert count==(7880 if mixed else 7392)
    return dict(mixed=mixed,reverse=reverse,states=len(scores),levels=len(ordering),peaks=count)


def run():
    return dict(window=window(),formulas=formulas(),
                tables=[five(a,b) for a,b in product((False,True),repeat=2)])


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    print(dumps(run(),indent=2))
