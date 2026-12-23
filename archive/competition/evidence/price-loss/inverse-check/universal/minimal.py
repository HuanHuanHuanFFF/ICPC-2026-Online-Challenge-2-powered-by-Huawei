"""Three prescribed menus force at least three ratios over the class of menus."""
from fractions import Fraction as F
from hashlib import sha256
from witness import three, OMEGA, Graph, native_bytes, HERE
from enclosure import score, interval, difference
import gzip
import json
import sys


def audit(raw, words, directions):
    g=Graph.parse(raw)
    bills=[]
    scores=[]
    for w in words:
        assert native_bytes(raw,w)==(raw,(0,0))
        a=g.judge(w)
        assert a.legal
        length,fee=g.L,0
        for x in w:
            fee+=length*g.p[x]+g.O[x]*g.q[x]
            length+=g.O[x]
        assert fee==a.C
        z=score(a.G+g.Q,g.Q+49900000,a.C,g.B,a.R)
        assert z[0]<=F(a.score)<=z[1]
        bills.append(a)
        scores.append(z)
    gap=difference(scores[-1],tuple(max(x[k] for x in scores[:-1]) for k in (0,1)))
    assert gap[0]>F("8.213927409252380212")
    out=[]
    L,M=bills[0],bills[-1]
    for j,side,cut in directions:
        H=bills[j]
        W,A=H.G-L.G,M.G-L.G
        assert 0<A<W
        cost=F((M.C-L.C)*W-A*(H.C-L.C),g.B)
        risk=F((M.R-L.R)*W-A*(H.R-L.R),500000)
        if side=="large":
            assert cost>0 and cut*cost+risk>0
        elif side=="small":
            assert cost<0 and cut*cost+risk>0
        else:
            assert side=="strict-small" and cost<0 and cut*cost+risk==0
        out.append(dict(high=j,weight=str(F(A,W)),cost=str(cost),risk=str(risk),
                        root=str(-risk/cost),side=side,cut=str(cut)))
    return dict(raw=sha256(raw).hexdigest(),B=g.B,Q=g.Q,
                cgr=[[a.C,a.G,a.R] for a in bills],
                gap=interval(gap,32),proof=out)

def loadpair(path):
    data=gzip.decompress(path.with_suffix(".in.gz").read_bytes())
    lines=path.with_suffix(".txt").read_text(encoding="ascii").splitlines()
    return data,[list(map(int,l.split())) for l in lines]


if __name__=="__main__":
    lt=audit(*loadpair(HERE/"three"),[(1,"strict-small",OMEGA)])
    data,ws=three("large")
    path=HERE/"large.txt"
    if "--record" in sys.argv:
        with path.open("xb") as f:
            f.write("".join(" ".join(map(str,w))+"\n" for w in ws).encode("ascii"))
    assert (data,ws)==loadpair(HERE/"large")
    cut=F(2,3)
    assert cut<F(3,2)<OMEGA
    gt=audit(data,ws,[(1,"large",cut)])
    both=audit(*loadpair(HERE.parent/"pencil-inputs/wide_0"),
               [(1,"small",cut),(2,"large",F(3,2))])
    text=json.dumps(dict(three=lt,large=gt,wide=both),indent=2)+"\n"
    dst=HERE/"minimal.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
