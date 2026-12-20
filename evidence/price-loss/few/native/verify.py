"""Verify native menus, score gaps and price exclusions, including all ties."""
from argparse import ArgumentParser
from collections import Counter
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import gzip
import json
import sys

ROOT=Path(__file__).resolve().parent
UP=ROOT.parent.parent/"inverse-check"/"universal"
sys.path.insert(0,str(ROOT.parent))
sys.path.insert(0,str(ROOT.parents[2]/"given-routes"))
from fixed import exp,scalar as D
from native_input import native_bytes
from given_routes import Graph
from model import Menu, Shape, build


def files():
    table=json.loads((ROOT/"menus.json").read_text(encoding="utf8"))
    for i,fields in enumerate(table):
        fields["shape"]=Shape(**fields["shape"])
        menu=Menu(**fields)
        raw,words=build(menu)
        yield f"{i+1:02d}",menu.part,raw,words,menu
    for name in ("three","large"):
        raw=gzip.decompress((UP/(name+".in.gz")).read_bytes())
        words=(UP/(name+".txt")).read_text(encoding="ascii").splitlines()
        l,h,m=[tuple(map(int,z.split())) for z in words]
        yield name,name,raw,(l,m,h),None
    for tag,fields in json.loads((ROOT/"special.json").read_text(encoding="utf8")).items():
        fields["shape"]=Shape(**fields["shape"])
        menu=Menu(**fields)
        raw,words=build(menu)
        yield tag,"additional",raw,words,menu


def milli(word):
    result=F(word.decode("ascii"))*1000
    assert result.denominator==1
    return result.numerator


def read(raw,words,full):
    # Check all native fields and both full matrices before reading the indicated arcs.
    assert native_bytes(raw,words[2])==(raw,(0,0))
    inp=raw.splitlines()
    n,initial,budget=map(int,inp[0].split())
    assert n==500 and len(inp)==2002
    assert inp[1501]==b"0" and all(row==b"1 500" for row in inp[1502:])
    price,output,extra=[0],[0],[0]
    base=0
    for row in inp[1:501]:
        q,o,p,u=row.split()
        base+=milli(q)
        price.append(int(p))
        output.append(int(o))
        extra.append(int(u))
    assert 0<=base<=50000000
    fees=[]
    edges=[]
    for word in words:
        assert sorted(word)==list(range(1,501))
        fee=0
        length=initial
        for i in word:
            fee+=length*price[i]+output[i]*extra[i]
            length+=output[i]
        assert fee<=budget
        suffix=0
        second=initial*sum(price)
        for i in reversed(word):
            second+=output[i]*(suffix+extra[i])
            suffix+=price[i]
        assert second==fee
        fees.append(fee)
        edges.append(dict(zip(word,word[1:])))
    matrices=[]
    for start in (501,1001):
        total=[0]*len(words)
        for i,row in enumerate(inp[start:start+500],1):
            vals=row.split()
            for j,adj in enumerate(edges):
                if i in adj:
                    total[j]+=milli(vals[adj[i]-1])
        matrices.append(total)
    gains,risks=matrices
    values=tuple(zip(fees,gains,risks))
    if full:
        graph=Graph.parse(raw)
        assert graph.Q==base and graph.B==budget
        for w,v in zip(words,values):
            z=graph.judge(w)
            assert z.legal and (z.C,z.G,z.R)==v
    return budget,base,values


def target():
    x=F(1171086248851,3408073460267)+F(171466,500000)
    return 100*(D(F(24224741,55994284))*exp(-x)-exp(F(-999,500)))


def proof(bind):
    budget,base,triples=bind
    den=base+49900000
    scores=[100*D(F(base+g,den))*exp(-F(c,budget)-F(r,500000)) for c,g,r in triples]
    rivals=[i for i in range(len(triples)) if i!=1]
    excess=[scores[1]-scores[j]-target() for j in rivals]
    assert all(v>0 for v in excess)
    # In each inequality A*lambda+B*mu <= H, the chosen row is M.
    lines=[]
    for k in rivals:
        c,g,r=[v-u for u,v in zip(triples[k],triples[1])]
        lines.append((F(c,budget),F(r,500000),F(g,den)))
    return scores,excess,tuple(lines)


def overlap(*pairs):
    # For mu>=0, lambda must be between every lower and every upper line.
    # Include constraints not involving lambda, and retain every tie.
    low=F(0)
    high=None
    lower="zero"
    upper=""
    floor=[("Z",F(0),F(0))]
    roof=[]
    direct=[]
    for i,region in enumerate(pairs,1):
        for k,(a,b,c) in enumerate(region):
            tag=f"{i}"+("L","E","S","T")[k]
            if a==0:
                direct.append((tag,b,c))
            else:
                (roof if a>0 else floor).append((tag,b/a,c/a))
    for j,b,c in roof:
        for i,r,s in floor:
            direct.append((j+"-"+i,b-r,c-s))
    for name,b,c in direct:
        if b==0:
            if c<0:
                return ("parallel",name,c)
        elif b>0 and (high is None or high>c/b):
            high,upper=c/b,name
        elif b<0 and low<c/b:
            low,lower=c/b,name
    if high is None:
        high=low+2
    if low>high:
        return (lower,upper,high-low)
    mu=(low+high)/2
    lo=max(c-b*mu for _,b,c in floor)
    hi=min((c-b*mu for _,b,c in roof),default=lo+2)
    for region in pairs:
        assert all(a*(lo+hi)/2+b*mu<=c for a,b,c in region)
    return mu,lo,hi


