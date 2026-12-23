"""Frozen, self-generated historical menus. Read no external submission or solver code."""
from collections import Counter, defaultdict
from pathlib import Path
from itertools import pairwise
import csv
import gzip
import io
import json
import os
import re
import struct
import sys
import zipfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
OLD = ROOT/"evidence/given-routes"
RECEIPTS = ROOT/"evidence/receipt-audit"
BUILD = ROOT/"build/cf2291"
sys.path[:0] = [str(RECEIPTS), str(OLD)]
from archive import PANEL, archives, inputs, sha, read
from observed import Instance
from native_input import native_bytes
from route_sources import h10_sources, dev_sources, dev_rows, probe_rows, PROBES_SHA

BENCH_DIRS = set(("core13 r14 vector13 r16 attrib13 blankC13 patch13 order13 soft13 assemble13 "
                  "slot13 hex13 blankB13 blankE13 market13 blankF13 rescue13 follow14 r17 "
                  "budget13 pro13apply").split())


def word_bytes(word):
    return (" ".join(map(str,word))+"\n").encode("ascii")


def collect(name, kind, raw, candidates, expected_native=None):
    """An original graph, its independently checked raw outputs and immutable integer readings."""
    raw_sha=sha(raw)
    normalized=raw.replace(b"\r\n",b"\n")
    g=Instance(normalized)
    rows, excluded, order, cache={},[],[],{}
    unique={}
    fixes=None
    for role, identifier, data, clock, expected in candidates:
        if isinstance(data,Path):
            data=data.read_bytes()
        if isinstance(data,bytes):
            if data in cache:
                cached=cache[data]
                rows[cached]["roles"][role]+=1
                order.append((role,identifier,cached,clock))
                if expected is not None:
                    assert expected["order_sha256"]==cached and expected["score"]==rows[cached]["score"]
                continue
            tok=data.split()
            if len(tok)!=g.n or not all(x.isdigit() and len(x)<=10 for x in tok):
                excluded.append([role,identifier,"syntax_or_count",sha(data)])
                continue
            w=tuple(map(int,tok))
        else:
            w=tuple(data)
        h=sha(word_bytes(w))
        if h not in rows:
            if len(w)!=g.n or set(w)!=set(range(1,g.n+1)):
                excluded.append([role,identifier,"permutation",h])
                continue
            at={x:i for i,x in enumerate(w,1)}
            if any(not l<=at[x]<=r for x,(l,r) in enumerate(g.windows,1)):
                excluded.append([role,identifier,"window",h])
                continue
            if any(at[x]>=at[y] for x,y in g.dag):
                excluded.append([role,identifier,"DAG",h])
                continue
            prefix=int(normalized.split(b"\n",1)[0].split()[1])
            c=0
            for u in w:
                _,o,p,q=g.jobs[u]
                c+=prefix*p+o*q
                prefix+=o
            if c>g.B:
                excluded.append([role,identifier,"budget",h])
                continue
            if fixes is None:
                native, fixes=native_bytes(normalized,w)
                native_sha=sha(native)
                if expected_native:
                    assert native_sha==expected_native
                del native
            val, (fee,total,r), digest=g.check(w)
            gains=[g.G[(x-1)*g.n+y-1] for x,y in pairwise(w)]
            assert c==fee and total==g.Q+sum(gains) and h==digest
            rows[h]=dict(roles=Counter(),C=fee,r=r,g=total-g.Q,score=format(val,".24f"),
                         clipped=sum(max(0,s-95000) for s in gains),
                         binary=100000*sum(s>=95000 for s in gains))
            unique[h]=w
        if expected is not None:
            assert expected["legal"] and (expected["B"],expected["C"],expected["R_milli"],expected["G_milli"]) == (
                g.B,rows[h]["C"],rows[h]["r"],rows[h]["g"])
            assert expected["order_sha256"]==h and expected["score"]==rows[h]["score"]
        rows[h]["roles"][role]+=1
        order.append((role,identifier,h,clock))
        if isinstance(data,bytes):
            cache[data]=h
    assert rows, (name,excluded[:2])
    freq=Counter(e for w in unique.values() for e in pairwise(w))
    for h,w in unique.items():
        spare=[100000-g.G[(x-1)*g.n+y-1] for x,y in pairwise(w) if freq[x,y]==1]
        rows[h]["spare"]=[max(spare,default=0),sum(spare)]
    if ON_GRAPH is not None:
        ON_GRAPH(name,raw,unique,g)
    return dict(name=name,kind=kind,n=g.n,B=g.B,Q=g.Q,raw_sha=raw_sha,native_sha=native_sha,
                diagonal=fixes,readings=rows,order=order,excluded=excluded)


