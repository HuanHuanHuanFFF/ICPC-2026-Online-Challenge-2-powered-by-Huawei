"""Read the native test directly and verify the two sign transfers on finite grids."""
from fractions import Fraction as F
from itertools import combinations_with_replacement,product
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json
import sys

HOME=Path(__file__).resolve().parent
sys.path.insert(0,str(HOME.parents[2]/"seam-amplitude"))
from audit import exp_minus,milli,show


def probe():
    one=two=0
    for u,v,w in product(range(-5,6),repeat=3):
        if u*v>=0 and (abs(w)<=abs(u) or not u):
            assert (u+w)*v>=0 or u*(v+w)>=0
            one+=1
    for (lo,hi),z,y in product(combinations_with_replacement(range(-5,6),2),
                              range(-7,8),range(-7,8)):
        if lo < -z < hi:
            continue
        if (2*z+lo+hi)*y<0:
            continue
        assert all((z+c)*y>=0 for c in range(lo,hi+1))
        two+=1
    return one,two


def physical():
    src=gzip.decompress((HOME/"counter.in.gz").read_bytes())
    words=iter(src.split())
    assert [int(next(words)) for _ in range(3)]==[500,1,10**15]
    jobs=[(milli(next(words),100000),*(int(next(words)) for _ in range(3))) for _ in range(500)]
    assert all(o==0 and p==q==1 for _,o,p,q in jobs)
    Q=sum(z for z,*_ in jobs)
    assert Q==49999350
    G,R=([[milli(next(words),high) for _ in range(500)] for _ in range(500)] for high in (100000,1000))
    assert all(G[i][i]==R[i][i]==0 for i in range(500))
    assert next(words)==b"0"
    windows=[(int(next(words))-1,int(next(words))-1) for _ in range(500)]
    assert windows==[(i//2*2,i//2*2+1) if i<8 else (i,i) for i in range(500)]
    assert next(words,None) is None
    exact={}
    rows={}
    for mask in range(16):
        a,b,x,y=[mask>>i&1 for i in range(4)]
        order=[i^(mask>>(i//2)&1) for i in range(500)]
        assert sorted(order)==list(range(500))
        C=g=r=0
        ctx=1
        for j,v in enumerate(order):
            assert windows[v][0]<=j<=windows[v][1]
            _,o,p,q=jobs[v]
            C+=ctx*p+o*q
            ctx+=o
            if j:
                g+=G[order[j-1]][v]
                r+=R[order[j-1]][v]
        assert (C,g,r)==(500,500*a-a*b+400*(x+y),5*a+4*(x+y))
        scale=F(100*(Q+g),Q+49900000)
        exact[mask]=tuple(scale*z for z in exp_minus(F(C,10**15)+F(r,500000)))
        rows[f"{a}{b}{x}{y}"]=dict(C=C,G_milli=g,R_milli=r,points17=show(exact[mask]))
    cut=exact[1]
    assert exact[12][0]>cut[1]
    assert all(exact[j][1]<cut[0] for j in range(16) if j>>2 in (1,2))
    support={j>>2 for j in range(16) if exact[j]==cut or exact[j][0]>cut[1]}
    assert support=={0,3}
    return dict(raw_sha256=sha256(src).hexdigest(),cut=show(cut),projected=["00","11"],records=rows)


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    result=physical()
    result["grid_counts"]=probe()
    raw=(json.dumps(result,indent=2)+"\n").encode()
    path=HOME/"counter.json"
    if args.create and not path.exists():
        with path.open("xb") as stream:
            stream.write(raw)
    assert path.read_bytes()==raw
    print(result["cut"],result["grid_counts"],sha256(raw).hexdigest())