def word_bytes(words):
    return "".join(" ".join(map(str,w))+"\n" for w in words).encode("ascii")


def main(full=False):
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    answer=[]
    pairs=[]
    occupied={}
    groups=Counter()
    first=set()
    with gzip.open(ROOT/"native.gz","rb") as frozen,gzip.open(ROOT/"words.gz","rb") as routes:
        for tag,part,raw,words,plan in files():
            assert frozen.read(len(raw))==raw
            written=word_bytes(words)
            assert routes.read(len(written))==written
            reading=read(raw,words,full or part not in first)
            if plan is not None:
                c,m,h,y=plan.reduced()
                base=plan.total-49900000
                assert reading[:2]==(y,base)
                assert reading[2][:3]==((c,plan.low-base,plan.rl),(c+m,plan.mid-base,plan.rm),
                                       (c+h,plan.top-base,plan.re))
            first.add(part)
            groups[part]+=1
            scores,excess,region=proof(reading)
            mu,lo,hi=overlap(region)
            assert not isinstance(mu,str) and mu>0 and hi>lo>=0
            assert all(a*(lo+hi)/2+b*mu<c for a,b,c in region)
            price=(str((lo+hi)/2),str(mu))
            raw_sha=sha256(raw).hexdigest()
            word_sha=sha256(written).hexdigest()
            answer.append(dict(id=tag,group=part,input_sha256=raw_sha,words_sha256=word_sha,
                               input_bytes=len(raw),words_bytes=len(written),
                               budget=reading[0],base_milli=reading[1],rows=reading[2],
                               values=[z.display(30) for z in scores],
                               excess=[z.display(30) for z in excess],strict_price=price))
            assert tag not in occupied
            occupied[tag]=region
        assert not frozen.read(1) and not routes.read(1)
    assert len(set(z["input_sha256"] for z in answer))==len(answer)
    pure=[r["id"] for r in answer if r["group"]!="additional"]
    omit={"20","21","22","23","24","large"}
    all_four=[name for name in occupied if name not in omit]
    trios={"B4","B5","B6"}
    assert len(pure)==72 and len(all_four)==77
    assert all(len(occupied[k])==2 for k in pure)
    counts=Counter(len(occupied[k])+1 for k in all_four)
    assert counts=={3:70,4:7}
    price_pairs=[]
    hits=Counter()
    for u,v in combinations(occupied,2):
        family=("P" if u in pure and v in pure else "")+("M" if u in all_four and v in all_four else "")
        if not family:
            continue
        r,s=occupied[u],occupied[v]
        a,b,span=overlap(r,s)
        if {u,v}<=trios:
            assert not isinstance(a,str) and a>0 and 0<=b<span
            price_pairs.append(dict(pair=[u,v],price=[str((b+span)/2),str(a)]))
            continue
        assert isinstance(a,str) and span<0,(u,v,a,b,span)
        hits.update(family)
        pairs.append(f"{family}\t{u}\t{v}\t{a}\t{b}\t{span}\n")
    assert len(price_pairs)==3 and hits=={"P":2556,"M":2923}
    x,y,z=[occupied[k] for k in ("B4","B5","B6")]
    lower,upper,val=overlap(x,y,z)
    assert (lower,upper)==("3L-2E","3L-1E") and val<0
    def limit(term):
        a,b,c=z[0]
        d,e,f=term[1]
        assert a>0>d
        return (c/a-f/d)/(b/a-e/d)
    left,right=limit(y),limit(x)
    assert right-left==val and left>F(".57758")>F(".56898")>right
    # Tightness on this finite witness collection only.
    join={"A1":["20"],"A2":["large"],"B1":["21"],"B3":["22"],
          "B2":["24"],"B4":["B5","23"]}
    cover=[]
    seen=[]
    for tag in all_four:
        if tag=="B5":
            continue
        names=[tag]+join.get(tag,[])
        regions=[occupied[j] for j in names]
        mu,lo,hi=overlap(*regions)
        assert not isinstance(mu,str) and mu>0 and 0<=lo<hi
        lam=(lo+hi)/2
        assert all(a*lam+b*mu<c for reg in regions for a,b,c in reg)
        cover.append(dict(menus=names,price=[str(lam),str(mu)]))
        seen.extend(names)
    assert len(cover)==76 and sorted(seen)==sorted(occupied)
    info=dict(limit=target().display(40),groups=groups,total=len(answer),
              pure=pure,at_most_four=all_four,disjoint=hits,
              pair_witnesses=price_pairs,triple_lower=str(left),triple_upper=str(right),
              finite_cover=cover,menus=answer)
    return json.dumps(info,indent=2)+"\n","family\tfirst\tsecond\tlower\tupper\tempty_width\n"+"".join(pairs)


if __name__=="__main__":
    opts=ArgumentParser()
    opts.add_argument("--full",action="store_true")
    args=opts.parse_args()
    s,p=main(args.full)
    assert s==(ROOT/"proof.json").read_text(encoding="utf8")
    assert p==(ROOT/"pairs.tsv").read_text(encoding="utf8")
    d=json.loads(s)
    print(d["total"],"menus",d["groups"],d["disjoint"],"disjoint pairs")
    print("Contradictory bounds on mu", d["triple_lower"], d["triple_upper"])
    print("Upper target",d["limit"][1])
    print("Smallest margin",min(v[0] for r in d["menus"] for v in r["excess"]))
