"""Independent parser, raw native geometry, all nonzero edges, words and scores."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations, pairwise
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"structural-discovery/scripts"))
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
sys.path.insert(0,str(HERE.parents[1]))
from judge import Instance
from native_input import native_bytes
from given_routes import Graph
from enclosure import score, interval, difference, hi, lo

L,H,M=10118764,3408073460273,1171086248853
W,D,U=48401088,H-L,20164573
N,G0=55994284,1498912
CUT=F(H,62500*U)


def geometry(g,ws,old):
    from build import HOT,OLD,S,Y
    assert (g.n,g.L,g.B,g.Q)==(500,1,H,6094284)
    ids=list(range(1,501))
    lo,high,mid,bad=ws
    assert lo==ids
    assert bad[:485]==lo[:485]
    assert bad[485:]==[486+i for i in (1,3,2,4,5,6,8,7,9,10,11,12,14,13,0)]
    for x in ids:
        assert g.p[x]==(10000 if x<=487 else 1)-int(x in [1,2,3,141,487])
        assert g.q[x]==1
        assert g.O[x]==(0 if x<=486 else 49913 if x==487 else 49998 if x==488 else 50000)
        assert g.quality[x]==12188+int(x<=284)
    fixed={i for i in ids if g.windows[i][0]==g.windows[i][1]}
    assert fixed==set(range(15,486,2))
    free=[None]+[i for i in ids if i not in fixed]
    assert len(free)==265
    cold=free[1:237]
    tail=free[237:251]
    thermal=ids[-14:]
    at={x:i for i,x in enumerate(high,1)}
    for i in ids:
        assert g.windows[i]==(8 if i==487 else min(i,at[i]),max(i,at[i]))
    edges=set(pairwise(cold))|{(cold[-1],i) for i in tail}
    for group in [tail,thermal]:
        edges|={(x,y) for x,y in combinations(group,2) if at[x]<at[y]}
    assert set(g.edges)==edges and len(edges)==(340 if old else 344)
    assert all((x,486) in edges for x in tail[:-1])
    a=OLD if old else HOT
    assert high[:14]==[486+x for x in a]
    assert [high[i-1] for i in free[15:251]]==cold
    assert high[-14:]==[tail[i-1] for i in Y]
    assert [mid[free[i]-1] for i in (8,75,*S)]==[487,488]+[x for x in high[:14] if x>488]
    assert [x for x in mid if x<=486 and x not in fixed]==cold+high[-14:]
    where={x:i for i,x in enumerate(mid,1)}
    assert where[487]==8 and where[488]==136
    assert sum(where[x]<141 for x in thermal)==2
    assert sum(i-where[i] for i in thermal)==2343
    tags={(i,j):(g.G[i][j],g.R[i][j]) for i in ids for j in ids if g.G[i][j] or g.R[i][j]}
    count=len(tags)
    for i,j in pairwise(high):
        assert tags.pop((i,j))==(100000,1000)
    for i in (485,486):
        assert tags.pop((i,i+1))==(100000,0)
    for j in range(237,250):
        x=free[j]
        assert x-1 in fixed and tags.pop((x-1,x))==(99916+int(j<=240),0)
    assert tags.pop((7,487))==tags.pop((487,8))==(85000,650)
    def verify_mark(j,x,gain,risk):
        center=free[j]
        assert center-1 in fixed and center+1 in fixed
        incoming=tags.pop((center-1,x))
        outgoing=tags.pop((x,center+1))
        assert tuple(a+b for a,b in zip(incoming,outgoing,strict=True))==(gain,risk)
        assert mid[center-1]==x
    for j in range(14,74):
        verify_mark(j+1,free[j],23500,235)
    for j in range(74,183):
        verify_mark(j+2,free[j],23500,235)
    verify_mark(75,488,170000,1300)
    for j in S:
        verify_mark(j,mid[free[j]-1],159913+int(j==185),846-int(j==197))
    assert not tags
    return count


def replay(tag):
    raw=gzip.decompress((HERE/f"{tag}.in.gz").read_bytes())
    words=(HERE/f"{tag}.txt").read_bytes()
    ws=[list(map(int,r.split())) for r in words.splitlines()]
    with TemporaryDirectory(dir=HERE) as temp:
        path=Path(temp)/"witness.in"
        path.write_bytes(raw)
        judge=Instance(path)
    g=Graph.parse(raw)
    count=geometry(g,ws,tag=="initial")
    rows=[]
    bounds=[]
    for w,line in zip(ws,words.splitlines(),strict=True):
        assert native_bytes(raw,w)==(raw,(0,0))
        data=judge.judge(line)
        a=g.judge(w)
        assert a.legal and data["valid"]
        assert (a.C,a.G,a.R)==(data["cost"],data["quality_milli"]-g.Q,data["risk_milli"])
        assert a.C==sum(g.p)+sum(g.O[i]*(1+sum(g.p[j] for j in w[h+1:])) for h,i in enumerate(w))
        cost=W*(a.C-L)-(a.G-G0)*D
        risk=W*a.R-(a.G-G0)*499000
        delta=8*cost+U*risk
        slack83=8*500000*cost+3*H*risk
        z=score(g.Q+a.G,N,a.C,H,a.R)
        assert z[0]<=F(a.score)<=z[1]
        bounds.append(z)
        rows.append(dict(C=a.C,g=a.G,r=a.R,J_C=str(F(cost,D)),J_R=str(F(risk,499000)),
                         J_cut=str(F(delta,8*D+U*499000)),
                         J_83=str(F(slack83,8*500000*D+3*H*499000)),score=interval(z,36)))
    assert [(r['C'],r['g'],r['r']) for r in rows[:3]]==[
        (L,G0,0),(H,49900000,499000),(M,18130457,171466)]
    assert rows[2]["J_cut"]=="0" and F(rows[2]["J_C"])*D==-U
    assert F(rows[2]["J_R"])*499000==8
    assert (F(rows[3]["J_cut"])<0)==(tag=="initial")
    assert (F(rows[3]["J_83"])<0)==(tag=="initial")
    assert bounds[0][1]<bounds[1][0] and bounds[1][1]<bounds[2][0]
    assert CUT==F(3408073460273,1260285812500)
    t=F(D,H)+F(499,500)
    w=1/t-F(N-W,W)
    k=100*F(W,N)/t
    arg=-F(L,H)-t*(w+F(5000,W))
    others=(k*lo(arg),k*hi(arg))
    assert F("21.76")<others[0]<others[1]<F("21.772")<bounds[2][0]
    return dict(raw=sha256(raw).hexdigest(),words=sha256(words).hexdigest(),edges=len(g.edges),
                colored=count,readings=rows,others_if_5000=interval(others,25),
                gap=interval(difference(bounds[2],bounds[1]),36))


if __name__=="__main__":
    result={tag:replay(tag) for tag in ("initial","final")}
    text=json.dumps(result,indent=2)+"\n"
    dst=HERE/"readback.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
