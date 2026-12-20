"""Recompute the edited original adjacency entries on the same stored orders. No solver calls."""
from collections import defaultdict,Counter
from itertools import pairwise
from pathlib import Path
import gzip
import json
import sys

import sample
from sample import HERE,sha,encoded,word_bytes,Instance,native_bytes,inputs,archives,read
from measure import writefile
from verify import load,Check

CASES={"bench0-chains","bench1-fixed","bench0-corr","bench2-sparse","bench2-mix",
       "bench1-dense","dev-risk-coupled-01","bench0-sparse"}


def edge_map(words,n,g):
    owners=defaultdict(int)
    for i,w in enumerate(words):
        bit=1<<i
        for x,y in pairwise(w):
            owners[(x-1)*n+y-1]|=bit
    private=defaultdict(list)
    classes={}
    for pos,mask in owners.items():
        if mask.bit_count()==1:
            private[mask.bit_length()-1].append(pos)
        item=classes.setdefault(mask,[0,pos,pos])
        item[0]+=1
        if (g.G[pos],pos)<(g.G[item[1]],item[1]):
            item[1]=pos
        if (g.G[pos],-pos)>(g.G[item[2]],-item[2]):
            item[2]=pos
    result=[]
    for mask,(size,small,big) in sorted(classes.items()):
        result.append([format(mask,"x"),size,small,g.G[small],big,g.G[big]])
    for indexes in private.values():
        indexes.sort(key=lambda i:(g.G[i],i))
    return private,result


def cell_values(words,g):
    # For an exact count by *physical matrix cell*, keep every used cell,
    # even when several of them have the same users and the same gain.
    cells=defaultdict(int)
    for j,w in enumerate(words):
        for a,b in pairwise(w):
            cells[(a-1)*g.n+b-1]|=1<<j
    values=defaultdict(list)
    for pos,mask in sorted(cells.items()):
        values[format(mask,"x")].append([pos,g.G[pos]])
    return values


def check_body(name,g,orders,graph,limit):
    hashes=sorted(graph["readings"])
    words=[orders[h]for h in hashes]
    assert len(words)==len(orders)
    private,classes=edge_map(words,g.n,g)
    for i,w in enumerate(words):
        r=graph["readings"][hashes[i]]
        spare=[100000-g.G[z]for z in private[i]]
        assert [max(spare,default=0),sum(spare)]==r["spare"]
        value,fields,digest=g.check(w)
        assert digest==hashes[i] and format(value,".24f")==r["score"]
    edits={}
    for mode,trial in limit.items():
        if mode=="winner" or "zero" in trial:
            continue
        patch=[]
        before=g.G
        g.G=before[:]
        for k,target in trial["changes"].items():
            i=int(k)
            left=target
            for z in private[i]:
                v=min(left,100000-before[z])
                if not v:
                    break
                x,y=divmod(z,g.n)
                assert x!=y and g.G[z]==before[z]
                g.G[z]+=v
                patch.append([i,x+1,y+1,before[z],g.G[z]])
                left-=v
            assert not left
        if mode.startswith("one"):
            assert len(patch)==len(trial["changes"])
        for i,w in enumerate(words):
            _,(c,h,r),word_sha=g.check(w)
            src=graph["readings"][word_sha]
            assert c==src["C"] and r==src["r"]
            assert h-g.Q==src["g"]+trial["changes"].get(str(i),0)
        edits[mode]=patch
        g.G=before
    return edits,classes


def replay_materialized(archive,export):
    bills=load("bills.json.gz")
    limits=load("limits.json.gz")
    changes,actual,lookup={},{},{}
    cells,additional={},{}
    def graph(name,raw,words,g):
        menu=bills["graphs"][name]
        edits,classes=check_body(name,g,words,menu,limits[name])
        if name in CASES:
            actual[name]=[words[k]for k in sorted(words)]
        changes[name]=dict(edits=edits,signatures=len(classes),edge_sha=sha(encoded(classes)))
        lookup[name]=classes
        if "--cells" in sys.argv:
            cells[name]=cell_values([words[k]for k in sorted(words)],g)
            if name in {"dev-risk-coupled-02","feefront500-witness-plus-one"}:
                additional[name]=[words[k]for k in sorted(words)]
    sample.ON_GRAPH=graph
    rebuilt=sample.capture(archive)
    assert encoded(rebuilt)==encoded(bills)
    writefile("patches.json.gz",encoded(changes))
    writefile("words.json.gz",encoded(actual))
    if export:
        from oneedge import condense
        from measure import sample as measures
        writefile("focused.json.gz",encoded(condense(measures(),lookup)))
    if "--cells" in sys.argv:
        from anycell import scan
        from verify_cell import complete
        writefile("sensitive.json.gz",encoded(additional))
        scan(cells)
        complete(cells)
    return changes


def witness_inputs():
    code=read("evidence/interpolation/other-family/family.py")
    assert sha(code)=="9945702c5f0a3b7686363c30a1428bdda783b404ad26cec5e15a6fa84f8a14ad"
    ctx={}
    exec(compile(code,"frozen-bench","exec"),ctx)
    for name in sorted(CASES):
        if name.startswith("bench"):
            kind=name.split("-")[1]
            data=ctx["family"](kind,287840+int(name[5])*100+ctx["names"].index(kind)).encode("ascii")
        else:
            files,_=archives()
            data=inputs(files)[name]
        yield name,data


def replay_stored():
    records=load("bills.json.gz")["graphs"]
    limits=load("limits.json.gz")
    edits=load("patches.json.gz")
    cohorts=load("words.json.gz")
    assert set(cohorts)==CASES
    for name,data in witness_inputs():
        group=records[name]
        assert group["raw_sha"] in {sha(data),sha(data.replace(b"\n",b"\r\n"))}
        orders={sha(word_bytes(w)):tuple(w)for w in cohorts[name]}
        normalized,delta=native_bytes(data,cohorts[name][0])
        assert sha(normalized)==group["native_sha"]
        assert list(delta)==group["diagonal"]
        changes,table=check_body(name,Instance(normalized),orders,group,limits[name])
        assert changes==edits[name]["edits"] and edits[name]["edge_sha"]==sha(encoded(table))
        Check(group).check_limits(limits[name])
        print(name,len(orders),{k:len(v)for k,v in changes.items()})


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Do not skip assertions")
    if "--local" in sys.argv:
        data=replay_materialized(Path(sys.argv[sys.argv.index("--local")+1]),"--incidence" in sys.argv)
        print(len(data),"recovered historical menus")
    replay_stored()
