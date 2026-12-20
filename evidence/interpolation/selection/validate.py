"""Independent read-only audit for the 24 generated benchmarks and 216 closed tables."""
from collections import Counter, defaultdict
from decimal import Decimal as D, localcontext
from pathlib import Path
from hashlib import sha256
from bisect import bisect_right
import ast
import csv
import gzip
import io
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
OTHER = HERE.parent/"other-family"
LOCAL = ROOT/"build/cf2291"
sys.path.insert(0, str(ROOT/"evidence/receipt-audit"))
from observed import Instance

ARMS = {"S1":("p1","p2"), "S2":("p2","p3"), "S3":("joined","three"),
        "S4":("one","three"), "S5":("one","repeat"), "Z1":("construct","beam"),
        "Z2":("beam","sa_raw"), "Z3":("sa_raw","sa"), "Z4":("climb_raw","climb")}
SOURCES = {k:tuple(("schedule-" if k[0]=="S" else "zeroStudy-")+x for x in names)
           for k,names in ARMS.items()}
FILES = sorted({x for p in SOURCES.values() for x in p})


def sha(b):
    return sha256(b).hexdigest()


def table(path, separator="\t"):
    return list(csv.DictReader(io.StringIO(path.read_bytes().decode("utf-8-sig")), delimiter=separator))


def graph(raw):
    # Every nonnegative integer / decimal is re-parsed. This corpus uses no degenerate cases.
    h = raw.splitlines()
    n,l,b = map(int,h[0].split())
    assert len(h[0].split())==3 and 1<=n<=500 and 1<=l<=200000 and 1<=b<=10**15
    g = Instance(raw)
    assert g.n==n and g.B==b
    assert len(h)==3*n+2+len(g.dag)+n
    assert len(g.dag)==len(set(g.dag))<=5000
    assert all(1<=x<=n and 1<=y<=n and x!=y for x,y in g.dag)
    assert all(1<=x<=y<=n for x,y in g.windows)
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=z<=10000
               for q,o,p,z in g.jobs[1:])
    for matrix,cap in ((g.G,100000),(g.R,1000)):
        assert max(matrix)<=cap and not any(matrix[::n+1])
    assert all(len(row.split())==n for row in h[n+1:3*n+1])
    assert all(len(row.split())==4 for row in h[1:n+1])
    assert all(len(row.split())==2 for row in h[3*n+2:])
    assert len(h[3*n+1].split())==1
    return g


def split(a,b):
    # Two slot cycles alternate iff one visits two distinct cyclic gaps of the other.
    pos = {v:i for i,v in enumerate(a)}
    labels = [pos[t] for t in b]
    orbits = []
    seen = set()
    for j in range(len(a)):
        group = []
        while j not in seen:
            group.append(j)
            seen.add(j)
            j = labels[j]
        if len(group)>1:
            orbits.append(sorted(group))
    incident = defaultdict(set)
    for i,x in enumerate(orbits):
        for j,y in enumerate(orbits[:i]):
            if len({bisect_right(x,u)%len(x) for u in y})>1:
                incident[i].add(j)
                incident[j].add(i)
    colors = [-1]*len(a)
    seen = set()
    k = 0
    for i in range(len(orbits)):
        if i in seen:
            continue
        todo = [i]
        while todo:
            t = todo.pop()
            if t in seen:
                continue
            seen.add(t)
            for j in orbits[t]:
                colors[j]=k
            todo.extend(incident[t]-seen)
        k+=1
    seam = sum(x!=y and min(x,y)>=0 for x,y in zip(colors,colors[1:]))
    return len(orbits),k,seam,colors


