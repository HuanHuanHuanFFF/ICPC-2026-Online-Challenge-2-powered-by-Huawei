"""Observed positive-price visibility, and common-quality sensitivity on the same finite menus."""
from collections import Counter, defaultdict
from fractions import Fraction as F
from datetime import datetime
import gzip
import json
import sys

from sample import HERE,encoded,sha
from prices import Menu,attach,PREC

SUBSETS={
    "all":None,
    "pinned":{"REC","past-A","past-B","past-final","fixed","HPU","clock-end","obs-end","archived"},
    "no_internal":{"REC","past-final","clock-end","archived","root","label","ridgeDev","poolDev"},
    "REC":{"REC"},
    "past":{"past-A","past-B","past-final"},
    "fixed":{"fixed"},
    "HPU":{"HPU"},
    "clock-end":{"clock-end"},
    "obs-end":{"obs-end"},
    "archived":{"archived"},
    "root":{"archived","root"},
    "label":{"label"},
    "ridgeDev":{"ridgeDev"},
    "poolDev":{"poolDev"},
}


def sample():
    data=json.loads(gzip.decompress((HERE/"bills.json.gz").read_bytes()))
    return {k:attach(v) for k,v in data["graphs"].items()}


def members(row,tag):
    which=SUBSETS[tag]
    return [i for i,x in enumerate(row["records"]) if which is None or not which.isdisjoint(x["roles"])]


def score(menu,q,i):
    num=100*(q+menu.g[i])
    den=(q+100000*(menu.n-1))*PREC
    low,high=menu.eg[i]
    return F(num*low,den),F(num*high,den)


def difference(menu,q,champ,visible):
    if (menu.g[champ],menu.d[champ])==(menu.g[visible],menu.d[visible]) or q+menu.g[champ]==0:
        return F(0),F(0)
    p,r=score(menu,q,champ)
    u,v=score(menu,q,visible)
    assert p>v
    return p-v,r-u


def interval(pair):
    unit=10**21
    a,b=pair
    def fmt(z):
        return f"{z//unit}.{z%unit:021d}"
    return [fmt(a.numerator*unit//a.denominator),fmt(-((-b.numerator*unit)//b.denominator))]


def native(menu):
    x=menu.actual()
    w=x["top"][0]
    for j,key in enumerate(("fixed","full"),1):
        x[key+"_loss"]=interval(difference(menu,menu.q,w,x["top"][j]))
    if x["tangent"] is False:
        h=menu.q+menu.g[w]
        t={j:menu.g[j]*menu.b-menu.d[j]*h for j in menu.ids}
        maximum=max(t.values())
        tied=[i for i in menu.ids if t[i]==maximum]
        chosen=max(tied,key=lambda i:score(menu,menu.q,i)[0])
        x["tangent_choice"]=chosen
        x["tangent_loss"]=interval(difference(menu,menu.q,w,chosen))
    return x


def sweep(menu):
    runs=menu.runs()
    result=dict(runs=runs)
    for index,key in enumerate(("fixed","full"),1):
        count=0
        peak=(F(0), F(0))
        at=None
        for l,r,ids in runs:
            a,b=ids[0],ids[index]
            if (menu.g[a],menu.d[a])==(menu.g[b],menu.d[b]):
                continue
            count+=r-l+1
            for j in {l,r}:
                d=difference(menu,j*menu.n,a,b)
                if d[0]>peak[0]:
                    peak=d
                    at=j
        result[key]=dict(missed_settings=count,peak=interval(peak),at=at)
    return result


def orders(row,role):
    points=[t for t in row["order"] if t[0]==role]
    points.sort(key=lambda x: x[3] if role=="REC" else datetime.fromisoformat(x[3]))
    assert len({t[3]for t in points})==len(points)
    byhash={h:i for i,h in enumerate(row["digests"])}
    return [byhash[t[2]]for t in points]


def prefixes(row,role):
    seen=set()
    data=[]
    for p,j in enumerate(orders(row,role),1):
        if j in seen:
            continue
        seen.add(j)
        if len(seen)<3:
            continue
        m=Menu(row,sorted(seen))
        x=native(m)
        data.append(dict(step=p,choices=len(seen),result=x,cert=m.cert))
    return data


def materialize(graphs):
    output={}
    for name,row in graphs.items():
        groups={}
        for key in SUBSETS:
            ids=members(row,key)
            if not ids:
                continue
            menu=Menu(row,ids)
            item={"n":len(ids),"actual":native(menu)}
            if key in ("all","pinned","clock-end","REC","fixed","HPU","archived","root","ridgeDev","poolDev"):
                item["sweep"]=sweep(menu)
            item["cert"]=menu.cert
            groups[key]=item
        for transformation in ("clipped","binary"):
            menu=Menu(row,members(row,"all"),transformation)
            groups[transformation]=dict(sweep=sweep(menu),actual=native(menu),cert=menu.cert,n=len(menu.ids))
        output[name]=dict(groups=groups,prefixes={k:prefixes(row,k)for k in ("REC","clock-end") if k in groups})
    return output


def overview(entries):
    out=Counter()
    for item in entries:
        out["graphs"]+=1
        out["words"]+=item["n"]
        x=item["actual"]
        out["champions"]+=len(x["champions"])
        out["tied"]+=len(x["champions"])>1
        out["tangent_miss"]+=x["tangent"] is False
        for k in ("fixed","full"):
            out[k+"_miss"]+=not x["hit"][k]
            out[k+"_invisible_champions"]+=len(x["champions"])-len(x["hit"][k])
            if "sweep" in item:
                y=item["sweep"][k]
                out[k+"_sweep_menus"]+=y["missed_settings"]>0
                out[k+"_sweep_settings"]+=y["missed_settings"]
    return dict(out)


def summarize(graphs,output):
    groups=defaultdict(list)
    events=[]
    prefixes=defaultdict(list)
    for name,row in output.items():
        for tag,d in row["groups"].items():
            groups[tag].append(d)
            if tag=="all":
                groups["family-"+graphs[name]["kind"]].append(d)
            if "sweep" in d and d["sweep"]["fixed"]["missed_settings"] or not d["actual"]["hit"]["fixed"]:
                events.append(dict(graph=name,menu=tag,raw=d["actual"],
                                   sweep=d.get("sweep",{})))
        for tag,entries in row["prefixes"].items():
            for d in entries:
                prefixes[tag].append(dict(graph=name,n=d["choices"],actual=d["result"],step=d["step"]))
    return dict(summary={tag:overview(sub)for tag,sub in groups.items()},
                by_minimum={tag:{str(r):overview([x for x in groups[tag]if x["n"]>=r])
                               for r in (3,10,30,100)}for tag in ("all","pinned","no_internal")},
                exceptions=events, prefix={tag:overview(sub)for tag,sub in prefixes.items()},
                prefix_misses={tag:[x for x in sub if not x["actual"]["hit"]["fixed"]]
                               for tag,sub in prefixes.items()})


def writefile(name,body):
    path=HERE/name
    if "--write" in sys.argv:
        path.write_bytes(gzip.compress(body,mtime=0) if name.endswith(".gz") else body)
    output=path.read_bytes()
    assert (gzip.decompress(output) if name.endswith(".gz") else output)==body,name
    print(name,sha(output))


if __name__=="__main__":
    graphs=sample()
    measured=materialize(graphs)
    result=summarize(graphs,measured)
    writefile("measurements.json.gz",encoded(measured))
    writefile("summary.json",(json.dumps(result,sort_keys=True,indent=2)+"\n").encode())
    print(result["summary"]["all"],result["prefix"])
