"""Fixed price certificates on the specified bottom-fee thermal words."""
from patterns import HERE,assign,PATTERNS,HIGH
import gzip
from hashlib import sha256
from fractions import Fraction as F
import json
from extreme_check import terms,Graph,native_bytes,finite_prefix_check,route_sha
from support import H,L,W,P,alpha,D,N,G0,nexp
from menus import range_at

FOUR=(3,7,11,5,9,13,4,2,14,6,10,8,12,1)
FEE=233603778873
G=15177449
R=480793


def native(j,order,rows):
    f=assign(j,tuple(order))
    words=f.labels()
    win,arcs=f.rails()
    a,b,c,d=f.masks()
    sig={(u,v):(g,r)for u,v,g,r in rows}
    assert not b&sig.keys() and set(sig)==(a|c|d)-b
    sig.update(dict.fromkeys(b,(100000,1000)))
    assert (19,487) in d-a-b-c
    g,r=sig[19,487]
    sig[19,487]=(g-11,r)
    def fmt(a):
        return f"{a//1000}.{a%1000:03d}"
    out=[f"500 1 {H}"]
    for i in range(1,501):
        p,o=f.at(i)
        out.append(f"{fmt(12188+(i<=284))} {o} {p} 1")
    for k in range(2):
        for i in range(1,501):
            out.append(" ".join(fmt(0 if i==v else sig.get((i,v),(0,1000))[k])for v in range(1,501)))
    out.append(str(len(arcs)))
    out.extend(f"{a} {b}"for a,b in arcs+win[1:])
    return ("\n".join(out)+"\n").encode("ascii"),words


def verify(j,source):
    order,rows=source
    raw,words=native(j,order,rows)
    assert native_bytes(raw,words[0])==(raw,(0,0))
    graph=Graph.parse(raw)
    assert (graph.n,graph.L,graph.B,graph.Q)==(500,1,H,N-49900000)
    assert all((graph.R[u][v]==0)==(v in (u,u+1))for u in words[0]for v in words[0])
    for row,goal in zip(words,[(L,G0,0),(H,49900000,P),(1171086248851,18130457,171466),(FEE,G,R)],strict=True):
        t=graph.judge(row)
        assert t.legal and (t.C,t.G,t.R)==goal
    rays=terms(FEE,G,R)
    assert all(F(z[4])>0 for z in rays)
    assert range_at(FEE-L,R)==(15177449,15177464)
    assert graph.G[19][487]+15<=100000
    assert all(F(z[4])>0 for z in terms(FEE,G+15,R))
    check=finite_prefix_check(graph,words,rays,900)
    assert check["max_fee_before_budget"]==H
    return {"pattern":PATTERNS[j],"sha":sha256(raw).hexdigest(),
            "word_sha":[route_sha(w)for w in words],"check":check}


def numerical():
    assert 22*W<FEE-L
    assert W*(1-alpha)>F("23.2")*P
    assert F("23.2")*(480793-472000)>200000
    assert 15*(1+1/(F(R,P)-F(FEE-L,D)))<32
    assert [i for i,p in enumerate(PATTERNS)if p[:2]==(3,4)]==list(range(5))
    assert {p[:2]for p in PATTERNS[5:]}=={(3,5),(4,3)}
    v=F(1,1)/(F(D,H)+F(499,500))-F(N-W,W)
    t=F(D,H)+F(499,500)
    bound=F(100*W,N)/t*nexp(F(L,H)+t*(v+F(500,W)))[1]
    assert bound<F("21.7745")
    return True


if __name__=="__main__":
    numerical()
    data=json.loads(gzip.decompress((HERE/"signals.json.gz").read_bytes()))
    assert set(map(int,data))==set(range(5,21))
    report={}
    for k,source in data.items():
        report[k]=verify(int(k),source)
    print(json.dumps(report,indent=2))