def threshold(k,scores,t,strict):
    # Fixed ledger only. The bitset consists of recorded score indices, no orders.
    allowed = sum(1<<j for j,s in enumerate(scores) if s is not None and (s>t or (s==t and not strict)))
    live = 1 & allowed
    columns = [(1<<i,sum(1<<j for j in range(1<<k) if j>>i&1)) for i in range(k)]
    while True:
        before=live
        for width,high in columns:
            live |= (((live&high)>>width) | ((live&~high)<<width)) & allowed
        if before==live:
            return bool(live >> ((1<<k)-1))


def ledger(g,a,b,which,k,stated):
    # Expand the pre-existing switch readings as a multilinear expression.
    # Work directly from endpoint columns. No construction of mixed words.
    assert k<=11
    c=[0]*k
    cross=[[0]*k for _ in range(k)]
    previous=[0]*k
    origin=g.fixed
    total=0
    for u,v,t in zip(a,b,which):
        _,o,p,_=g.jobs[u]
        _,q,w,_=g.jobs[v]
        origin+=total*p
        for j in range(k):
            c[j]+=previous[j]*p
        if t>=0:
            c[t]+=total*(w-p)
            for j in range(k):
                cross[j][t]+=previous[j]*(w-p)
            previous[t]+=q-o
        total+=o
    assert not any(previous)
    for i in range(k):
        c[i]+=cross[i][i]
        assert all(cross[i][j]+cross[j][i]==0 for j in range(i))
    # Original windows follow from the two observed positions. Check all possible
    # positions of the ends of each precedence arc, respecting shared colors.
    pa={x:j for j,x in enumerate(a)}
    pb={x:j for j,x in enumerate(b)}
    for u,v in g.dag:
        if which[pa[u]]!=which[pa[v]]:
            assert max(pa[u],pb[u])<min(pa[v],pb[v])
    first={u:(pa[u],pb[u]) for u in pa}
    assert all(which[i]==which[j] for i,j in first.values())
    def edge_table(matrix):
        poly=Counter()
        for j in range(len(a)-1):
            u,v = which[j],which[j+1]
            at = lambda x,y:matrix[(x-1)*g.n+y-1]
            aa=at(a[j],a[j+1])
            ab=at(a[j],b[j+1])
            ba=at(b[j],a[j+1])
            bb=at(b[j],b[j+1])
            poly[0]+=aa
            if u>=0:
                poly[1<<u]+=ba-aa
            if v>=0:
                poly[1<<v]+=ab-aa
            if u>=0 and v>=0:
                poly[(1<<u)|(1<<v)]+=bb+aa-ab-ba
        return poly
    gain,risk=map(edge_table,(g.G,g.R))
    scores=[]
    for m in range(1<<k):
        fee=origin+sum(c[j]for j in range(k)if m>>j&1)
        if fee>g.B:
            scores.append(None)
            continue
        measure=lambda d:sum(v for key,v in d.items() if m&key==key)
        value=D(100)*(g.Q+measure(gain))/(g.Q+100000*(g.n-1))
        scores.append(value*(-D(fee)/g.B-D(measure(risk))/500000).exp())
    assert abs(scores[0]-D(stated["start"]))<D("1e-55")
    assert abs(scores[-1]-D(stated["end"]))<D("1e-55")
    claimed=min(scores[0],scores[-1])-D(stated["depth"])
    near={s for s in scores if s is not None and abs(s-claimed)<D("1e-45")}
    assert len(near)==1
    floor=next(iter(near))
    assert threshold(k,scores,floor,False) and not threshold(k,scores,floor,True)
    assert (floor<min(scores[0],scores[-1])) == (D(stated["depth"])>0)
    return len(scores),scores.count(None)


