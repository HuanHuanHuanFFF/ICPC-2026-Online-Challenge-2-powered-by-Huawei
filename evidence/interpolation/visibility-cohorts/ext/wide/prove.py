"""Exact threshold and full subpattern verification on one 40-task input."""
from pathlib import Path
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from math import comb,prod,factorial
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes

N=(1,3,3,13)
V=(0,3,3,0)
T=(1,0,0,13)
Y=(1,0,3,0)
gain=(5290,1770,1000,260)
price=(52893267,17697750,9999025,2599630)
budget=10**10
groups=[i for i,n in enumerate(N) for _ in range(n)]


def dots(v,w):
    return sum(x*y for x,y in zip(v,w))


def make():
    rows=[f"40 1 {budget}"]
    gain_edges={}
    for i,g in enumerate(groups):
        h,l=divmod(price[g],1500)
        pair=[(h+l,1499),(l,1500)]
        if not V[g]:
            pair.reverse()
        j=2*i+(not V[g])
        gain_edges[j]=(j^1,gain[g])
        for o,p in pair:
            q=max(0,min(100000,991710-100000*(len(rows)-1)))
            rows.append(f"{q//1000}.{q%1000:03d} {o} {p} 1")
    for j in range(40):
        row=["0"]*40
        if j in gain_edges:
            i,x=gain_edges[j]
            row[i]=f"{x//1000}.{x%1000:03d}"
        rows.append(" ".join(row))
    rows+=[" ".join(["0"]*40)]*40
    rows.append("0")
    rows.extend(f"{2*i+1} {2*i+2}" for i in range(20) for _ in range(2))
    return ("\n".join(rows)+"\n").encode("ascii")


def word(v):
    seen=[0]*4
    result=[]
    for i,g in enumerate(groups):
        val=int(seen[g]<v[g])
        seen[g]+=1
        pair=(2*i+1,2*i+2)
        result.extend(pair if val==bool(V[g]) else reversed(pair))
    return tuple(result)


def log_ratio(x,y):
    w=F(x-y,x+y)
    partial=2*sum(w**j/j for j in (1,3,5,7))
    tail=2*abs(w)**9/(9*(1-w*w))
    return partial-tail,partial+tail


def area(low,high):
    return product(*(range(x,y+1) for x,y in zip(low,high)))


def distance(a,b):
    return sum(abs(x-y) for x,y in zip(a,b))


def path(vertices,r,start,end):
    prev={start:None}
    visit=[start]
    for p in visit:
        if p==end:
            result=[]
            while p is not None:
                result.append(p)
                p=prev[p]
            return list(reversed(result))
        for x in vertices:
            if x not in prev and distance(x,p)<=r:
                prev[x]=p
                visit.append(x)
    return None


def main():
    data=make()
    (HERE/"twenty.in").write_bytes(data)
    assert native_bytes(data,word(V))==(data,(0,0))
    g=Graph.parse(data)
    start=g.judge(word(V))
    end=g.judge(word(T))
    assert end.score>start.score
    # Odd Taylor truncation of exp(-C/budget) is a lower bound.
    exponent=-F(start.C,budget)
    score_floor=F(100*(g.Q+start.G),g.Q+39*100000)*sum(
        exponent**i/factorial(i) for i in range(12))
    assert score_floor>F(1182,100)
    log_gap=F(1499,10**12)
    assert score_floor*(log_gap-log_gap**2/2)>F(177,10**10)
    points=list(area((0,0,0,0),N))
    high=set()
    angles=0
    closest=None
    for p in points:
        got=g.judge(word(p))
        assert got.legal
        assert got.G==dots(p,gain) and got.R==0
        assert got.C-start.C==dots(p,price)-dots(V,price)
        lo,hi=log_ratio(g.Q+got.G,g.Q+start.G)
        lo-=F(got.C-start.C,budget)
        hi-=F(got.C-start.C,budget)
        if p!=V:
            assert lo>0 or hi<0
            assert min(abs(lo),abs(hi))>log_gap
            candidate=(abs(got.score-start.score),p)
            closest=min(closest,candidate) if closest else candidate
        assert (got.score>=start.score)==(round(got.score,10)>=round(start.score,10))==(lo>=0)
        if lo>=0:
            high.add(p)
            angles+=prod(comb(n,x) for n,x in zip(N,p))
    # A second transcription of the intervals in proof.md.
    table={
        (0,1,3):(13,13), (0,2,2):(10,12), (0,2,3):(7,8),
        (0,3,0):(10,13), (0,3,1):(7,9), (0,3,2):(4,5), (0,3,3):(0,0),
        (1,0,0):(11,13), (1,0,1):(7,9), (1,0,2):(4,5), (1,0,3):(1,1),
        (1,1,0):(4,7), (1,1,1):(0,2), (1,2,0):(0,0),
    }
    assert high=={(*p,e) for p,(left,right) in table.items() for e in range(left,right+1)}
    assert angles==64342
    # A partial pattern fixes low[i] ones and N[i]-upper[i] zeros.
    # Its extension counts are exactly the integer box [low,upper].
    width={p:21 for p in points}
    pattern_count=0
    forbidden={}
    for low in points:
        for upper in area(low,N):
            pattern_count+=1
            if not any(p in high for p in area(low,upper)):
                size=20-distance(low,upper)
                forbidden.setdefault(size,(low,upper))
                for p in area(low,upper):
                    width[p]=min(width[p],size)
    assert high=={p for p in points if width[p]==21}
    assert min(forbidden)==4 and Y not in high and width[Y]==16
    views=[]
    for t in range(21):
        allowed=[p for p in points if width[p]>t]
        r=next(r for r in range(1,21) if path(allowed,r,T,V))
        views.append(r)
    assert views==[1]*4+[2]*4+[3]*2+[4]*6+[5]*5
    assert min(distance(p,V) for p in high if p!=V)==5
    candidate=[T,(0,3,0,12),(0,3,1,8),(0,3,2,4),V]
    assert all(p in high for p in candidate)
    dist= lambda seq:max(distance(x,y) for x,y in zip(seq,seq[1:]))
    assert dist(candidate)<=5
    shorter=path([p for p in points if width[p]>15],4,T,V)
    assert shorter==[T,(1,0,0,11),(1,0,1,8),(1,0,1,7),(1,0,2,4),(1,0,3,1),Y,V]
    assert all(p in high or p==Y for p in shorter) and dist(shorter)==4
    assert pattern_count==31500
    return dict(input_sha256=sha256(data).hexdigest(),counts=len(points),
                loaded=2**20,high_angular_count=angles,high_count=len(high),
                high=sorted(high),start_cost=start.C,end_cost=end.C,
                maximum_cost=g.judge(word(N)).C,budget=budget,
                start_score=str(start.score),end_score=str(end.score),
                minimum_difference=str(closest[0]),where=closest[1],
                patterns=pattern_count,missing4=forbidden[4],views=views,
                shortest_width_path=path(sorted(high),5,T,V),at15=shorter)


if __name__=="__main__":
    print(json.dumps(main(),indent=2))
