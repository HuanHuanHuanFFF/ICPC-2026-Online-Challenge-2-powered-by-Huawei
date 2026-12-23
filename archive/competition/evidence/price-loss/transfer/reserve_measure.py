"""Direct physical scoring for the three preset receiver lists."""
from reserve import HERE,word,risks
from five_check import Graph,native_bytes
from hashlib import sha256
import json
import gzip


def judge(code):
    raw=gzip.decompress((HERE/f"reserve-{code}.in.gz").read_bytes())
    assert native_bytes(raw,word(code,499000))==(raw,(0,0))
    g=Graph.parse(raw)
    wide=code=="wide"
    p=95 if wide else 88 if code=="sharp" else 90
    assert g.n==500 and g.L==1 and not g.edges and set(g.windows[1:])=={(1,500)}
    assert set(g.quality[1:])=={dict(peak=58081,both=58082,sharp=58082,wide=15657)[code]}
    base=g.judge(word(code,0)).C
    assert base==dict(peak=6705030,both=6683223,sharp=6678782,wide=9990437)[code]
    digest=sha256()
    last=-1
    expected=[0,*range(2,249755,2),499000] if wide else [0,*range(4,499000,5),499000]
    assert expected==list(risks(code))
    for r in expected:
        w=word(code,r)
        z=g.judge(w)
        assert z.legal and z.C>last and (z.G,z.R)==(100*r,r)
        assert (z.C-base-(4 if code=="sharp" else 1)*(0<r<499000))*10==sum(g.O)*p*r
        last=z.C
        digest.update((" ".join(map(str,w))+"\n").encode())
    illicit=list(word(code,0))
    illicit[400],illicit[401]=illicit[401],illicit[400]
    z=g.judge(illicit)
    assert z.legal and (z.C,z.G,z.R)==(base,100000,1000)
    return {"sha":sha256(raw).hexdigest(),"words_sha":digest.hexdigest(),"count":len(expected),
            "C0":base,"C1":last,"B":g.B,"slack":g.B-last,"Z":sum(g.O),"outside":[z.C,z.G,z.R]}


if __name__=="__main__":
    print(json.dumps({x:judge(x) for x in ("peak","both","wide","sharp")},indent=2))
