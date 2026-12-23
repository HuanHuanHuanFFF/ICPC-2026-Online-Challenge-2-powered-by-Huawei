"""Descriptive comparisons of frozen labels only. No resampling or score perturbation."""
from collections import Counter,defaultdict
from decimal import Decimal as D
from fractions import Fraction as F
from itertools import combinations
from statistics import median

from validate import HERE,OTHER,table
from response import interval,narrow,source_split,witness


def observations():
    cross=HERE.parent/"crosscheck"
    events=[]
    def append(v,a,b,group,code,series,key):
        x,y=D(v["start"]),D(v["end"])
        loss=D(v["depth"] if "depth" in v else v["real_r"])
        gap=abs(x-y)
        grade=sum(gap>=D(q) for q in (".01",".1","1"))
        k,m=int(v["k"]),int(v["seams"])
        name=v.get("case",v.get("name"))
        family=name.split("-")[1] if group=="new" else name.rsplit("-",1)[0]
        events.append(dict(tag=group,name=name,family=family,arm=code,series=series,key=key,
                           a=a,b=b,x=x,y=y,reverse=int(x>y),same=int(a==b),gap=gap,
                           relative=abs(x.ln()-y.ln()),bin=grade,k=k,seams=m,dip=int(loss>0),depth=loss))
    for v,w in zip(table(cross/"physical.tsv"),table(cross/"pairs.tsv"),strict=True):
        for k in ("pair","case","arm","index","k","seams","real_r"):
            assert v[k]==w[k],k
        append(v,w["A"],w["B"],"old",v["arm"],v["arm"],v["index"])
    for v in table(cross/"holdout.tsv"):
        append(v,v["source"],v["target"],"old",v["member"],v["member"],
               "/".join(v[k] for k in ["panel","arm","stage"]))
    for v,w in zip(table(OTHER/"calibration.tsv"),table(OTHER/"structure.tsv"),strict=True):
        assert (v["name"],v["kind"])==(w["case"],w["pair"])
        append(v,w["left"],w["right"],"new",v["kind"][0],v["kind"],v["kind"])
    assert len(events)==943
    return events


def group(rows,key):
    bins=defaultdict(list)
    for x in rows:
        bins[key(x)].append(x)
    return bins


def count(rows):
    return sum(x["dip"] for x in rows)


def rate(rows):
    return F(count(rows),len(rows))


def average(q):
    return sum(q,F(0))/len(q) if q else None


def describe(rows):
    touch=[x for x in rows if x["seams"]]
    return dict(total=len(rows),cases=len({x["name"] for x in touch}),seams=len(touch),dips=count(touch),
                all_dips=count(rows),same=sum(x["same"]for x in rows),reverse=sum(x["reverse"]for x in rows),
                median_gap=str(median(x["gap"] for x in touch)) if touch else None,
                bins=[[count(q),len(q)] for q in [[x for x in touch if x["bin"]==v]for v in range(4)]])


def standardize(a,b,key):
    x,y=group(a,key),group(b,key)
    support=sorted(set(x)&set(y))
    sample_a=sum(len(x[s])for s in support)
    sample_b=sum(len(y[s])for s in support)
    moved=sum(len(y[s])*rate(x[s])for s in support)
    seen=sum(count(y[s]) for s in support)
    differences={k:rate(x[k])-rate(y[k]) for k in support}
    return dict(groups=len(support),included=[sample_a,sample_b],
                target_weighted_difference=float((moved-seen)/sample_b) if sample_b else None,
                target_rate_if_extrapolated=[float(moved/len(b)),float((moved+len(b)-sample_b)/len(b))],
                equal_group_difference=float(average(list(differences.values()))) if support else None,
                positive=sum(v>0 for v in differences.values()),negative=sum(v<0 for v in differences.values()),
                cells=[dict(level=k,A=[count(x[k]),len(x[k])],B=[count(y[k]),len(y[k])])for k in support])


def four_strata(x):
    return x["k"]>=3,x["seams"]>=2


def joint_bin(x):
    return (x["bin"], *four_strata(x))


