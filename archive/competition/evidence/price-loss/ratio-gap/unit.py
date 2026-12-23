"""A literal replacement of one gain by one more milli-unit on a fixed 500-task graph."""
from pathlib import Path
from hashlib import sha256
from fractions import Fraction as F
from itertools import pairwise
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path[:0]=[str(HERE.parents[1]/"given-routes"),str(HERE.parent/"inverse-check")]
from native_input import native_bytes
from given_routes import Graph,route_sha
from enclosure import score,interval,difference


def decimal(n):
    a,b=divmod(n,1000)
    return f"{a}.{b:03d}".encode()


def snapshot(name,data):
    path=HERE/name
    if "--record" in sys.argv and not path.exists():
        with path.open("xb")as f:
            f.write(gzip.compress(data,mtime=0)if name.endswith(".gz")else data)
    read=path.read_bytes()
    assert (gzip.decompress(read)if name.endswith(".gz")else read)==data
    print(name,sha256(data).hexdigest())


def variants():
    before=gzip.decompress((HERE/"C.in.gz").read_bytes())
    rows=before.splitlines()
    for j,total in enumerate([72950,199997,175800,199997]):
        for i in (1,246):
            v=250+i
            s=i+j
            for x,y,n in [(s,v,total//2),(v,s+1,total-total//2)]:
                line=rows[500+x].split()
                line[y-1]=decimal(n)
                rows[500+x]=b" ".join(line)
    flat=b"\n".join(rows)+b"\n"
    assert flat.count(b"36.475")>1
    line=rows[500+496].split()
    assert line[246]==b"36.475"
    line[246]=b"36.476"
    rows[500+496]=b" ".join(line)
    one=b"\n".join(rows)+b"\n"
    assert len(flat)==len(one) and sum(i!=j for i,j in zip(flat,one))==1
    snapshot("flat.in.gz",flat)
    snapshot("one.in.gz",one)
    return before,flat,one


def physically(order,g):
    v=g.judge(order)
    assert v.legal
    length,cost=1,0
    for x in order:
        cost+=g.p[x]*length+g.q[x]*g.O[x]
        length+=g.O[x]
    assert v.C==cost
    return v,score(v.G,49900000,v.C,g.B,v.R)


def tie(k,h):
    # Precisely the old linear maximizers for the two prescribed sides.
    free=[*range(251,497-k),*range(497,497+h),*range(497-k,497),*range(497+h,500)]
    assert len(free)==249
    return [j for i,x in enumerate(free,1)for j in (i,x)]+[250,500]


def verify():
    original,b,c=variants()
    g,h=Graph.parse(b),Graph.parse(c)
    source=Graph.parse(original)
    letters=[list(map(int,w.split()))for w in (HERE/"words500.txt").read_bytes().splitlines()]
    for raw in (b,c):
        assert native_bytes(raw,letters[0])==(raw,(0,0))
    for k in "n L B Q quality O p q R edges windows".split():
        assert getattr(g,k)==getattr(h,k)==getattr(source,k)
    assert [(i,j)for i in range(1,501)for j in range(1,501)if g.G[i][j]!=h.G[i][j]]==[(496,247)]
    assert g.G[496][247]==36475 and h.G[496][247]==36476
    for i in range(1,247):
        for j,total in enumerate((72950,199997,175800,199997)):
            s=i+j
            assert g.G[s][250+i]+g.G[250+i][s+1]==total
    touched={(x,y)for x in range(1,501)for y in range(1,501)if g.G[x][y]!=source.G[x][y]}
    assert all(251 in p or 496 in p for p in touched)
    start={}
    for j,w in enumerate(letters):
        a,interval_a=physically(w,g)
        d,interval_d=physically(w,h)
        assert g.judge(w)==source.judge(w)
        assert a.C==d.C and a.R==d.R and a.G+(j==0)==d.G
        start[j]=(a,interval_a)
        if j==0:
            assert interval_d[0]>interval_a[1]
            raised=interval_d
    assert raised[1]<start[1][1][0]<start[3][1][0]
    tables={}
    hashes=set()
    best_words=[]
    for j in (1,3):
        baseline=start[0][0]
        endpoint=start[j][0]
        scores={}
        for k in range(247):
            order=tie(k,j)
            hashes.add(route_sha(order))
            read,z=physically(order,g)
            plus,_=physically(order,h)
            for field in ("C","G","R"):
                assert 246*getattr(read,field)==(246-k)*getattr(baseline,field)+k*getattr(endpoint,field)
            assert plus.G==read.G+(k==0) and ((496,247)in pairwise(order))==(k==0)
            assert plus.C==read.C and plus.R==read.R
            scores[k]=z
        best=max(scores,key=lambda v:scores[v][0])
        assert all(best==i or scores[best][0]>x[1]for i,x in scores.items())
        best_words.append(tie(best,j))
        tables[j]=dict(k=best,visible=interval(scores[best],36),
                       loss=interval(difference(start[2][1],scores[best]),36))
    assert len(hashes)==493
    left=physically(best_words[1],g)[1]
    right=physically(best_words[0],g)[1]
    assert left[0]>right[1]
    before=difference(start[2][1],left)
    after=difference(start[2][1],start[3][1])
    change=difference(after,before)
    assert before[1]<F("8.2139") and after[0]>F("12.144") and change[0]>F("4.73")
    snapshot("ties.txt","".join(" ".join(map(str,w))+"\n"for w in best_words).encode())
    return dict(flat=dict(cells_from_C=len(touched),counts=len(hashes),eligible=tables,loss=interval(before,36)),
                one=dict(change=[496,247,36475,36476],new_low=interval(raised,36),loss=interval(after,36)),
                unchanged_top=interval(start[2][1],36),loss_increase=interval(change,36))


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification enabled")
    evidence=verify()
    snapshot("unit.json",(json.dumps(evidence,sort_keys=True,indent=2)+"\n").encode())
    print(evidence)
