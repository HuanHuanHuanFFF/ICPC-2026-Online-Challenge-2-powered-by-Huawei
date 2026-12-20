"""Frozen reads only. No binary loading, solver execution, compilation or graph writes."""
from pathlib import Path
from datetime import datetime, timezone
from decimal import Decimal as D
import csv
import gzip
import hashlib
import io
import json
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BUILD = ROOT/"build/cf2291"
GENERATOR = ROOT/"evidence/interpolation/other-family/family.py"
sys.path.insert(0,str(ROOT/"evidence/interpolation/selection"))
from validate import graph

TREATMENTS = ("ctrl","warmCtrl")
BASE = "one45"
ARMS = {"bench0":("warm60","warm80","slow45"), "bench23":("v4","one34","three45")}
PANEL = ("factorial","ctrlcheck","heat_scan","control_scan","chain_v41")
PROGRAMS = sorted({*TREATMENTS,BASE,*ARMS["bench0"],*ARMS["bench23"]})


def sha(b):
    return hashlib.sha256(b).hexdigest()


def freeze():
    # Only the original, prelisted schedule files enter. Keep raw bytes of the
    # input digests, stdout and CSV measurements, never the old executables.
    csvs, sources, inputs, outputs = {},{},{},{}
    def info(p):
        raw=p.read_bytes()
        return dict(path=p.relative_to(ROOT).as_posix(), sha256=sha(raw), bytes=len(raw),mtime_ns=p.stat().st_mtime_ns)
    for name in ("test_v4.py","factorial.py","control.py","thermal.py"):
        sources[name]=info(BUILD/name)
    for name in PROGRAMS:
        cpp=(ROOT/"build/pre-split/AutoCP/CF2291A-Legacy-Start-Unknown-V4.cpp" if name=="v4"
             else BUILD/(name+".cpp"))
        s=cpp.read_text(encoding="utf-8")
        code=s[s.index("namespace input {"):s.index("void enumerate(")]
        assert "using Timer = chrono::steady_clock;" in s
        assert "const auto startTime = Timer::now();" in s
        assert "timeLimit = min(4.20, 0.40 + 0.034 * n);" in s
        assert "uint64_t seed = 0x7fe32b81491a35d9ULL;" in s
        sources[name+".cpp"]=dict(**info(cpp),reader_sha=sha(code.encode()))
        sources[name+".exe"]=info(BUILD/(name+".exe"))
    assert len({v["reader_sha"] for v in sources.values() if "reader_sha" in v})==1
    for name in PANEL:
        path=BUILD/(name+".csv")
        csvs[name]=dict(**info(path), text=path.read_bytes().decode("ascii"))
    temp = dict(csv=csvs,sources=sources,inputs=inputs,outputs=outputs)
    for group,case,values in enumerate_rows(temp):
        inputs[case]=info(BUILD/(case+".in"))
        for _,tag,_,_ in values:
            file=case+"."+tag+".out"
            path=BUILD/file
            outputs[file]=dict(**info(path),data=path.read_bytes().decode("ascii"))
    assert len(inputs)==36 and len(outputs)==252
    return temp


def enumerate_rows(obj):
    byname={}
    for n in PANEL:
        rec=obj["csv"][n]
        assert sha(rec["text"].encode("ascii"))==rec["sha256"]
        rows=list(csv.DictReader(io.StringIO(rec["text"])))
        byname[n]={x["name"]:x for x in rows}
        assert len(byname[n])==len(rows)
    assert set(byname["factorial"])==set(byname["ctrlcheck"])
    assert set(byname["heat_scan"])==set(byname["control_scan"])
    for group in ARMS:
        main=group=="bench23"
        early,late,last=("factorial","ctrlcheck","ctrlcheck") if main else ("heat_scan","control_scan","chain_v41")
        early_ext,late_ext,ref_ext=("_freshFact","_ctrlcheck","_ctrlcheck") if main else ("","","_chain_v41")
        sec="_t" if main else "_sec"
        for case in sorted(byname[early]):
            assert case.startswith(("bench2-","bench3-") if main else "bench0-")
            a,b,c=[byname[key][case] for key in (early,late,last)]
            visits=[(name,name+early_ext,a[name],a[name+sec]) for name in ARMS[group]]
            visits.append(("B1",BASE+early_ext,a[BASE],a[BASE+sec]))
            visits.append(("B2",BASE+ref_ext,c[BASE],c[BASE+"_sec"]))
            visits.extend((name,name+late_ext,b[name],b[name+"_sec"]) for name in TREATMENTS)
            if not main:
                assert b[BASE]==a[BASE]
                visits.append(("cache",BASE,b[BASE],b[BASE+"_sec"]))
            yield group,case,visits


