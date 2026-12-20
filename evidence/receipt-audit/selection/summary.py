"""Rule-specific summaries. Rows are repeated views of the same histories."""
from math import sqrt
from statistics import mean


def clusters(rows):
    return {k:[r for r in rows if r["case"]==k] for k in sorted({r["case"] for r in rows})}


def effects(x):
    s = sum(p["excess"] for p in x)
    n = sum(p["n"] for p in x)
    return dict(n=n, short=sum(p["observed"] for p in x), excess=s, per_pair=s/len(x), rate=100*s/n,
                axis_rate=100*sum(p["excess_axis"] for p in x)/n)


def paired(rows, p, indices):
    cases = clusters(rows)
    def side(group):
        return {key:effects([p[fn(x)] for x in group]) for key,fn in indices.items()}
    by = {name:side(group) for name,group in cases.items()}
    first, last = list(indices)[0],list(indices)[-1]
    def average(key,measure):
        return mean(x[key][measure] for x in by.values())
    diff = {name:x[first]["rate"]-x[last]["rate"] for name,x in by.items()}
    off = [mean(v for key,v in diff.items() if key!=omit) for omit in diff] if len(diff)>1 else []
    summary = {k:dict(**side(rows)[k], graph_rate=average(k,"rate"), graph_per_pair=average(k,"per_pair"),
                      graph_axis=average(k,"axis_rate"), positive=sum(x[k]["rate"]>0 for x in by.values()))
               for k in indices}
    return dict(pairs=len(rows), graphs=len(cases), cells=summary, delta=mean(diff.values()),
                delta_axis=summary[first]["graph_axis"]-summary[last]["graph_axis"],
                delta_per_pair=summary[first]["graph_per_pair"]-summary[last]["graph_per_pair"],
                positive=sum(v>0 for v in diff.values()), negative=sum(v<0 for v in diff.values()),
                leave_graph_out=[min(off),max(off)] if off else [], graph_deltas=diff)


def summaries(rows,p):
    result = {}
    def record(key,z):
        if not z:
            result[key] = None
            return
        detail = paired(z,p,{"recent":lambda x:x["recent"], "control":lambda x:x["control"]})
        result[key] = dict(**detail, identical_short=sum(x["common"] for x in z),
                           equal_shape=sum(x["equal_shape"] for x in z))
    for mode in ("nearest","lag2","older3"):
        z = [x for x in rows if x.get("gap_rule")==mode]
        record(mode+"_all",z)
        record(mode+"_matched",[x for x in z if x["near"]])
        record(mode+"_same_n",[x for x in z if x["equal_n"]])
        record(mode+"_no_final",[x for x in z if x["near"] and not x["final_only"]])
    for arm in ("discard","active","both"):
        z = [x for x in rows if "gap_rule" not in x and (arm=="both" or x["arm"]==arm)]
        record(arm+"_all",z)
        record(arm+"_matched",[x for x in z if x["near"]])
        record(arm+"_same_n",[x for x in z if x["equal_n"]])
    return result


KEYS = ("UU","PU","UP","PP","common","physical","protected")


def joint(z,p):
    totals = {}
    for index,k in enumerate(KEYS):
        def data(row):
            return row[k] if index>=4 else p[row["indices"][index]]["observed"]
        def expected(row):
            return row["joint_sum"][index]/row["accepted"]
        def var(row):
            if row["union"]<=8:
                return 0.0
            n = row["accepted"]
            return (row["joint_sq"][index]/n-expected(row)**2)/(n-1)
        observed = sum(data(row) for row in z)
        baseline = sum(expected(row) for row in z)
        by = {name:sum(data(row)-expected(row) for row in group) for name,group in clusters(z).items()}
        totals[k] = dict(observed=observed,expected=baseline,excess=observed-baseline,
                         se=sqrt(sum(var(row) for row in z)), positive_graphs=sum(t>0 for t in by.values()))
    return dict(cells=totals, accepted=sum(r["accepted"] for r in z), attempts=sum(r["trials"] for r in z),
                capped=sum(r["trials"]==1048576 for r in z), minimum_accepted=min(r["accepted"] for r in z))


def crossed(rows,p):
    out = {}
    def record(name,z):
        if not z:
            out[name]=None
            return
        base = paired(z,p,{k:(lambda x, j=j:x["indices"][j]) for j,k in enumerate(KEYS[:4])})
        counts = {k:sum(x[k] for x in z) for k in ("source_overlap","target_overlap","both_overlap",
                                                 "common","physical","protected")}
        if all(x["matched"] for x in z):
            base["joint"]=joint(z,p)
        out[name]=dict(**base,**counts)
    for arm in ("discard","active","both"):
        z = [x for x in rows if arm=="both" or x["arm"]==arm]
        record(arm+"_all",z)
        z = [x for x in z if x["matched"]]
        record(arm+"_matched",z)
        record(arm+"_strict",[x for x in z if x["all_improve"]])
        record(arm+"_activity_up",[x for x in z if x["both_activity_improve"]])
        record(arm+"_uncapped",[x for x in z if x["trials"]<1048576])
    return out
