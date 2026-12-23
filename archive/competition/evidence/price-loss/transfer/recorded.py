"""Exact records of two individual scores at ten decimal places."""
from fractions import Fraction as F
from hashlib import sha256
import gzip
import json
from reserve import HERE,word
from reserve_check import check,logratio,R,D,N,P,price_factor
from five_check import native_bytes,Graph


def values(j,B,c0,E,alpha,tax,r):
    rows=[]
    for n in (r,0,P):
        c=c0+E*alpha*n+tax*(0<n<P)
        assert int(c)==c
        a,b=price_factor(int(c)*N+n*B,B*N)
        den=D*(5*j+P)
        def digit(x,bias):
            return (200*(5*j+n)*x*10**10+bias*den)//(2*den)
        assert all(digit(a,q)==digit(b,q) for q in (0,1))
        rows.append(tuple(digit(a,q) for q in (0,1)))
    return {"units":rows,"gap":[x-max(y,z) for x,y,z in zip(*rows)]}


def records():
    out={}
    for code in ("both","sharp"):
        raw=gzip.decompress((HERE/f"reserve-{code}.in.gz").read_bytes())
        g=Graph.parse(raw)
        low=g.judge(word(code,0)).C
        out[code]=values(58082,g.B,low,sum(g.O),9 if code=="both" else F(44,5),
                         1 if code=="both" else 4,208594)
    assert out["both"]["gap"][1]==out["sharp"]["gap"][0]==48274746863
    parent=gzip.decompress((HERE/"reserve-peak.in.gz").read_bytes())
    parent_g=Graph.parse(parent)
    for k in (0,80,100,120,140,160):
        E=446002-k
        l,h=logratio(58081)
        L=round(9*P*E/(l-R))
        assert L==round(9*P*E/(h-R))
        B=L+(300000 if not k else 0)
        low=6705030-9*k
        row={"B":B,"Z":E,**values(58081,B,low,E,9,1,208594)}
        out[str(k)]=row
        if k in (0,80):
            raw=parent.replace(b"500 1 999999142328178\n",f"500 1 {B}\n".encode(),1)
            raw=raw.replace(b"58.081 46004 1 1\n",f"58.081 {46004-k} 1 1\n".encode(),1)
            assert native_bytes(raw,word("peak",P))==(raw,(0,0))
            g=Graph.parse(raw)
            assert g.B==B and sum(g.O)==E and g.p==parent_g.p
            assert g.O[:492]+g.O[493:]==parent_g.O[:492]+parent_g.O[493:]
            for n in (0,4,208594,249499,249504,P-1,P):
                z=g.judge(word("peak",n))
                assert z.legal and (z.C,z.G,z.R)==(low+9*E*n+(0<n<P),100*n,n)
            row["sha"]=sha256(raw).hexdigest()
            row["all"]=check("peak",99799,58081,raw)
            assert row["all"]["M"]==99800 and not row["all"]["under_one_unit"]
    assert out["0"]["gap"][1]==out["80"]["gap"][0]==48275323318
    return out


if __name__=="__main__":
    print(json.dumps(records(),indent=2))
