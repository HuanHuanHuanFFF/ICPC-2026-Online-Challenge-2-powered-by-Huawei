"""Recount the fixed attainment box from signed coefficients, without the first counter."""
from collections import Counter,defaultdict
from decimal import Decimal as D,localcontext
from fractions import Fraction as F
from pathlib import Path
from itertools import pairwise
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"receipt-audit"))
from observed import Instance


def read(filename):
    return json.loads((HERE/filename).read_bytes())


def check(value,pair):
    assert D(pair[0])<=value<=D(pair[1])


def add(poly,steps):
    nxt=Counter()
    for delta in steps:
        for n,count in poly.items():
            nxt[n+delta]+=count
    return nxt


def run():
    original=HERE.parent/"chords/rigidity/attain.in.gz"
    sys.path.insert(0,str(original.parent))
    from planes import run as original_planes
    table=original_planes()
    assert table==json.loads((original.parent/"planes.json").read_bytes())
    assert sum(group["rows"]for group in table.values())==317705
    paths=[original,HERE/"expose.in.gz",HERE/"floor.in.gz"]
    material=[gzip.decompress(f.read_bytes())for f in paths]
    g,p,q=[Instance(raw)for raw in material]
    doc=read("attain-check.json")
    for a in material[1:]:
        assert all(x==y for i,(x,y)in enumerate(zip(a.splitlines(),material[0].splitlines(),strict=True))
                   if not 501<=i<=1000)
    lines=(HERE.parent/"inverse-check/universal/four.txt").read_bytes().splitlines()
    orders=[tuple(map(int,line.split()))for line in lines]
    assert len(orders)==4
    L,H,M,U=[tuple(pairwise(word))for word in orders]
    edges=[set(x)for x in (L,H,M,U)]
    def read_graph(problem):
        words=[problem.check(order)for order in orders]
        costs,quality,risk=zip(*(v[1]for v in words))
        return list(quality),list(costs),list(risk),[v[0]for v in words]
    h,c,r,points=read_graph(g)
    h1,c1,r1,s1=read_graph(p)
    h2,c2,r2,s2=read_graph(q)
    assert c==c1==c2 and r==r1==r2
    assert h1==[h[0]-1,*h[1:]]
    assert s1[2]==points[2]
    check(points[2]-points[1],doc["old_gap"])
    check(s2[2]-s2[0],doc["lower"]["versus_L"])
    amount=g.B
    D0=c[1]-c[0]
    A=c[2]-c[0]
    alpha=F(A,D0)
    risk_ratio=F(r[2],r[1])
    W=h[1]-h[0]
    assert risk_ratio*W-(h[2]-h[0])==F(8,499000)
    # Directly compare the risk and cost interpolation thresholds for
    # every integral displacement of the two main endpoint gains.
    for k in range(-998,999):
        floor=A*k//D0
        risk_threshold=risk_ratio*(W+k)-(h[2]-h[0])
        assert floor<risk_threshold<floor+1
        for j in (-998,998):
            price=(h[3]-h[0]+j)/F(r[3])
            threshold=alpha*(W+k-price*r[1])+price*r[2]-(h[2]-h[0])
            assert floor<threshold<floor+1
    # For the newly exposed witness use the equal H,M price at ratio 1
    # and at the U,H,M triple tie, independent of the L,H,U price.
    last=F(doc["one_cell"]["last_supported"])
    for x in (F(1),last,last+F(1,10**9)):
        v=[x*F(z,amount)+F(r[j],500000)for j,z in enumerate(c)]
        price=F(h1[1]-h1[2],v[1]-v[2])
        assert price>0
        status=[a-price*b for a,b in zip(h1,v)]
        assert status[0]<status[1]==status[2]
        assert (status[2]>status[3])==(x<last)
        assert (status[2]==status[3])==(x==last)
    # Independent decimal re-read of the two extrema and the continuous cap.
    t=D(D0)/g.B+D(r[1])/500000
    cap=D(100)*W/(D(g.Q+49900000)*t)*(-D(c[0])/g.B-1+t*(h[0]-501)/W).exp()
    check(cap,doc["outside_upper"])
    check(points[2]*(h[2]-499)/h[2],doc["worst_top"])
    rates=[v/a for v,a in zip(points,h)]
    polynomials=defaultdict(lambda:Counter({0:1}))
    per_row=defaultdict(lambda:Counter({0:1}))
    unused=Counter()
    events=[]
    delta_low=D(0)
    delta_high=D(0)
    free=1
    original_total=1
    count_changes=0
    for pos,price in enumerate(g.G):
        x,y=divmod(pos,500)
        if x==y:
            assert not price and price==p.G[pos]==q.G[pos]
            continue
        step=tuple(v for v in (-1,0,1)if 0<=price+v<=100000)
        assert p.G[pos]-price==-(x==16 and y==17)
        a=(x+1,y+1)
        j,k,m,u=[int(a in e)for e in edges]
        w=D0*m-A*k-(D0-A)*j
        if not w:
            unused[len(step)]+=1
            continue
        original_total*=len(step)
        key=j+2*k+4*m
        per_row[key]=add(per_row[key],step)
        norm=abs(w)
        polynomials[norm]=add(polynomials[norm],[v*w//norm for v in step])
        for v in step:
            if w*v>0:
                events.append([*a,price,v,key+8*u])
        low_cost=m*rates[2]-j*rates[0]
        high_cost=m*rates[2]-k*rates[1]
        step_cost=[v*low_cost for v in step]
        delta_low+=min(step_cost)
        delta_high+=min(v*high_cost for v in step)
        assert (q.G[pos]-price)*low_cost==min(step_cost) and q.G[pos]-price in step
        free*=step_cost.count(min(step_cost))
        count_changes+=q.G[pos]!=price
    assert sum(a!=b for a,b in zip(q.G,g.G))==count_changes==doc["lower"]["number_of_edits"]
    assert unused[2]==247703 and unused[3]==434
    assert events==read("unit-switches.json")
    check(points[2]-points[0]+delta_low,doc["lower"]["versus_L"])
    check(points[2]-points[1]+delta_high,doc["lower"]["versus_H"])
    # Condition instead on X,Z. Sum Y by upper counts, accounting for strictness.
    assert polynomials.keys()=={A,D0,D0-A}
    Y=polynomials[A]
    suffix=[0]*(max(Y)+2)
    assert min(Y)==0
    for i in range(max(Y),-1,-1):
        suffix[i]=suffix[i+1]+Y[i]
    visible=0
    for x,n in polynomials[D0-A].items():
        for z,q0 in polynomials[D0].items():
            cutoff=(-(D0-A)*x-D0*z)//A
            first=max(0,min(max(Y)+1,cutoff+1))
            visible+=n*q0*suffix[first]
    assert per_row[2][0]==per_row[6][0]==1 and max(per_row[2])==max(per_row[6])==0
    exact=sum(per_row[1][-k]*per_row[4][-k]*count for k,count in per_row[5].items())
    stats=doc["combinations"]
    assert (visible,exact,free,original_total)==tuple(stats[k]for k in ("exposed","peak","floor","active"))
    check(D(visible)/original_total,stats["exposed_probability"])
    check(D(exact)/original_total,stats["peak_probability"])
    print("Independently verified",len(events),"one-cell switches and three exact box counts")


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification enabled")
    with localcontext()as ctx:
        ctx.prec=85
        run()
