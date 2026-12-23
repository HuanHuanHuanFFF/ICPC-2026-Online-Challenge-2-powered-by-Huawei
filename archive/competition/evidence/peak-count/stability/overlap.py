"""Exact intersections with every equality orientation, grouped by two counts."""
from collections import Counter
from fractions import Fraction as F
from itertools import product
from math import comb, sqrt
from native import Panel, mass


def counts(m,d):
    # Indices are the true W and the candidate equality H*. The common
    # strong/weak orientation convention is high on xor=1.
    s=m-d
    t=(m+d)//2
    strong,weak=[],[]
    for f in range(s+1):
        row=Counter()
        for a in range(s-f+1):
            for b in range(f+1):
                row[a+b,a+f-b]+=comb(s-f,a)*comb(f,b)*(1<<s)
        assert sum(row.values())==4**s
        strong.append(row)
    for g in range(d+1):
        row=Counter()
        for c in range(d-g+1):
            for e in range(g+1):
                for j in range(d-c-e+1):
                    row[c+e+2*j,c+g-e]+=comb(d-g,c)*comb(g,e)*comb(d-c-e,j)*(1<<(c+e))
        assert sum(row.values())==4**d
        weak.append(row)
    all_counts={}
    for f,st in enumerate(strong):
        for g,we in enumerate(weak):
            all_counts[f,g]=sum(x*st[t-a,m//2-b] for (a,b),x in we.items())
    return all_counts


def brute(m,d,table):
    panel=Panel(2*m,m,d,False)
    data={w:panel.read(w)[-1] for w in product((0,1),repeat=2*m)}
    peaks=[w for w,z in data.items() if all(z>data[w[:i]+(1-w[i],)+w[i+1:]]
                                           for i in range(2*m))]
    assert len(peaks)==2**(m-d)*comb(m+d,(m+d)//2)
    masks=[sum((w[2*j]^w[2*j+1])<<j for j in range(m)) for w in peaks]
    for flip in range(1<<m):
        f=(flip%(1<<(m-d))).bit_count()
        g=(flip>>(m-d)).bit_count()
        assert sum((x^flip).bit_count()==m//2 for x in masks)==table[f,g]
    selected=[sum(w[2*i]^w[2*i+1] for i in range(m-d))+sum(w[2*(m-d)::2])
              for w in peaks]
    var=F(sum(x*x for x in selected),len(peaks))-F(sum(selected),len(peaks))**2
    p=F((m+d)//2,m+d)
    assert var==p*(1-p)*m*d/(m+d-1)


def report(m,d):
    assert m%2==0
    table=counts(m,d)
    if m<=6:
        brute(m,d,table)
    maximum=(1<<m)*comb(m,m//2)
    achieved=(1<<(m-d))*comb(m+d,(m+d)//2)
    upper=mass(m-d)/mass(m)*sum(comb(d,j)*mass(j) for j in range(d+1))/(1<<d)
    best=max(table.values())
    assert best<=upper*maximum
    winners=[(f,g) for (f,g),hits in table.items() if hits==best]
    if d%2==0:
        assert set(winners)=={(0,d//2),(m-d,d//2)}
        h=d//2
        collision=F(sum(comb(h,j)**2*9**(h-j) for j in range(h+1)),16**h)
        bound=mass(m-d)/mass(m)*collision
        assert (1-F(8*h,9*(m-d+2)))*bound <= F(best,maximum) <= bound
    p=F((m+d)//2,m+d)
    var=p*(1-p)*m*d/(m+d-1)
    print(f"m={m} d={d} achieved/max={achieved/maximum:.10f} "
          f"overlap/max={best/maximum:.10f} bound={float(upper):.10f} "
          f"overlap/achieved={best/achieved:.10f} std={sqrt(var):.8f} "
          f"intersection={best} winners={winners}")


if __name__=="__main__":
    for m in [2,4,6]:
        for d in range(m+1):
            report(m,d)
    for d in [1,2,4,8,12,16,24,32]:
        report(124,d)
    report(20,9)
