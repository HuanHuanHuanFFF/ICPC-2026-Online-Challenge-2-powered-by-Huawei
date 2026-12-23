"""Physical task inputs, exact integer checks and decimal score replays."""
from decimal import Decimal as D,localcontext
from pathlib import Path
from hashlib import sha256
from sys import path
import gzip
import json

HERE=Path(__file__).resolve().parent
path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes
from family import good,weight


def fmt(milli):
    return f"{milli//1000}.{milli%1000:03d}"


def build(k,d,r,small):
    n,R=(16,100) if small else (500,3)
    assert not small or (k,d,r)==(8,2,6)
    U=R if small else 100*R
    Z=(d+1)*(k-1)
    q=(500_000 if small else 50_000_000)-U*Z-U*(k-r)//2-U//10
    assert U*(k-r)%2==0
    rows=[f"{n} 1 {n}"]
    for i in range(n):
        rows.append(fmt(max(0,min(100_000,q-i*100_000)))+" 0 1 1")
    for scale in (U,R):
        for i in range(n):
            row=["0"]*n
            j=i//2
            if j<k and (i%2==0)==(j<=d):
                tag=k-1 if j<=d else k+1 if j<=2*d else 1
                row[i^1]=fmt(scale*tag)
            rows.append(" ".join(row))
    rows.append("0")
    for i in range(n):
        rows.append(f"{i//2*2+1} {i//2*2+2}" if i<2*k else f"{i+1} {i+1}")
    return ("\n".join(rows)+"\n").encode("ascii")


def replay(k,d,r,small=False):
    data=build(k,d,r,small)
    n=16 if small else 500
    word=lambda mask:tuple(1+(i^((mask>>(i//2))&1)) for i in range(n))
    assert native_bytes(data,word(0))==(data,(0,0))
    g=Graph.parse(data)
    base=g.judge(word(0))
    end=g.judge(word((1<<k)-1))
    assert base==end and g.B==n==end.C
    gain,risk=(100,100) if small else (300,3)
    U=(d+1)*(k-1)
    assert base.G==gain*U and base.R==risk*U
    for i in range(1,n+1):
        for j in range(1,n+1):
            z=0
            if (i-1)//2==(j-1)//2<k and i!=j:
                layer=(i-1)//2
                if i<j and layer<=d:
                    z=k-1
                elif i>j and layer>d:
                    z=k+1 if layer<=2*d else 1
            assert g.G[i][j]==z*gain and g.R[i][j]==z*risk
    bad=[]
    for z in range(2*U+1):
        v=D(100)*(g.Q+gain*z)/(g.Q+100_000*(n-1))*(-1-D(z*risk)/500_000).exp()
        accept=0<=z-U<=k-r
        assert (v>=base.score)==accept==(round(v,10)>=round(base.score,10))
        if not accept:
            bad.append((v,z-U))
    maximum,where=max(bad)
    m=k-2*d-1
    if small:
        masks=list(range(1<<k))
    else:
        # Representative masks at each retained layer, both neighbors
        # in c, one-step shifts of q and p, and two endpoint masks.
        masks={0,(1<<k)-1}
        for j in range(d+1):
            for c in {0,m,max(0,min(m,k-r-2*j))}:
                for diff in (-1,0,1):
                    for q,p,t in ((j+diff,j,c),(j,j+diff,c),(j,j,c+diff)):
                        if 0<=q<=d+1 and 0<=p<=d and 0<=t<=m:
                            masks.add((1<<q)-1+(((1<<p)-1)<<(d+1))+(((1<<t)-1)<<(2*d+1)))
    for mask in masks:
        a=(1<<(d+1))-1
        b=((1<<d)-1)<<(d+1)
        q,p,c=[(mask&g0).bit_count() for g0 in (a,b,((1<<k)-1)^a^b)]
        z=U+weight(k,d,q,p,c)
        value=g.judge(word(mask))
        assert value.legal and value.C==n
        assert value.G==gain*z and value.R==risk*z
        assert (value.score>=base.score)==good(k,d,r,q,p,c)
    name=f"cohorts-{k}-{d}-{r}.in.gz"
    (HERE/name).write_bytes(gzip.compress(data,mtime=0))
    return dict(k=k,d=d,r=r,n=n,graph=name,input_sha256=sha256(data).hexdigest(),
                base=str(base.score),nearest_bad=str(maximum),bad_z=where,
                gap=str(base.score-maximum),possible_scalars=2*U+1,replays=len(masks))


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=60
        print(json.dumps([replay(8,2,6,True),replay(250,62,126),
                          replay(250,63,125),replay(250,63,126)],indent=2))