# Optional replay witnesses. No source records are written by default.
ON_GRAPH=None


def probes(archive):
    _,cases=h10_sources()
    hashes={x["path"]:x["sha256"] for x in csv.DictReader(
        read("evidence/structural-discovery/raw/archive_manifest.tsv").decode().splitlines(),delimiter="\t")}
    expected={x["case"]:x["native_sha"] for x in csv.DictReader(
        (OLD/"probes-graphs.tsv").read_text().splitlines(), delimiter="\t")}
    assert sha(archive.read_bytes())==PROBES_SHA
    with zipfile.ZipFile(archive) as z:
        def part(k):
            v=z.read(k)
            assert sha(v)==hashes[k]
            return v
        for case, named in probe_rows(cases, archive):
            meta=cases[case]
            raw=(ROOT/"build/given-routes/probes"/(case+".in")).read_bytes()
            assert sha(raw)==meta["sha256"]
            n=int(raw.split(b" ",1)[0])
            rows=[("REC",str(i),w,int(i),None)for i,(w,_)in named.items()]
            key=f'lossdata/{meta["id"]}'
            lt=part(key+".bin")
            for i,record in enumerate(struct.iter_unpack(f"<d{2*n}i",lt)):
                rows.extend([("past-A",str(i),record[1:n+1],None,None),
                             ("past-B",str(i),record[n+1:],None,None)])
            rows.append(("past-final",key+".out",part(key+".out"),None,None))
            yield collect(case,"probes",raw,rows,expected[case])


def panels(notes):
    files,manifest=archives()
    notes["packs"]=manifest
    physical=inputs(files)
    known={sha(b):case for case,b in physical.items() if case!="three-chambers"}
    groups=defaultdict(list)
    skipped=Counter()
    _,cases=dev_sources()
    for name, grid in dev_rows(cases):
        groups[name].extend(("fixed",key,word,None,bill)for key,(word,bill) in grid.items())
    tracked={x["case"]:x["native_sha"]for x in csv.DictReader(
        (OLD/"dev-graphs.tsv").read_text().splitlines(), delimiter="\t")}
    for path in (ROOT/PANEL).glob("*/raw.jsonl"):
        name=path.relative_to(ROOT).as_posix()
        if name in files:
            assert files[name]==path.read_bytes()
        files[name]=path.read_bytes()
    four={"ledger-ferry","quorum-head","color-ferry","folio-quay"}
    logs={}
    for path,body in sorted(files.items()):
        if not (path.startswith(PANEL) and path.endswith("/raw.jsonl")):
            continue
        source=path[len(PANEL):-len("/raw.jsonl")]
        logs[source]=sha(body)
        for i,line in enumerate(body.splitlines()):
            x=json.loads(line)
            if not isinstance(x,dict) or "output_sha256" not in x or "input_sha256" not in x:
                skipped["unmatched_schema"]+=1
                continue
            if x["input_sha256"] not in known:
                skipped["outside_input_list"]+=1
                continue
            name=known[x["input_sha256"]]
            ident=f"{source}/{i+1}"
            suffix=x["case"]+".b"+str(x["block"])+"."+x["arm"]+".out"
            key=path[:-len("raw.jsonl")]+suffix
            b=files.get(key)
            if b is None and (ROOT/key).is_file():
                b=read(key)
            if b is None:
                skipped["missing_stdout"]+=1
                continue
            assert sha(b)==x["output_sha256"] and x["checked"]["legal"]
            if source in {v+"-source-observers" for v in four}:
                for row in x["stderr"].splitlines():
                    tok=row.split()
                    if tok[0] not in {"QAWORD","FOLIOWORD","COLORWORD"} or tok[2] not in {"held","hold","U","parent"}:
                        continue
                    label={"hold":"H","held":"H","parent":"P","U":"U"}[tok[2]]
                    groups[name].append(("HPU",ident+"/"+tok[1]+label,tuple(map(int,tok[6:])),None,None))
            diagnostics=bool(x.get("stderr") or x.get("trace") or
                             any(t in (source+"-"+x["arm"]).lower()for t in ("observer","diagnostic","diagnose","counted")))
            kind="obs-end" if diagnostics else "clock-end"
            groups[name].append((kind,ident,b,x.get("time_started_utc"),x["checked"]))
    notes["ledger_sha"]=logs
    notes["omitted_raw"]=skipped
    for name,v in sorted(groups.items()):
        kind="dev" if name in tracked else "pressure"
        yield collect(name,kind,physical[name],v,tracked.get(name))


