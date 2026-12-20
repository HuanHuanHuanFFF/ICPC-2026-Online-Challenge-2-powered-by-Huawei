"""Closed nonnegative prices on the two exact physical optima."""
from fractions import Fraction as F
from hashlib import sha256
import argparse,gzip,json
from support import residual,D,P,H,L,Q,N,beta,nexp,show
from third_check import place,native_bytes,Graph,HERE

TARGET=HERE/"closed.in.gz"


def emit():
    src=gzip.decompress((HERE/"third-436000-12066282.in.gz").read_bytes())
    g=Graph.parse(src)
    words=place()
    kept=set()
    for p in words:
        kept.update(zip(p,p[1:]))
    lines=src.splitlines()
    rows=[line.split() for line in lines[1001:1501]]
    for i in range(1,501):
        for j in range(1,501):
            if i!=j and (i,j) not in kept:
                assert g.G[i][j]==g.R[i][j]==0
                rows[i-1][j-1]=b"1"
    return b"\n".join(lines[:1001]+[b" ".join(s) for s in rows]+lines[1501:])+b"\n"


def pure():
    two=Graph.parse(gzip.decompress((HERE/"pair.in.gz").read_bytes()))
    Lw,Hw,Mw,Uw=place()
    def zero(g):
        return {(i,j) for i in range(1,501) for j in range(1,501) if i!=j and g.R[i][j]==0}
    usual=set(zip(Lw,Lw[1:]))
    assert zero(two)==usual|{(12,15)}
    raw=gzip.decompress(TARGET.read_bytes())
    assert emit()==raw and native_bytes(raw,Lw)==(raw,(0,0))
    g=Graph.parse(raw)
    assert zero(g)==usual|{(14,16),(362,349),(349,364)}
    out=[]
    for q in (Lw,Hw,Mw,Uw):
        z=g.judge(q)
        assert z.legal
        out.append((z.C,z.G,z.R,str(z.score)))
    def f(j):
        return j if j<=15 else 2*j-15 if j<=250 else j+235
    high=100*nexp(1+beta)[0]
    results=[]
    for c in range(16,234):
        v=Lw.copy()
        for k in range(16,c):
            v[f(k)-1]=f(k+1)
        v[f(c)-1]=f(16)
        z=g.judge(v)
        assert z.legal and z.C==L
        top=100*F(z.G+Q,N)*nexp(F(z.C,H)+F(z.R,500000))[1]
        assert top<high
        results.append((top,c))
    return {"sha":sha256(raw).hexdigest(),"scores":out,"minimum_fee_words":len(results),
            "top_pure_fee":[[c,show(t,t)[1]] for t,c in sorted(results,reverse=True)[:4]]}


def structural():
    x=F("0.093846754175286497")
    y=F("0.796716762559873406")
    mincross=49913*9997
    # No pure-cost alternatives: every cold label occurs at or after
    # its L-position, so at most F+14 L-contacts are lost.
    assert (397562+3999)//4000==100
    assert y*P>397561
    xcut=F(466*mincross,D)
    assert xcut<x
    # For all 398-14<=F<=466, the feasible domain is a quadrilateral.
    # Bounding C only below by F*mincross is valid for every such word.
    for f in (384,466):
        uv=F((f+14)*1000,P)
        for r in (y,uv):
            assert residual(F(f*mincross,D),r)[1]<0
            assert residual(x,r)[1]<0
    return {"same_fee_min_closed":102,"only_three_min_crossing":467,
            "only_three_min_delta":467*mincross}


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    if args.create and not TARGET.exists():
        TARGET.write_bytes(gzip.compress(emit(),mtime=0))
    print(json.dumps({"physical":pure(),"structural":structural()},indent=2))
