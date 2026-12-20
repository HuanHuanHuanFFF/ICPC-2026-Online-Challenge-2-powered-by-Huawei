"""Verify the raw matrices, four witnesses, all price boundaries and score enclosures."""
from pathlib import Path
from hashlib import sha256
from fractions import Fraction as F
from math import comb
from itertools import pairwise
import json
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path[:0]=[str(HERE.parents[1]/"given-routes"),str(HERE.parent/"inverse-check")]
from native_input import native_bytes
from given_routes import Graph,route_sha
from enclosure import score,interval,difference


def alternate(h,c,b,r,den):
    t=F(c,b)+F(r,500000)
    assert 0<t<2
    term=total=F(1)
    for i in range(1,61):
        term*=-t/i
        total+=term
    return tuple(v*F(100*h,den)for v in (total-term,total))


def audit(tag):
    raw=gzip.decompress((HERE/(tag+".in.gz")).read_bytes())
    extra=tag in "CDEF"
    words=HERE/("words500.txt"if extra else "words.txt")
    letters=[list(map(int,line.split()))for line in words.read_bytes().splitlines()]
    g=Graph.parse(raw)
    assert (g.n,g.L,g.Q)==(499+extra,1,0)
    den=100000*(g.n-1)
    assert g.windows[1:251]==tuple((a,a)for a in range(1,500,2))
    assert set(g.windows[251:500])=={(1,g.n)}
    if extra:
        assert g.windows[500]==(500,500) and g.O[500]==0 and g.p[500]==1
    assert set(g.edges)==set(pairwise(range(251,497)))|set(pairwise(range(497,500)))
    assert len(g.edges)==247 and len(letters)==4
    assert not any(g.O[1:497]) and all(g.O[497:500])
    assert g.p[1:500]==(1,)*250+(10000,)*246+(1,)*3
    assert set(g.q[1:])=={1}
    assert set(g.quality[1:])=={0}
    assert sum(g.O)==50000 and g.O[497]==(1 if extra else 800)
    # Test the possible two directed edges around each job physically.
    potential=set()
    constant=[]
    for j in range(4):
        total=[]
        for i in range(1,247):
            task=250+i
            s=i+j
            v=g.G[s][task]+g.G[task][s+1]
            r=g.R[s][task]+g.R[task][s+1]
            expected=v-j*(i==1)+j*(i==246)
            total.append((expected,r))
            potential.update(((s,task),(task,s+1)))
        assert len(set(total))==1
        constant.append(total[0])
    assert len(potential)==1968
    if extra:
        marks={(250,500)}
        for i in range(1,250):
            for x in (497,498,499):
                marks.update(((i,x),(x,i+1)))
        assert len(marks)==1495 and not (potential&marks)
        assert all(g.G[i][x]==100000 and not g.R[i][x]for i,x in marks)
        potential.update(marks)
    actual={(x,y)for x in range(1,g.n+1)for y in range(1,g.n+1)if g.G[x][y] or g.R[x][y]}
    assert actual==potential
    rows={}
    scores={}
    for j,(name,w) in enumerate(zip("LUMH",letters,strict=True)):
        assert native_bytes(raw,w)==(raw,(0,0))
        m=g.judge(w)
        assert m.legal and w[::2]==list(range(1,251))
        length=1
        amount=0
        hots=0
        for x in w:
            amount+=g.p[x]*length+g.O[x]*g.q[x]
            length+=g.O[x]
            if x>=497:
                hots+=1
            if 251<=x<=496:
                assert hots==j
        assert amount==m.C
        assert (m.G-700000*extra,m.R)==tuple(v*246 for v in constant[j])
        if j:
            assert m.C-rows["L"]["C"]==10001*246*sum(g.O[497:497+j])
        val=score(m.G,den,m.C,g.B,m.R)
        check=alternate(m.G,m.C,g.B,m.R,den)
        assert val[0]<=check[0]<=check[1]<=val[1]
        assert val[0]<=F(m.score)<=val[1]
        scores[name]=val
        rows[name]=dict(C=m.C,G=m.G,R=m.R,word_sha=route_sha(w),score=interval(val,36))
    l,u,m,h=(rows[i]for i in "LUMH")
    assert h["C"]<=g.B and (h["C"]<g.B)==(tag in "CEF")
    assert h["G"]>=u["G"]>=m["G"]>l["G"]>0
    assert h["G"]==u["G"] or u["G"]==m["G"]
    assert l["R"]==0 and 0<m["R"]<u["R"]
    assert l["C"]<u["C"]<m["C"]<h["C"]
    assert all(scores[i][1]<scores[j][0]for i,j in pairwise("LUHM"))
    norm=lambda z:F(z["C"],g.B)+F(z["R"],500000)
    tangent={k:m["G"]-z["G"]+m["G"]*(norm(z)-norm(m))for k,z in rows.items()}
    assert tangent["M"]==0 and all(tangent[k]>0 for k in "LUH")
    a,b,c=(F(q["C"]-l["C"],g.B)for q in (h,m,u))
    y,z,s=F(m["R"],500000),F(u["R"],500000),F(h["R"],500000)
    w=F(m["G"]-l["G"],h["G"]-l["G"])
    v=F(m["G"]-l["G"],u["G"]-l["G"])
    left=(y-w*s)/(w*a-b)
    right=(v*z-y)/(b-v*c)
    threshold=(v*z-w*s)/(w*a-v*c)
    test=F(4 if tag=="B"else 8,3)
    i,j={"D":(F(".846"),F("2.700")),"E":(F(".615"),F("1.27")),
         "F":(F("0.4"),F("1.215"))}.get(tag,(F(2,3),test))
    assert 0<w<1 and w<=v<=1 and v*c<b<w*a and w*s<y<v*z
    assert F(4771325132413,11950041400000)<i<left<1<threshold<right<j<=F(3408073460273,1260285812500)
    slacks={}
    for k,x in (("left",i),("right",j)):
        slacks[k]=b*x+y-min(w*(a*x+s),v*(c*x+z))
        assert slacks[k]>0
    transitions={}
    for target,omega in (("LHM",left),("LUM",right),("M",F(1))):
        step=F(m["G"]-l["G"],den)/min(w*(a*omega+s),v*(c*omega+z))
        lines={i:F(q["G"],den)-step*(omega*F(q["C"],g.B)+F(q["R"],500000))
               for i,q in rows.items()}
        assert set(target)=={i for i,v in lines.items()if v==max(lines.values())}
        transitions[target]=str(step)
    loss=difference(scores["M"],scores["H"])
    assert loss[0]>F(dict(A="11.65",B="8.339",C="12.144",D="8.215",E="8.224",F="8.215")[tag])
    if tag=="D":
        assert h["G"]>u["G"]==m["G"]
    return dict(input_sha=sha256(raw).hexdigest(),budget=g.B,outputs=g.O[497:500],
                number_of_legal_orders=comb(249,3),cold_states=constant,rows=rows,
                tangent={k:str(v)for k,v in tangent.items()},mix=str(w),
                roots=[str(left),str(right)],roots_interval=[interval((v,v),27)for v in (left,right)],
                high_switch=str(threshold),dual_slacks={k:str(v)for k,v in slacks.items()},
                tie_lambdas=transitions,both_sides=interval(loss,36),
                right_only=interval(difference(scores["M"],scores["H"if tag=="D"else "U"]),36))


def run(name,tags):
    result={k:audit(k)for k in tags}
    body=(json.dumps(result,sort_keys=True,indent=2)+"\n").encode("ascii")
    path=HERE/name
    if "--record" in sys.argv and not path.exists():
        with path.open("xb")as f:
            f.write(body)
    assert body==path.read_bytes()
    print(sha256(body).hexdigest())
    for k,row in result.items():
        print(k,row["roots_interval"],row["both_sides"])


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification enabled")
    run("certificate.json","AB")
    run("certificate500.json","C")
    run("middle.json","DE")
    run("refined.json","F")