def legacy(notes):
    # Audit files explicitly tied to one of the self-generated workspaces by
    # the original family name. Local copies of inputs take precedence.
    script=read("evidence/interpolation/other-family/family.py")
    assert sha(script)=="9945702c5f0a3b7686363c30a1428bdDA783B404AD26CEC5E15A6FA84F8A14AD".lower()
    env={}
    exec(compile(script,"frozen-bench","exec"),env)
    names=env["names"]
    expected={f"bench{rep}-{kind}":(kind,287840+rep*100+i) for rep in range(6) for i,kind in enumerate(names)}
    regular=re.compile(r"(?<![a-zA-Z0-9])bench[0-5]-(?:"+"|".join(names)+")(?![a-zA-Z0-9])")
    tables={}
    for folder in ("ridgeDev","poolDev"):
        for record in json.loads((BUILD/"core13"/folder/"bank.json").read_bytes()):
            key=record["name"].removesuffix(".in")
            assert key not in tables
            tables[key]=(folder,record["sha256"])
    found=defaultdict(list)
    local_mismatch=Counter()
    def add(folder):
        for d,dirs,files in os.walk(folder):
            for file in files:
                if not file.endswith(".out"):
                    continue
                path=Path(d)/file
                if folder.name=="core13":
                    stem=file.split(".")[0]
                    if stem in tables and not file.endswith(".witness.out"):
                        found[stem].append(path)
                labels=regular.findall(file)
                if len(labels)==1:
                    found[labels[0]].append(path)
    for folder in sorted(BENCH_DIRS):
        add(BUILD/folder)
    for file in BUILD.glob("bench[0-5]-*.out"):
        label=file.name.split(".")[0]
        if label in expected:
            found[label].append(file)
    listed=set()
    for v in json.loads(gzip.decompress(read("evidence/interpolation/other-family/routes.json.gz"))):
        for arm,digest in v["raw_sha"].items():
            f=v["name"]+"."+arm+".out"
            assert sha((BUILD/f).read_bytes())==digest
            listed.add(f)
    for f,receipts in json.loads(gzip.decompress(read("evidence/receipt-audit/equal-work/frozen.json.gz")))["outputs"].items():
        assert sha((BUILD/f).read_bytes())==receipts["sha256"]
        listed.add(f)
    for name,paths in sorted(found.items()):
        if name in expected:
            label="bench"
            raw=(BUILD/(name+".in")).read_bytes()
            assert raw.replace(b"\r\n",b"\n")==env["family"](*expected[name]).encode("ascii")
        else:
            label,check=tables[name]
            raw=(BUILD/"core13"/label/(name+".in")).read_bytes()
            assert sha(raw)==check
        normalized=raw.replace(b"\r\n",b"\n")
        candidates=[]
        checked={}
        for path in sorted(paths):
            folder=path.parent
            while folder!=BUILD:
                other=folder/(name+".in")
                if other not in checked:
                    checked[other]=not other.is_file() or other.read_bytes().replace(b"\r\n",b"\n")==normalized
                if not checked[other]:
                    local_mismatch[name]+=1
                    break
                folder=folder.parent
            if folder!=BUILD:
                continue
            tag=label
            if label=="bench":
                tag=("archived" if path.name in listed else "root") if path.parent==BUILD else "label"
            candidates.append((tag,path.relative_to(BUILD).as_posix(),path,None,None))
        if candidates:
            yield collect(name,label,raw,candidates)
    notes["differing_local_input"]=local_mismatch


def capture(archive):
    notes={}
    data={}
    for stream in (probes(archive),panels(notes),legacy(notes)):
        for row in stream:
            name=row["name"]
            assert name not in data
            data[name]=row
            print(name,len(row["order"]),len(row["readings"]),len(row["excluded"]),flush=True)
    assert len({x["native_sha"]for x in data.values()})==len(data)
    return dict(notes=notes,graphs=data)


def encoded(obj):
    return (json.dumps(obj,sort_keys=True,separators=(",",":"))+"\n").encode()


if __name__=="__main__":
    import argparse
    p=argparse.ArgumentParser()
    p.add_argument("archive",type=Path)
    p.add_argument("--write",action="store_true")
    a=p.parse_args()
    output=encoded(capture(a.archive))
    dest=HERE/"bills.json.gz"
    if a.write:
        dest.write_bytes(gzip.compress(output,mtime=0))
    assert output==gzip.decompress(dest.read_bytes())
    print(dest.name,sha(dest.read_bytes()))
