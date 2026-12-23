"""Independent replay of explicit legal witnesses at the native score."""
from decimal import Decimal as D, localcontext
from hashlib import sha256
from math import comb
from pathlib import Path
from sys import path
import gzip
import json

HERE=Path(__file__).resolve().parent
path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def parameters(k,d,r):
    m=k-1
    assert 2<=k<=250 and 1<=d<=k and 1<=r<=max(1,k-2*d+2)
    c1=d-1
    c0=max(c1,k-d+1-r)
    L=m-c1
    assert 0<=c1<=c0<=m
    assert r==1+max(0,L-c0)
    if r>1:
        assert c0+2==k-r-d+3
    return m,c0,L


def fmt(t):
    return f"{t//1000}.{t%1000:03d}"


def build(k,d,r):
    m,c,L=parameters(k,d,r)
    lines=["500 1 500"]+["100 0 1 1"]*498
    lines.extend([fmt(99980-200*L-100*c)+" 0 1 1"]*2)
    for unit in (400,4):
        for i in range(500):
            a=["0"]*500
            if i<2*m and i%2:
                a[i-1]=fmt(unit)
            if i==2*m:
                a[i+1]=fmt(L*unit)
            lines.append(" ".join(a))
    lines.append("0")
    for i in range(500):
        lines.append(f"{(i//2)*2+1} {(i//2)*2+2}" if i<2*k else f"{i+1} {i+1}")
    return ("\n".join(lines)+"\n").encode("ascii")


def word(mask):
    return tuple(1+(i^((mask>>(i//2))&1)) for i in range(500))


def all_prices():
    # All parameters reduce to L,c. For any fixed L,c the maximal possible
    # m is min(249,L+c), and the ten-digit comparisons depend on z alone.
    factors=[(-1-D(i)*D(".000008")).exp() for i in range(499)]
    least=None
    for L in range(250):
        for c in range(250):
            Q=D(50000)-D(".4")*L-D(".2")*c-D(".04")
            def score(z):
                return 100*(Q+D(".4")*(L+z))*factors[L+z]/(Q+49900)
            assert score(0)<=score(c)
            if not L:
                continue
            # The two closest forbidden integers. The right one may lie
            # outside the realizable interval [-L,min(249,c+L)].
            near=[-1]
            if c<249:
                near.append(c+1)
            for z in near:
                diff=score(0)-score(z)
                assert diff>D("2.5e-10") and round(score(0),10)>round(score(z),10)
                candidate=(diff,L,c,z)
                if least is None or candidate<least:
                    least=candidate
    return [str(least[0]),*least[1:]]


def native(k,d,r):
    m,c,L=parameters(k,d,r)
    data=build(k,d,r)
    assert native_bytes(data,word(0))==(data,(0,0))
    graph=Graph.parse(data)
    base=graph.judge(word(0))
    end=graph.judge(word((1<<k)-1))
    assert base.score<=end.score
    lows=[]
    goods=[]
    for y in (0,1):
        for x in range(m+1):
            mask=(1<<x)-1+(y<<m)
            value=graph.judge(word(mask))
            got=value.score>=base.score
            z=x-L*y
            assert got==(0<=z<=c)==(round(value.score,10)>=round(base.score,10))
            assert value.legal and value.C==500
            assert graph.Q+value.G==50000000+400*z-200*c-40
            assert value.R==4*(L+z)
            if got:
                goods.append(comb(m,x))
            else:
                lows.append((value.score,x,y))
    row=dict(k=k,d=d,r=r,c0=c,L=L,readings=2*k,admitted=sum(goods),
             base=str(base.score),end=str(end.score),sha256=sha256(data).hexdigest())
    if lows:
        worst,x,y=max(lows)
        assert base.score-worst>D("2.5e-10")
        row.update(best_rejected=str(worst),position=[x,y])
    if k==250 and d==63:
        (HERE/f"radius-{r}.in.gz").write_bytes(gzip.compress(data,mtime=0))
    return row


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=60
        count=0
        for k in range(2,251):
            for d in range(1,k+1):
                for r in range(1,max(1,k-2*d+2)+1):
                    parameters(k,d,r)
                    count+=1
        cases=[(2,1,2),(7,3,3),(250,1,250),(250,63,125),(250,63,126),
               (250,125,2),(250,126,1),(250,249,1),(250,250,1)]
        print(json.dumps(dict(triples=count, nearest=all_prices(),
                              rows=[native(*p) for p in cases]),
                         indent=2))