def paired_inputs(s,z):
    out={}
    for feat,key in [("same_input",lambda x:x["name"]),
                     ("same_input_and_gap",lambda x:(x["name"],x["bin"])),
                     ("same_family_and_gap",lambda x:(x["family"],x["bin"])),
                     ("same_input_gap_structure",lambda x:(x["name"],*joint_bin(x)))]:
        d=standardize(s,z,key)
        xs,ys=group(s,key),group(z,key)
        pairs=[(p,q)for v in sorted(set(xs)&set(ys)) for p in xs[v]for q in ys[v]]
        d["pair_counts"]=[sum(p["dip"]==i and q["dip"]==j for p,q in pairs)
                           for i,j in [(1,0),(0,1),(1,1),(0,0)]]
        unit="family" if feat=="same_family_and_gap" else "name"
        group_diffs=defaultdict(list)
        for v in sorted(set(xs)&set(ys)):
            group_diffs[xs[v][0][unit]].append(rate(xs[v])-rate(ys[v]))
        d["unit"]=unit
        d["units"]=len(group_diffs)
        d["equal_unit_after_matching"]=float(average([average(v)for v in group_diffs.values()]))
        d["same_units_before_matching"]=float(average([
            rate([x for x in s if x[unit]==name])-rate([x for x in z if x[unit]==name])
            for name in group_diffs]))
        out[feat]=d
    return out


def inversions(rows):
    counts=Counter()
    examples=[]
    for group_rows in group(rows,lambda x:(x["name"],x["arm"])).values():
        for x,y in combinations(sorted(group_rows,key=lambda x:x["gap"]),2):
            if x["dip"]==y["dip"] or x["gap"]==y["gap"]:
                continue
            same=(x["k"],x["seams"])==(y["k"],y["seams"])
            common=bool({x["a"],x["b"]}&{y["a"],y["b"]})
            for label,test in [("all",True),("common",common),("structure",same),("both",common and same)]:
                if test:
                    counts[label+"_contrasts"]+=1
                    counts[label+"_contradictions"]+=int(not x["dip"])
            if not x["dip"] and (x["tag"]=="new" or common and same):
                examples.append([x,y])
    return dict(counts=dict(counts),examples=examples)


def components(rows):
    adj=defaultdict(set)
    for v in rows:
        a,b="input "+v["name"],"label "+v["arm"]
        adj[a].add(b)
        adj[b].add(a)
    left=set(adj)
    out=[]
    while left:
        pending={min(left)}
        connected=set()
        while pending:
            t=pending.pop()
            if t not in left:
                continue
            connected.add(t)
            left.remove(t)
            pending.update(adj[t])
        out.append(dict(arms=sorted(x[6:] for x in connected if x.startswith("label ")),
                        cases=sorted(x[6:] for x in connected if x.startswith("input "))))
    return out


def audit():
    events=observations()
    rows=[x for x in events if x["seams"]]
    old,new=([x for x in rows if x["tag"]==g]for g in ("old","new"))
    s,z=([x for x in new if x["arm"]==g]for g in ("S","Z"))
    assert (len(old),count(old),len(s),count(s),len(z),count(z))==(381,347,43,20,47,7)
    seen={}
    for x in rows:
        k=x["name"],frozenset((x["a"],x["b"]))
        if k in seen:
            prior=seen[k]
            assert x["gap"]==prior["gap"] and x["dip"]==prior["dip"]
        seen[k]=x
    dedup=[x for x in seen.values() if x["tag"]=="old"]
    fits={}
    for label,a,b in [("old_new",old,new),("old_S",old,s),("old_Z",old,z),("S_Z",s,z),
                      ("deduplicated_new",dedup,new)]:
        fits[label]=dict(gap=interval(a,b),gap_strata=interval(a,b,"gap",four_strata),
                         log_gap=interval(a,b,"relative"),log_strata=interval(a,b,"relative",four_strata),
                         bins=standardize(a,b,lambda x:x["bin"]),structured=standardize(a,b,joint_bin))
    return dict(by_arm={k:describe(v)for k,v in group(events,lambda x:x["arm"]).items()},
                by_series={k:describe(v)for k,v in group(events,lambda x:x["series"]).items()},
                by_tag={k:describe(v)for k,v in group(events,lambda x:x["tag"]).items()},
                by_bench={k:describe(v)for k,v in group([u for u in events if u["tag"]=="new"],
                          lambda x:x["name"][:6]+"-"+x["arm"]).items()},
                old_unique=describe(dedup),components=components(rows),aggregate=witness([old,s,z]),
                first_two_bins={k:narrow(a,b) for k,a,b in (("old_new",old,new),("old_S",old,s),
                                                            ("unique_new",dedup,new),("unique_S",dedup,s))},
                source_split=source_split(new),comparisons=fits,
                paired=paired_inputs(s,z),by_input_interval=interval(s,z,"gap",lambda x:x["name"]),
                inversions=dict(old=inversions(old),new=inversions(new)))