def checked(obj):
    generator=GENERATOR.read_bytes()
    assert sha(generator)=="9945702c5f0a3b7686363c30a1428bdda783b404ad26cec5e15a6fa84f8a14ad"
    ctx={}
    exec(compile(generator,"frozen-family","exec"),ctx)
    rows=[]
    for group,case,visits in enumerate_rows(obj):
        bench,kind=case.split("-")
        seed=287840+100*int(bench[5])+ctx["names"].index(kind)
        raw=ctx["family"](kind,seed).encode("ascii")
        reference=obj["inputs"][case]
        if sha(raw)!=reference["sha256"]:
            raw=raw.replace(b"\n",b"\r\n")
        assert sha(raw)==reference["sha256"]
        g=graph(raw)
        assert g.n>=140
        scores,timing,end={}, {}, {}
        for key,filename,display,seconds in visits:
            raw=obj["outputs"][case+"."+filename+".out"]
            assert sha(raw["data"].encode("ascii"))==raw["sha256"]
            assert all(v.isdigit() for v in raw["data"].split())
            route=tuple(map(int,raw["data"].split()))
            value,_,_=g.check(route)
            assert abs(value-D(display))<=D("5.1e-11")
            end[key]=raw["mtime_ns"]
            timing[key]=D(seconds)
            scores[key]=value
        if "cache" in scores:
            assert scores["cache"]==scores["B1"] and timing["cache"]<D(".002")
        assert all(D("4.2")<=v<D("4.4") for k,v in timing.items() if k!="cache")
        rows.append(dict(group=group,case=case,family=kind,n=g.n,seed=seed,
                         scores=scores,seconds=timing,output_ns=end))
    assert len(rows)==36 and len({x["case"]for x in rows})==36
    return rows


def timing_report(rows, obj):
    def fmt(stamp):
        return datetime.fromtimestamp(stamp/1e9,timezone.utc).isoformat()
    answer={}
    for group,arms in ARMS.items():
        u=[r for r in rows if r["group"]==group]
        finish=[max(x["output_ns"][k]for k in (*arms,"B1")) for x in u]
        begin=[min(x["output_ns"][k]-int(x["seconds"][k]*10**9)for k in TREATMENTS)for x in u]
        b2=[x["output_ns"]["B2"]for x in u]
        gap=sorted((s-t)/1e9 for s,t in zip(begin,finish))
        answer[group]=dict(n=len(u),first_late_start_proxy_utc=fmt(min(begin)),
                           last_early_end_utc=fmt(max(finish)),global_gap_proxy_s=(min(begin)-max(finish))/1e9,
                           minimum_same_graph_gap_proxy_s=min(gap),earliest_B2_end_utc=fmt(min(b2)),
                           latest_Y_end_utc=fmt(max(x["output_ns"][k] for x in u for k in TREATMENTS)),
                           seconds_range={k:[str(min(x["seconds"][k]for x in u)),
                                             str(max(x["seconds"][k]for x in u))]for k in u[0]["seconds"]})
    answer["reader_sha"]=obj["sources"]["one45.cpp"]["reader_sha"]
    answer["one45_exe_sha_now"]=obj["sources"]["one45.exe"]["sha256"]
    return answer