def dataset(local=False):
    source=(OTHER/"family.py").read_bytes()
    assert sha(source)=="9945702c5f0a3b7686363c30a1428bdda783b404ad26cec5e15a6fa84f8a14ad"
    context={}
    exec(compile(source,"audited-family","exec"),context)
    names=context["names"]
    frozen=json.loads(gzip.decompress((OTHER/"routes.json.gz").read_bytes()))
    assert len(frozen)==24 and len(names)==12
    metadata = {}
    if local:
        gen=(LOCAL/"test_v4.py").read_bytes()
        assert sha(gen)=="69ddc656a3fa2cdf5d0b2bcd2772f39808aef0e6a6208ac02537b7c3039b89fa"
        family=lambda raw:next(ast.dump(v)for v in ast.parse(raw).body if isinstance(v,ast.FunctionDef) and v.name=="family")
        assert family(source)==family(gen)
        csvfiles=["schedule-0.csv","schedule-1.csv","zeroStudy-0-1.csv"]
        bills=[{x["name"]:x for x in table(LOCAL/path,",")}for path in csvfiles]
        assert list(map(len,bills))==[12,12,24]
        files=csvfiles+["test_v4.py","score_schedule.py","zero_study.py","annealStudy.cpp","annealStudy2.cpp","zeroStudy.cpp"]
        metadata=dict(local_sha={k:sha((LOCAL/k).read_bytes())for k in files},
                      csv_fields={key:list(next(iter(group.values())))for key,group in zip(csvfiles,bills)})
    structure={(r["case"],r["pair"]):r for r in table(OTHER/"structure.tsv")}
    records={(r["name"],r["kind"]):r for r in table(OTHER/"calibration.tsv")}
    assert len(structure)==len(records)==216
    cases=[]
    seen=set()
    for rec in frozen:
        tag=rec["name"]
        rep=int(tag[5])
        family=tag.split("-")[1]
        assert rep in (0,1) and rec["seed"]==287840+100*rep+names.index(family)
        assert tag not in seen
        seen.add(tag)
        raw=context["family"](family,rec["seed"]).encode("ascii")
        if sha(raw)!=rec["sha256"]:
            raw=raw.replace(b"\n",b"\r\n")
        assert sha(raw)==rec["sha256"]
        if local:
            assert raw==(LOCAL/(tag+".in")).read_bytes()
        g=graph(raw)
        words={}
        scores={}
        assert sorted(rec["routes"])==sorted(rec["raw_sha"])==FILES
        for name,text in rec["routes"].items():
            assert sha(text.encode("ascii"))==rec["raw_sha"][name]
            assert all(t.isdigit() for t in text.split())
            w=tuple(map(int,text.split()))
            val, _, h=g.check(w)
            words[name]=w
            scores[name]=val,h
            if local:
                assert (LOCAL/(tag+"."+name+".out")).read_bytes()==text.encode("ascii")
                study,label=name.split("-")
                logged=bills[rep if study=="schedule" else 2][tag][label]
                assert abs(D(logged)-val)<=D("5.1e-11"), (tag,name,logged,val)
        counts=Counter()
        with localcontext() as ctxt:
            ctxt.prec=76
            for code,(l,r) in SOURCES.items():
                key=tag,code
                s=structure.pop(key)
                z=records.pop(key)
                assert (s["left"],s["right"])==(scores[l][1],scores[r][1])
                assert abs(D(z["start"])-scores[l][0])<D("1e-50") and abs(D(z["end"])-scores[r][0])<D("1e-50")
                assert int(z["gap_bin"])==sum(abs(scores[l][0]-scores[r][0])>=D(t) for t in (".01",".1","1"))
                nraw,k,m,colors=split(words[l],words[r])
                assert (g.n,nraw,k,1<<k,m)==tuple(int(s[x])for x in ("n","s","k","corners","seams"))
                assert (k,m)==(int(z["k"]),int(z["seams"]))
                nc,off=ledger(g,words[l],words[r],colors,k,z)
                counts.update(pairs=1,corners=nc,over_budget=off,with_seam=int(m>0),dips=int(D(z["depth"])>0))
        cases.append(dict(name=tag,n=g.n,raw_sha=sha(raw),routes=len(words),distinct=len(set(words.values())),**counts))
    assert not structure and not records
    return metadata,cases
