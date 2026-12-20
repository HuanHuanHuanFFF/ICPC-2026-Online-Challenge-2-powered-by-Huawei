"""Bracket expected loss on the stated finite uniform-submenu experiment."""
from fractions import Fraction as F
from math import comb
import json
from verify import Check,load
from measure import writefile

KS=range(1,101)


def records(checks,counts,profiles,mode):
    out={}
    for name,a in checks.items():
        row=counts[name]
        n=len(a.all)
        table=profiles[name]["all"]
        w={}
        for p in table:
            if "visible" in p[mode]:
                continue
            i=p["winner"]
            j=table[p["below"]-1]["winner"]
            low=a.difference(a.Q,a.G,i,j)[0]
            high=a.difference(a.Q,a.G,i,p[mode]["tau"])[1]
            assert 0<low<=high
            w[i]=low,high,row["by_winner"][str(i)][mode]
        out[name]={}
        for k in KS:
            total=comb(n,k)
            hidden=row["hist"][mode][k]
            terms=[(a,b,weights[k-1])for a,b,weights in w.values() if k<=len(weights) and weights[k-1]]
            assert sum(h for a,b,h in terms)==hidden
            out[name][k]=(F(hidden,total),
                          sum((a*h for a,b,h in terms),F(0))/total,
                          sum((b*h for a,b,h in terms),F(0))/total)
    return out


def interval(a,b):
    base=10**22
    lo=a.numerator*base//a.denominator
    hi=-((-b.numerator*base)//b.denominator)
    def fmt(v):
        return f"{v//base}.{v%base:022d}"
    return [fmt(lo),fmt(hi)]


def aggregate(rows,subset):
    grid={}
    for k in KS:
        total=[sum(column,F(0))/len(subset)for column in zip(*(rows[name][k]for name in subset))]
        p,a,b=total
        assert 0<=a<=b and (not b)==(not p)
        grid[k]=(p,a,b)
    best=max(KS,key=lambda k:grid[k][2])
    peak=max(KS,key=lambda k:grid[k][0])
    lower=max(KS,key=lambda k:grid[k][1])
    return dict(graphs=len(subset),peak_rate=peak,peak_upper=best,peak_lower=lower,
                values={k:dict(rate=float(p),mean=interval(a,b),if_missed=interval(a/p,b/p)if p else None)
                        for k,(p,a,b)in grid.items()})


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification assertions enabled")
    graphs=load("bills.json.gz")["graphs"]
    checks={k:Check(g)for k,g in graphs.items()if len(g["readings"])>=100}
    counts=load("counts.json.gz")
    profiles=load("subsets.json.gz")
    groups=dict(all=list(checks),native=[name for name in checks if not any(graphs[name]["diagonal"])],
                without_risk=[name for name in checks if not name.startswith("dev-risk-coupled-")])
    report={}
    for mode in ("fixed","full"):
        rows=records(checks,counts,profiles,mode)
        report[mode]={k:aggregate(rows,v)for k,v in groups.items()}
        for key,s in report[mode].items():
            print(mode,key,s["graphs"],s["peak_rate"],s["peak_upper"],s["values"][s["peak_upper"]])
    writefile("impact.json",(json.dumps(report,indent=2,sort_keys=True)+"\n").encode())
