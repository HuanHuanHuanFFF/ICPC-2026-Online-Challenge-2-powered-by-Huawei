"""Exact loss distribution using the fixed-ratio blocking pairs in these menus."""
from collections import Counter,defaultdict
from functools import lru_cache
from fractions import Fraction as F
from itertools import combinations
from math import comb
import json

from panels import cuts
from measure import writefile,encoded
from verify import Check,load,S
from impact import interval


def profile(cut,core,tests):
    """Count subsets with true top w >= cut, no visible row >= cut, by that w."""
    # Every complete minimal blocker contains a fixed blocking pair.
    # Conditional on the fixed pair labels, a further required outsider
    # therefore amounts to an OR, never a pair of outside labels.
    encoded_tests={}
    for w,blockers in tests.items():
        compiled=[]
        for row in blockers:
            internal=sum(1<<core.index(i)for i in row if i in core)
            external=sum(1<<i for i in row if i not in core)
            assert internal.bit_count()>=2 and external.bit_count()<=1
            compiled.append((internal,external))
        encoded_tests[w]=compiled
    counts=defaultdict(Counter)
    for subset in range(1<<len(core)):
        allowed={}
        for w,rule in encoded_tests.items():
            need=0
            for req,extra in rule:
                if subset&req!=req:
                    continue
                if not extra:
                    need=0
                    break
                need|=extra
            else:
                if not need:
                    continue
            allowed[w]=need
        for h in range(1,len(allowed)+1):
            for chosen in combinations(allowed,h):
                w=max(chosen)
                required=subset.bit_count()+h
                events=list({allowed[v] for v in chosen if allowed[v]})
                # Only failures of an OR condition must be excluded.
                for j in range(len(events)+1):
                    for bad in combinations(events,j):
                        blocked=0
                        for mask in bad:
                            blocked|=mask
                        counts[w][required,cut-len(core)-blocked.bit_count()]+=(-1)**j
    return counts


@lru_cache(None)
def coefficients(n):
    assert n>=0
    return tuple(comb(n,i)for i in range(n+1))


def expand(size,poly):
    counts=[0]*(size+1)
    for (u,v),sign in poly.items():
        if not sign:
            continue
        assert 0<=u<=size and u+v<=size
        for k,z in enumerate(coefficients(v),u):
            counts[k]+=sign*z
    return counts


def distribution(panels,steps,baseline,mode):
    fixed=cuts(panels,steps,"fixed")
    layers=cuts(panels,steps,mode)
    n=len(steps)
    by_winner=defaultdict(dict)
    for a,tests in layers.items():
        important=sorted({i for paths in fixed[a].values()for e in paths for i in e})
        assert len(important)<=11
        for w,z in profile(a,important,tests).items():
            by_winner[w][a]=z
    assert {steps[i]["winner"]for i in by_winner}=={x["winner"]for x in steps if "core" in x[mode]}
    results=[]
    total=[0]*(n+1)
    for w,levels in sorted(by_winner.items()):
        previous=Counter()
        current=[0]*(n+1)
        assert sorted(levels)==list(range(min(levels),w+1))
        for a,polynomial in sorted(levels.items()):
            # A lower maximum at most a-1, but not at most a-2,
            # is exactly the observed highest visible label a-1.
            difference=polynomial.copy()
            difference.subtract(previous)
            previous=polynomial
            row=expand(n,difference)
            assert min(row)>=0,(w,a,min(row))
            i,j=steps[w]["winner"],steps[a-1]["winner"]
            if a==min(levels):
                assert max(row)>0 and j==steps[w][mode]["tau"]
            if not max(row):
                continue
            results.append(dict(i=i,j=j,poly=[[u,v,s]for (u,v),s in sorted(difference.items())if s]))
            for k,x in enumerate(row):
                total[k]+=x
                current[k]+=x
        target=baseline["by_winner"][str(i)][mode]
        assert current==[0]+target+[0]*(n-len(target))
    assert total==baseline["hist"][mode]
    return results


def loss_values(a,rows,hist):
    n=len(a.all)
    answer=[[0,0] for _ in range(n+1)]
    for z in rows:
        i,j=z["i"],z["j"]
        gp=100*(a.Q+a.G[i])
        gq=100*(a.Q+a.G[j])
        lo=gp*a.exp[i][0]-gq*a.exp[j][1]
        hi=gp*a.exp[i][1]-gq*a.exp[j][0]
        assert lo>0
        counts=expand(n,{(u,v):s for u,v,s in z["poly"]})
        for k,count in enumerate(counts):
            answer[k][0]+=count*lo
            answer[k][1]+=count*hi
    scale=(a.Q+100000*(a.n-1))*S
    return [(F(h,comb(n,k)),F(l,scale*comb(n,k)),F(u,scale*comb(n,k)))
            for k,(h,(l,u))in enumerate(zip(hist,answer))]


def group(entries,keys):
    values={}
    for k in range(1,101):
        values[k]=[sum(z,F(0))/len(keys)for z in zip(*(entries[name][k]for name in keys))]
    arg=max(values,key=lambda k:values[k][1])
    assert all(y[2]<values[arg][1]for k,y in values.items()if k!=arg)
    return dict(menus=len(keys),peak_mean=arg,peak_rate=max(values,key=lambda k:values[k][0]),
                points={k:dict(rate=float(p),mean=interval(lo,hi),if_missed=interval(lo/p,hi/p) if p else None)
                        for k,(p,lo,hi)in values.items()})


if __name__=="__main__":
    all_rows=load("bills.json.gz")["graphs"]
    profiles=load("subsets.json.gz")
    counts=load("counts.json.gz")
    panels=load("blockers.json.gz")
    checks={name:Check(q) for name,q in all_rows.items()}
    main=[n for n,a in checks.items()if len(a.all)>=100]
    groups=dict(all=main,native=[n for n in main if not any(all_rows[n]["diagonal"])],
                without_risk=[n for n in main if not n.startswith("dev-risk-coupled-")])
    data={}
    stats={}
    prior=load("impact.json")
    for mode in ("fixed","full"):
        loss={}
        entries={}
        for name,a in checks.items():
            rows=distribution(panels[name],profiles[name]["all"],counts[name],mode)
            loss[name]=rows
            entries[name]=loss_values(a,rows,counts[name]["hist"][mode])
        data[mode]=loss
        print(mode,"distinct positive pairs",sum(map(len,loss.values())))
        stats[mode]={key:group(entries,names)for key,names in groups.items()}
        for tag,result in stats[mode].items():
            print(tag,result["peak_mean"],result["peak_rate"],result["points"][result["peak_mean"]])
            for k,v in result["points"].items():
                bounds=prior[mode][tag]["values"][str(k)]
                assert v["rate"]==bounds["rate"]
                assert bounds["mean"][0]<=v["mean"][0]<=v["mean"][1]<=bounds["mean"][1]
    writefile("tails.json.gz",encoded(data))
    writefile("tails-summary.json",(json.dumps(stats,indent=2,sort_keys=True)+"\n").encode())
