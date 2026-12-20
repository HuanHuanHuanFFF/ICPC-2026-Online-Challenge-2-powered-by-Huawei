"""Portable fixed-word witnesses for actual historical, unmodified scores."""
import csv
import io
import json
import math
import random
import sys
from decimal import Decimal

from sample import BUILD,PANEL,read,archives,sha,encoded,word_bytes,Instance,native_bytes
from measure import writefile
from verify import load,Check
from physical import witness_inputs

SHOCK="shock-35001"
CLOUD="dev-risk-coupled-01"
LEGACY="bench0-corr"
TAGS={SHOCK:[153,8,22,90],CLOUD:[154,54,279],LEGACY:[267,24,269]}
K={SHOCK:60000000,CLOUD:60000000,LEGACY:42000000}
WEIGHTS={
    SHOCK:[80088728637577,80614448289396,26807538100688],
    CLOUD:[17670819010,9346430077],
    LEGACY:[13146965878864334,10820189181541495],
}


def shock_input():
    # Single development instance from the frozen self-authored landscape.py.
    # Calls for parameters unused by the needle family keep the original RNG order.
    n=480
    gen=random.Random("landscape-13-shock:35001")
    r,u=gen.randrange,gen.random
    order=list(range(n))
    gen.shuffle(order)
    length=initial=r(8000,190000)
    cost=0
    jobs=[None]*n
    windows=[None]*n
    for i,x in enumerate(order):
        r(3000,47000)
        r(300,9600)
        out=r(150,6000) if u()<.63 else r(28000,50001)
        price=r(200,1200) if u()<.57 else r(4100,10001)
        extra=r(200,9800)
        jobs[x]=(r(20000,94000)/1000,out,price,extra)
        cost+=price*length+extra*out
        length+=out
        windows[x]=(1,n) if u()<.083 else (max(1,i+1-r(43,131)),min(n,i+1+r(43,131)))
    edges=set()
    while len(edges)<320:
        i,j=sorted(gen.sample(range(n),2))
        edges.add((order[i]+1,order[j]+1))
    for _ in range(n*2):
        r(16)
    for _ in range(n*5):
        u()
    gains,risks=[],[]
    for i in range(n):
        a,b=[],[]
        for j in range(n):
            x,y=u(),u()
            gain=.14+.25*x+.60*(u()<.022)
            a.append(0 if i==j else round(gain*100,3))
            b.append(0 if i==j else round(.12+.66*y,3))
        gains.append(a)
        risks.append(b)
    rows=[(n,initial,math.ceil(1.08*cost)),*jobs,*gains,*risks,(len(edges),),*sorted(edges),*windows]
    return ("\n".join(" ".join(map(str,x))for x in rows)+"\n").encode()


def fresh(graphs):
    bank=BUILD/"core13/ridgeDev/shock-35001.in"
    assert bank.read_bytes()==shock_input()
    generator=read("build/pre-split/AutoCP/experiments/core13/landscape.py")
    assert sha(generator)=="9864d8e51d660d1eaa836384f8fe952f251d851a097f0e85a203f23388c1cbc4"
    record=graphs[SHOCK]
    words=[]
    csvs={}
    receipts={}
    for i,digest in enumerate(sorted(record["readings"])):
        _,loc,_,_=next(x for x in record["order"] if x[2]==digest)
        path=BUILD/loc
        w=list(map(int,path.read_bytes().split()))
        assert sha(word_bytes(w))==digest
        words.append(w)
        if i in TAGS[SHOCK]:
            table=path.parent/"table.csv"
            text=table.read_bytes()
            csvs[path.parent.name]=sha(text)
            selected=[x for x in csv.DictReader(io.StringIO(text.decode()))
                      if x["case"]==SHOCK and x["mode"]==path.name.split(".")[-2]]
            assert len(selected)==1
            receipts[i]=dict(path=loc,row=selected[0])
    return dict(words=words,csv=csvs,receipts=receipts,source_sha=sha(generator))


def check_receipts(doc):
    files,_=archives()
    out=[]
    for i in TAGS[CLOUD]:
        digest=sorted(doc["readings"])[i]
        source,= [x for x in doc["order"] if x[2]==digest]
        panel,j=source[1].split("/")
        base=PANEL+panel+"/"
        def get(s):
            return files[base+s] if base+s in files else read(base+s)
        raw,settings=get("raw.jsonl"),get("plan.json")
        row=json.loads(raw.splitlines()[int(j)-1])
        plan=json.loads(settings)
        assert row["checked"]["order_sha256"]==digest and row["scored"]==doc["readings"][digest]["score"]
        assert plan["arms"][row["arm"]]["source_sha256"]==row["source_sha256"]
        item={k:row[k]for k in ("case","arm","source_sha256","time_started_utc","cpu_ms","output_sha256")}
        item.update(panel=panel,line=int(j),plan_sha=sha(settings),log_sha=sha(raw))
        out.append(item)
    return out


