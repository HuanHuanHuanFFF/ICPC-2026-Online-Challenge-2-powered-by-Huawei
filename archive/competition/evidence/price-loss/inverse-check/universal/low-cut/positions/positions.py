"""Exact left-cut position triples and one simultaneous prescribed menu."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
from itertools import pairwise
from tempfile import TemporaryDirectory
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[4]/"given-routes"))
sys.path.insert(0,str(HERE.parents[4]/"structural-discovery/scripts"))
sys.path.insert(0,str(HERE.parents[2]))
from given_routes import Graph
from native_input import native_bytes
from judge import Instance
from enclosure import score,difference,interval


def positions():
    a=json.loads((HERE.parent/"screen.json").read_text())
    records=next(g["rows"] for g in a["groups"] if g["T"]==358501242)
    pairs=[]
    count=[]
    for d,s,e,E,j,k,b,Z,V,G,L,H,M in records:
        assert (d,s,e,E,j,b,Z,V,G)==(83,3,0,3,1,3-k,9,33,41157-5*k)
        assert 83*474+3*487+210<G
        tested=0
        maxpay=5*(14*b+k*k)
        for p in range(13):
            for q in range(13):
                if p==q:
                    continue
                cuts=[(c,t) for c in range(4) for t in range(4)
                      if 2*(p+c)+q+t==33 and (c>=t if p<q else c<=t)
                      and (c>=b if p<k else c<=b) and (t>=b if q<k else t<=b)]
                if not cuts:
                    continue
                tested+=1
                P,Q=p+int(p>=k),q+int(q>=k)
                xmin=[]
                for x in range(475,487):
                    for y in range(487):
                        if (y<x if p<k else y>x):
                            continue
                        bound=G-83*x-2*(y+int(p<k))-int(q<k)-maxpay
                        z=max(0,bound,x if q<k else 0,y if q<p else 0)

                        if z>486 or (q>=k and z>x) or (q>p and z>y):
                            continue
                        (i,u),(a,v),(r,w)=sorted(((k,x),(P,y),(Q,z)))
                        if (i+1)*u+(a-i)*v+(r-a)*w<=2343-k:
                            xmin.append(x)
                            break
                if xmin:
                    pairs.append([k,p,q,cuts,xmin])
        count.append(tested)
    assert pairs==[[0,12,0,[(3,3)],[485,486]]]
    choices=[]
    for x in (485,486):
        for y in range(1,487):
            z=41157-210-83*x-2*y
            if not y<=z<=x:
                continue
            rest=2343-x-z-y
            if 11*y<=rest<=11*z:
                choices.append((x,y,z))
    ranks=[(p,q) for p in range(13) for q in range(13) if p!=q and 2*p+q==9]
    assert ranks==[(0,9),(1,7),(2,5),(4,1)]
    assert choices==[(485,y,692-2*y) for y in range(104,117)]+[
                     (486,y,609-2*y) for y in range(62,125)]
    return choices,ranks,dict(count=count,pairs=pairs,ranks=ranks,choices=choices)


def token(n):
    return str(n//1000) if n%1000==0 else f"{n//1000}.{n%1000:03}"


def build(choices,ranks):
    L=list(range(1,501))
    H=[]
    for a,b in ranks:
        plain=iter([11,13,12,14,10,9,8,7,6,5,4])
        order=[2 if i==a else 3 if i==b else next(plain) for i in range(13)]
        H.append([486+i for i in order]+list(range(487,0,-1)))
    cold=list(range(2,487,2))+list(range(1,487,2))
    hot=[487,489]+list(range(490,501))+[488]

    M=[]
    for x,y,z in choices:
        u,l=divmod(2343-x-z-y,11)
        cuts=[x,z]+[u+1]*l+[u]*(11-l)+[y]
        assert cuts==sorted(cuts,reverse=True)
        word=cold.copy()
        for i,left in zip(hot,cuts,strict=True):
            word.insert(len(word)-left,i)
        assert [word.index(a)+1 for a in (487,489,488)]==[487-x,488-z,500-y]
        M.append(word)
    HH=set.union(*(set(pairwise(h)) for h in H))
    MM=set.intersection(*(set(pairwise(w)) for w in M))
    assert set(pairwise(L)).isdisjoint(HH)
    assert all(HH.isdisjoint(pairwise(w)) for w in M)
    marks={e:(100000,1000) for e in HH}
    for arcs,g,r in ((list(pairwise(L))[:16],1509863,0),
                     (list(pairwise(cold[129:320])),18137742,171467)):
        assert set(arcs).isdisjoint(marks)
        for e in arcs:
            a,b=min(g,100000),min(r,1000)
            marks[e]=(a,b)
            g-=a
            r-=b
        assert g==r==0
    assert set(pairwise(cold[129:320]))<=MM
    lines=["500 1 3408089380295"]
    for i in L:
        q=12163+(i<=115)
        o=0 if i<=486 else {487:49917,488:49998,489:49999}.get(i,50000)
        p=(10000 if i<=487 else 1)-3*(i==485)
        lines.append(f"{token(q)} {o} {p} 1")
    for t in (0,1):
        for i in L:
            lines.append(" ".join(token(marks.get((i,j),(0,0))[t]) for j in L))
    lines+=["0"]+["1 500"]*500
    return ("\n".join(lines)+"\n").encode("ascii"),[L,*H,*M]


def verify(raw,words):
    assert len(set(map(tuple,words)))==len(words)==81
    g=Graph.parse(raw)
    assert native_bytes(raw,words[0])==(raw,(0,0))
    assert g.B==3408089380295 and g.Q==6081615 and not g.edges
    with TemporaryDirectory(dir=HERE) as folder:
        path=Path(folder)/"menu.in"
        path.write_bytes(raw)
        check=Instance(path)
    expected=[(10118810,1509863,0),(3408089380155,49900000,499000),
              (1171098549091,18137742,171467)]
    args=[0]+[1]*4+[2]*76
    signs=[]
    for w,kind in zip(words,args,strict=True):
        a=g.judge(w)
        data=check.judge(" ".join(map(str,w)).encode("ascii"))
        assert a.legal and data["valid"]
        assert expected[kind]==(a.C,a.G,a.R)==(data["cost"],data["quality_milli"]-g.Q,data["risk_milli"])
        val=score(g.Q+a.G,g.Q+49900000,a.C,g.B,a.R)
        assert val[0]<F(a.score)<val[1]
        signs.append(val)
    assert signs[0][1]<signs[1][0]<signs[1][1]<signs[5][0]
    cut=F(4771325132413,11950041400000)
    L,H,M=expected
    W,A=H[1]-L[1],M[1]-L[1]
    dc=F(W*(M[0]-L[0])-A*(H[0]-L[0]),g.B)
    dr=F(W*M[2]-A*H[2],500000)
    assert dc>0 and cut*dc+dr==0
    return dict(CGR=expected,ratio=str(cut),dc=str(dc),dr=str(dr),
                gap=interval(difference(signs[5],signs[1]),40))


if __name__=="__main__":
    choices,ranks,r=positions()
    raw,words=build(choices,ranks)
    plain="".join(" ".join(map(str,w))+"\n" for w in words).encode("ascii")
    r.update(verify(raw,words))
    r.update(raw=sha256(raw).hexdigest(),words=sha256(plain).hexdigest())
    text=json.dumps(r,indent=2).encode("ascii")+b"\n"
    for name,data in [("menu.in.gz",raw),("words.txt.gz",plain),("positions.json",text)]:
        path=HERE/name
        if "--record" in sys.argv:
            with path.open("xb") as f:
                f.write(gzip.compress(data,mtime=0) if name.endswith(".gz") else data)
        assert (gzip.decompress(path.read_bytes()) if name.endswith(".gz") else path.read_bytes())==data
        print(name,sha256(data).hexdigest())
