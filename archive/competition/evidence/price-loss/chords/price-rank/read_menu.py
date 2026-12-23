"""Check the fixed native reading of every menu row, the exposed plane and three exact sums."""
from fractions import Fraction as F
import gzip
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import sys

from menu import HERE,build,LOW
from lattice import L,H,D,W,N,NU,C,M,A,pressure,alpha,POINTS,RATIO,nexp,show
sys.path.insert(0,str(HERE.parent))
from check import Instance


def read(initial,path):
    name="seven" if initial else "nine"
    raw=gzip.decompress((HERE/(name+".in.gz")).read_bytes())
    rebuilt,words=build(initial)
    assert raw==rebuilt
    path.write_bytes(raw)
    doc=Instance(path)
    assert (doc.n,doc.L,doc.B,doc.Q)==(500,1,H,6094284)
    assert not doc.edges and len(doc.windows)==500 and set(doc.windows)=={(1,500)}
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=t<=10000
               for q,o,p,t in doc.items)
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(doc.S,doc.R,strict=True))
    assert not any(doc.S[501*i] or doc.R[501*i] for i in range(500))
    target={"L":(0,0),"H":(0,0),"M":(1,0),"L2":(0,16),"P":(5,-1),"Z":(27,7),
            "A":(66,-31),"T":(209,-100)}
    triples={}
    scores={}
    entries={}
    for label,word in words.items():
        encoded=" ".join(map(str,word)).encode("ascii")
        judged=doc.judge(encoded)
        assert judged["valid"] and sorted(word)==list(range(1,501))
        fee=suffix=0
        for x in reversed(word):
            _,o,p,q=doc.items[x-1]
            fee+=p+o*(suffix+q)
            suffix+=p
        g=sum(doc.S[500*(u-1)+v-1] for u,v in zip(word,word[1:]))
        r=sum(doc.R[500*(u-1)+v-1] for u,v in zip(word,word[1:]))
        assert (fee,g+doc.Q,r)==(judged["cost"],judged["quality_milli"],judged["risk_milli"])
        k,rem=divmod(W*r-NU*(g-LOW),8)
        assert rem==0
        n,rem=divmod(r-k*M,62375)
        assert rem==0
        j=8*(fee-L-k*C)-n*D
        assert 17*k+5*j==40*(fee-L)+188739707*r-4762365*(g-LOW)
        if label!="U":
            assert (k,j)==target[label]
        triples[label]=(fee,g,r)
        scores[label]=tuple(100*F(g+doc.Q,N)*v for v in nexp(F(fee,H)+F(r,500000)))
        entries[label]={"word_sha":sha256(encoded+b"\n").hexdigest(),"triple":triples[label],
                        "k_j":[k,j],"loss":17*k+5*j,"score":show(*scores[label],n=35)}
    assert triples["L"]==(L,LOW,0) and triples["H"]==(H,LOW+W,NU)
    assert triples["M"]==(L+C,LOW+A,M)
    assert triples["L2"]==(L+2,LOW,0)
    assert max(s[1] for key,s in scores.items() if key!="M")<scores["M"][0]
    assert min(scores["H"])>max(scores["L"][1],scores["U"][1])
    cu,gu,ru=triples["U"]
    au,bu,wu=F(cu-L,D),F(ru,NU),F(gu-LOW,W)
    price=(bu-wu)/(bu-au)
    assert 0<price<1
    for label,(c,g,r) in triples.items():
        a,b,w=F(c-L,D),F(r,NU),F(g-LOW,W)
        surplus=price*a+(1-price)*b-w
        if label in ("L","H","U"):
            assert not surplus
        elif label!="L2":
            side=(b-a)/(bu-au)
            high=b-side*bu
            assert surplus>0 and min(side,high,1-side-high)>=0
        entries[label]["support_margin"]=str(surplus*W)
    for i in range(3):
        assert 62*triples["M"][i]==sum(n*triples[label][i] for n,label in
                                        [(37,"L"),(17,"H"),(7,"P"),(1,"Z")])
        assert 80*triples["M"][i]==sum(n*triples[label][i] for n,label in
                                        [(45,"L"),(18,"H"),(16,"P"),(1,"L2")])
    assert 2*triples["M"][0]<H
    for t in ([RATIO] if initial else POINTS):
        u=alpha(t)
        def cost(label):
            c,g,r=triples[label]
            return 8*(u*(c-L)+(1-u)*D*F(r,NU)-D*F(g-LOW,W))/u
        assert cost("M")==t and cost("H")==cost("L")==0
        assert min(cost(s) for s in words if s not in ("M","L","H"))==min(209*t-100,66*t-31,5*t-1,16)
    gap=show(scores["M"][0]-scores["H"][1],scores["M"][1]-scores["H"][0],n=35)
    return {"raw_sha":sha256(raw).hexdigest(),"gap":gap,
            "common_price":str(price),"common_t":str(pressure(price)), "rows":entries}


def run():
    with TemporaryDirectory(dir=HERE,prefix="read-") as folder:
        table=[read(initial,Path(folder)/"input") for initial in [False,True]]
    assert table[0]["gap"]==table[1]["gap"]
    return {"final":table[0],"earlier":table[1]}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
