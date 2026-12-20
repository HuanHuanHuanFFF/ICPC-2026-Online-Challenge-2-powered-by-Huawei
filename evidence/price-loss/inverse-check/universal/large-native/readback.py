"""Independent full input validation and rational price and score calculations."""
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
from enclosure import score, interval, difference, hi, lo


EXPECTED=((10118692,1509863,0),(3408048520286,49900000,499000),
          (1171084508692,18137742,171467))
B=3408048520423
N=55981615
C0=10118692
W,D=48390137,3408048520286-C0
THRESH=F(71569018928883,116495437000000)


def f(i):
    return i if i<=14 else (2*i-14 if i<=250 else i+236)


def audit(g,words,initial):
    from build import A,Z,S
    L,H,M,T=words
    assert (g.n,g.B,g.L,g.Q)==(500,B,1,6081615)
    assert L==list(range(1,501))
    assert H[:14]==[486+j for j in A]
    assert [H[f(j)-1] for j in range(15,251)]==[f(i) for i in range(1,237)]
    assert H[-14:]==[f(j+236) for j in Z]
    assert all(H[x-1]==x for x in range(15,486,2))
    assert [M[f(j)-1] for j in (23,128,*S)]==[487,488]+[x for x in H[:14] if x>488]
    movable=[f(i) for i in range(1,265)]
    for w in (M,T):
        assert [w[j-1] for j in movable if w[j-1]<=486]==[f(i) for i in range(1,237)]+H[-14:]
    assert [T[f(i)-1] for i in range(1,14)]==H[:13] and T[f(23)-1]==487
    assert sum(x-1-M.index(x) for x in range(487,501))==2343
    for i in L:
        assert (g.quality[i],g.O[i],g.p[i],g.q[i])==(
            12163+(i<=115),0 if i<=486 else {487:49907,488:49999}.get(i,50000),
            9999 if i<=4 else 10000 if i<=486 else 9998 if i==487 else 1,1)
        assert g.windows[i]==tuple(sorted((i,H.index(i)+1)))
    edges=set(pairwise(movable[:236]))|{(f(236),f(j)) for j in range(237,251)}
    for seq in (L[-14:],movable[236:250]):
        edges.update((x,y) for x,y in combinations(seq,2) if H.index(x)<H.index(y))
    assert set(g.edges)==edges and len(edges)==len(g.edges)==346
    assert all((i,486) in edges for i in movable[236:249])
    assert all((x,y) in edges for x,y in combinations(range(494,501),2))
    # At most five additional units by moving 488 past the five larger outputs.
    rev=sorted(L,key=lambda i:F(g.O[i],g.p[i]),reverse=True)
    peak=sum(g.p)+sum(g.O[x]*(1+sum(g.p[j] for j in rev[k+1:])) for k,x in enumerate(rev))
    assert peak==C0+D+5 and peak<B
    tags={(i,j):(g.G[i][j],g.R[i][j]) for i in L for j in L if g.G[i][j] or g.R[i][j]}
    count=len(tags)
    assert count==499+16+2*(14+155)
    for x,y in pairwise(H):
        assert tags.pop((x,y))==(100000,1000)
    for j in range(237,250):
        assert tags.pop((f(j)-1,f(j)))==(100000,0)
    assert tags.pop((460,461))==(9863,0)
    assert tags.pop((485,486))==tags.pop((486,487))==(100000,0)
    def mark(j,x,s,r):
        assert M[f(j)-1]==x
        i=f(j)
        assert g.windows[i-1]==(i-1,i-1) and g.windows[i+1]==(i+1,i+1)
        a,b=tags.pop((i-1,x)),tags.pop((x,i+1))
        assert (a[0]+b[0],a[1]+b[1])==(s,r)
    mark(23,487,170000 if initial else 160000,1100)
    mark(128,488,170000 if initial else 180000,1100)
    for j in range(23,127):
        mark(j+1,f(j),19400,197)
    for j in range(127,178):
        mark(j+2,f(j),19400,197)
    for n,j in enumerate(S):
        mark(j,M[f(j)-1],157561+int(n<10),811)
    assert not tags
    return dict(peak_cost=peak,nonzero_entries=count,edges=len(edges))


def case(raw,initial):
    data=(HERE/"words.txt").read_bytes()
    g=Graph.parse(raw)
    words=[list(map(int,row.split())) for row in data.splitlines()]
    geo=audit(g,words,initial)
    with TemporaryDirectory(dir=HERE) as tmp:
        path=Path(tmp)/"readback.in"
        path.write_bytes(raw)
        inst=Instance(path)
    rows=[]
    values=[]
    for text,w in zip(data.splitlines(),words,strict=True):
        assert native_bytes(raw,w)==(raw,(0,0))
        a=g.judge(w)
        j=inst.judge(text)
        assert a.legal and j['valid']
        assert (a.C,a.G,a.R)==(j['cost'],j['quality_milli']-g.Q,j['risk_milli'])
        assert a.C==sum(g.p)+sum(g.O[x]*(1+sum(g.p[y] for y in w[k+1:])) for k,x in enumerate(w))
        z=score(g.Q+a.G,N,a.C,B,a.R)
        assert z[0]<=F(a.score)<=z[1]
        values.append(z)
        x=W*(a.C-C0)-D*(a.G-1509863)
        y=W*a.R-499000*(a.G-1509863)
        rows.append(dict(C=a.C,g=a.G,r=a.R,score=interval(z,40),DJ_C=x,RJ_R=y,
                         J_C=str(F(x,D)),J_R=str(F(y,499000))))
    assert tuple((i['C'],i['g'],i['r']) for i in rows[:3])==EXPECTED
    assert rows[2]['DJ_C']==232990874 and rows[2]['RJ_R']==-21
    assert F(21*B,500000*232990874)==THRESH<F(2,3)
    assert rows[3]['RJ_R']==3586410700-(4990000000 if initial else 0)
    assert values[0][1]<values[1][0] and values[1][1]<values[2][0]
    gap=difference(values[2],values[1])
    assert gap[0]>F("8.21392740926047")
    t=F(D,B)+F(499,500)
    a=100*W/(N*t)
    w=1/t-F(N-W,W)
    arg=-F(C0,B)-t*(w+F(7100,W))
    cap=(a*lo(arg),a*hi(arg))
    assert F("21.76")<cap[0]<cap[1]<F("21.77")<values[2][0]
    return dict(raw=sha256(raw).hexdigest(),words=sha256(data).hexdigest(),
                geometry=geo,readings=rows,cut=str(THRESH),
                gap=interval(gap,40),peak_if_pure_bounds=interval(cap,25))

if __name__=="__main__":
    initial,final=[gzip.decompress((HERE/f"{tag}.in.gz").read_bytes()) for tag in ("initial","final")]
    assert sum(x!=y for x,y in zip(initial.split(),final.split(),strict=True))==4
    result=dict(initial=case(initial,True),final=case(final,False))
    text=json.dumps(result,indent=2)+"\n"
    dst=HERE/"readback.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