def local_sources(graphs):
    old=BUILD/"market13/fullwaiver.csv"
    log=old.read_bytes()
    matches={}
    for line in csv.DictReader(io.StringIO(log.decode())):
        if line["name"]!="bench2-sparse":
            continue
        loc="market13/fullwaiver/bench2-sparse."+line["round"]+"."+line["mode"]+".out"
        data=(BUILD/loc).read_bytes()
        word=sha(word_bytes(tuple(map(int,data.split()))))
        k=sorted(graphs["bench2-sparse"]["readings"]).index(word)
        assert k not in matches
        matches[k]=dict(path=loc,reading=line,file_sha=sha(data))
    return dict(market_csv=sha(log),market_rows=matches,reads=check_receipts(graphs[CLOUD]))


def verify_sources(bills,sources):
    graphs=bills["graphs"]
    stamp=graphs[CLOUD]
    for i,location in zip(TAGS[CLOUD],sources["reads"],strict=True):
        digest=sorted(stamp["readings"])[i]
        assert location["case"]==CLOUD and digest==location["output_sha256"]
        assert bills["notes"]["ledger_sha"][location["panel"]]==location["log_sha"]
        assert any(x[1]==location["panel"]+"/"+str(location["line"]) and x[2]==digest for x in stamp["order"])
    row=graphs["bench2-sparse"]
    assert {"1","2","13","14"}<=sources["market_rows"].keys()
    for k,z in sources["market_rows"].items():
        digest=sorted(row["readings"])[int(k)]
        assert any(x[1]==z["path"] and x[2]==digest for x in row["order"])
        v=row["readings"][digest]
        actual=z["reading"]
        assert actual["valid"]=="1" and actual["name"]==row["name"]
        assert (int(actual["cost"]),1000*Decimal(actual["gain"]),1000*Decimal(actual["risk"]))==(v["C"],v["g"],v["r"])
        assert abs(Decimal(actual["points"])-Decimal(v["score"]))<=Decimal("5.1e-11")


def main():
    bills=load("bills.json.gz")
    graphs=bills["graphs"]
    if "--local" in sys.argv:
        writefile("shock.json.gz",encoded(fresh(graphs)))
        writefile("receipts.json",(json.dumps(local_sources(graphs),indent=2,sort_keys=True)+"\n").encode())
    sources=load("receipts.json")
    verify_sources(bills,sources)
    frozen=load("shock.json.gz")
    words=load("words.json.gz")
    words[SHOCK]=frozen["words"]
    raw={k:b for k,b in witness_inputs()if k in TAGS}
    raw[SHOCK]=shock_input()
    report={}
    for name,ids in TAGS.items():
        graph=graphs[name]
        native,corrected=native_bytes(raw[name],words[name][0])
        assert sha(native)==graph["native_sha"]
        g=Instance(native)
        a=Check(graph)
        assert len(words[name])==len(a.digests)
        for i,w in enumerate(words[name]):
            value,(c,h,r),digest=g.check(w)
            assert digest==a.digests[i] and (c,h-g.Q,r)==(a.C[i],a.G[i],a.R[i])
            assert format(value,".24f")==a.items[i]["score"]
            if name==SHOCK and i in ids:
                earlier=frozen["receipts"][str(i)]["row"]["finish"]
                assert abs(value-Decimal(earlier))<=Decimal("5.1e-11")
        w=ids[0]
        y=max(ids[1:],key=lambda t:Decimal(a.items[t]["score"]))
        assert all(a.compare(a.Q,a.G,w,t)>0 for t in ids[1:])
        assert all(a.compare(a.Q,a.G,y,t)>=0 for t in ids[1:])
        cert={"excluded":[[j,v]for j,v in zip(ids[1:],WEIGHTS[name])]}
        a.proof(a.G,ids,w,cert,"fixed" if name==LEGACY else "full")
        assert all((a.G[y]-a.G[t])*500000*g.B>K[name]*(a.D[y]-a.D[t]) for t in ids if t!=y)
        def weighted(v):
            return sum(m*(v[i]-v[w])for i,m in cert["excluded"])
        def line(i):
            return dict(id=i,word=a.digests[i],G=a.G[i],C=a.C[i],r=a.R[i],score=a.items[i]["score"])
        report[name]=dict(rows=[line(t)for t in ids],normalization=[g.Q,g.B],k=K[name],highest_visible=y,
                          certificate=cert,weighted_changes=[weighted(v)for v in (a.G,a.C,a.R,a.D)],
                          original_diagonal_changes=corrected,
                          gap=[str(v)for v in a.difference(a.Q,a.G,w,y)])
        print(name,len(a.digests),ids,float(a.difference(a.Q,a.G,w,y)[0]))
    report[CLOUD]["reads"]=sources["reads"]
    writefile("natural.json",(json.dumps(report,indent=2,sort_keys=True)+"\n").encode())


if __name__=="__main__":
    main()
