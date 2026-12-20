"""Read back the native threshold graph without invoking its word constructor."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations,pairwise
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
from enclosure import score, interval, difference, lo, hi

B=3408089380295
EXPECTED=((10118810,1509863,0),(3408089380155,49900000,499000),
          (1171098549091,18137742,171467))
W=48390137
D=3408089380155-10118810
N=55981615
CUT=F(4771325132413,11950041400000)


def f(j):
    return j if j<=14 else 2*j-14 if j<=250 else j+236


def geometry(g,ws):
    from build import A,S,Z
    L,H,M=ws
    assert g.n==500 and g.B==B and g.Q==6081615 and g.L==1
    assert L==list(range(1,501))
    assert (A,Z,S)==((8,3,9,6,2,10,5,11,4,12,7,14,13,1),
                     (7,8,6,9,5,10,4,11,3,12,2,13,1,14),tuple(range(191,203)))
    fixed=set(range(15,486,2))
    assert H[:14]==[486+i for i in A]
    assert all(H[f(i+14)-1]==f(i) for i in range(1,237))
    assert H[-14:]==[f(236+i) for i in Z]
    assert [x for x in M if x<=486 and x not in fixed]==[f(i) for i in range(1,237)]+H[-14:]
    assert [M[f(j)-1] for j in (2,15,*S)]==[487,489]+[i for i in H[:14] if i>489]+[488]
    assert sum(i-M.index(i)-1 for i in range(487,501))==2343
    pos={i:H.index(i)+1 for i in L}
    for i in L:
        assert g.windows[i]==(2 if i==487 else min(i,pos[i]),max(i,pos[i]))
        assert (g.windows[i][0]==g.windows[i][1])==(i in fixed)
        assert g.q[i]==1 and g.quality[i]==12163+int(i<=115)
        assert g.p[i]==(10000 if i<=487 else 1)-int(i in (401,403,405))
        assert g.O[i]==(0 if i<=486 else {487:49917,488:49998,489:49999}.get(i,50000))
    edges=set(pairwise(f(j) for j in range(1,237)))
    edges.update((f(236),f(i)) for i in range(237,251))
    edges.update((f(i),f(j)) for i,j in combinations(range(237,251),2) if pos[f(i)]<pos[f(j)])
    edges.update((i,j) for i,j in combinations(range(487,501),2) if i!=488 and pos[i]<pos[j])
    assert set(g.edges)==edges and len(edges)==len(g.edges)==345
    assert all((f(i),486) in edges for i in range(237,250))
    highest=sorted(L,key=lambda i:F(g.O[i],g.p[i]),reverse=True)
    cap=sum(g.p)+sum(g.O[i]*(1+sum(g.p[j] for j in highest[h+1:])) for h,i in enumerate(highest))
    assert cap<B
    colors={(i,j):(g.G[i][j],g.R[i][j]) for i in L for j in L if g.G[i][j] or g.R[i][j]}
    assert len(colors)==893
    for e in pairwise(H):
        assert colors.pop(e)==(100000,1000)
    for j in range(237,250):
        assert colors.pop((f(j)-1,f(j)))==(100000,0)
    assert colors.pop((460,461))==(9863,0)
    assert colors.pop((485,486))==colors.pop((486,487))==(100000,0)
    assert colors.pop((1,487))==colors.pop((487,2))==(99000,985)
    def check(j,x,gain,risk):
        s=f(j)
        assert M[s-1]==x and s-1 in fixed and s+1 in fixed
        a,b=colors.pop((s-1,x)),colors.pop((x,s+1))
        assert (a[0]+b[0],a[1]+b[1])==(gain,risk)
    check(15,489,96000,950)
    for j in range(14,189):
        check(j+2,f(j),27300,275)
    for j in S:
        check(j,M[f(j)-1],180520+int(j<=192),951+int(j<=200))
    assert not colors
    return dict(max_cost=cap,edges=len(edges),nonzero=893)


def audit():
    raw=gzip.decompress((HERE/"left.in.gz").read_bytes())
    text=(HERE/"words.txt").read_bytes()
    routes=[list(map(int,line.split())) for line in text.splitlines()]
    with TemporaryDirectory(dir=HERE) as tmp:
        path=Path(tmp)/"frozen.in"
        path.write_bytes(raw)
        judge=Instance(path)
    g=Graph.parse(raw)
    geo=geometry(g,routes)
    rows=[]
    vals=[]
    for w,tup,line in zip(routes,EXPECTED,text.splitlines(),strict=True):
        assert native_bytes(raw,w)==(raw,(0,0))
        j=judge.judge(line)
        a=g.judge(w)
        assert j["valid"] and a.legal
        assert (a.C,a.G,a.R)==tup==(j["cost"],j["quality_milli"]-g.Q,j["risk_milli"])
        assert sum(g.p)+sum(g.O[x]*(1+sum(g.p[y] for y in w[i+1:])) for i,x in enumerate(w))==a.C
        z=score(g.Q+a.G,N,a.C,B,a.R)
        assert z[0]<F(a.score)<z[1]
        vals.append(z)
        c=W*(a.C-10118810)-(a.G-1509863)*D
        r=W*a.R-(a.G-1509863)*499000
        rows.append(dict(C=a.C,g=a.G,r=a.R,DJC=c,RJR=r,score=interval(z,40)))
    assert c==358501242 and r==-21
    assert CUT*c/B+F(r,500000)==0
    assert vals[1][0]>vals[0][1]
    t=F(D,B)+F(499,500)
    w=1/t-F(N-W,W)
    arg=-F(10118810,B)-t*(w+F(3400,W))
    others=100*W*lo(arg)/(N*t),100*W*hi(arg)/(N*t)
    assert F("21.76")<others[0]<others[1]<F("21.772")<vals[2][0]
    return dict(raw=sha256(raw).hexdigest(),words=sha256(text).hexdigest(),geometry=geo,
                readings=rows,cut=str(CUT),other_cap=interval(others,26),
                end_difference=interval(difference(vals[1],vals[0]),35),
                gap=interval(difference(vals[2],vals[1]),40))


if __name__=="__main__":
    text=json.dumps(audit(),indent=2)+"\n"
    dst=HERE/"readback.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
