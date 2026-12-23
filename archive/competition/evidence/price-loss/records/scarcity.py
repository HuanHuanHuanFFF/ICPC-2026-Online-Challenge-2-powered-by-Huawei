"""Preserve Q and every record while raising only original edges unique to one losing record."""
from itertools import combinations
from collections import Counter
import json
from measure import sample,native,writefile,encoded
from prices import Menu,PREC

LEVELS=(2,3,4,5,6,7)
RANKS=(3,12,"all")


def ranking(row):
    # Require a single best actual point; labels break ties among the losing rows.
    q=row["Q"]
    data=row["records"]
    order=sorted(range(len(data)),key=lambda i:-(q+data[i]["g"])*data[i]["factor"][0])
    for i,j in zip(order,order[1:]):
        x,y=data[i],data[j]
        if (x["D"],x["g"])!=(y["D"],y["g"]):
            assert (q+x["g"])*x["factor"][0]>(q+y["g"])*y["factor"][1]
    return order


def caps(row,winner,e):
    # floor of the quality total that reaches a loss of 10^-e from the original winner.
    q=row["Q"]
    data=row["records"]
    w=data[winner]
    discount=(q+100000*(row["n"]-1))*PREC//(100*10**e)
    upper_score=[(q+w["g"])*coef-discount for coef in w["factor"]]
    result=[]
    for x in data:
        a=upper_score[0]//x["factor"][1]
        b=upper_score[1]//x["factor"][0]
        assert a==b
        result.append(max(0,a-q-x["g"]))
    return result


def trial(row,rank,mode,limit):
    # Test all permitted maximum raises at once on the declared rivals.
    # A price remaining valid would remain valid for any smaller raises.
    w=rank[0]
    subset=rank if limit=="all" else rank[:1+limit]
    m=Menu(row,subset)
    m.g.update({i:row["records"][i]["g"]+v for i,v in mode.items() if i in m.g})
    proof=m.certify(w)["full"]
    if "excluded" not in proof:
        return dict(remains=proof)
    # Project only the certificate rows onto the unchanged entire menu.
    cert_rows=[i for i,_ in proof["excluded"]]
    assert len(cert_rows)<=4
    for k in range(1,min(3,len(cert_rows))+1):
        for keep in combinations(cert_rows,k):
            changes={i:mode[i]for i in keep if i in mode}
            z=Menu(row,[w,*keep])
            for i,r in changes.items():
                z.g[i]+=r
            if "excluded" in z.certify(w)["full"]:
                assert changes
                return dict(changes=changes,proof=z.cert[w]["full"])
    raise AssertionError("No three-row obstruction")


def certify(row,rank,hit):
    menu=Menu(row,range(len(row["records"])))
    for i,r in hit["changes"].items():
        menu.g[i]+=r
    detail=native(menu)
    assert detail["champions"]==[rank[0]] and not detail["hit"]["full"]
    hit.update(actual=detail,certificates=menu.cert)
    return hit


def one(row):
    data=row["records"]
    rank=ranking(row)
    if len(rank)<2:
        return dict(skipped="singleton")
    w=rank[0]
    if (data[w]["D"],data[w]["g"])==(data[rank[1]]["D"],data[rank[1]]["g"]):
        return dict(skipped="tied")
    hits={}
    stays={}
    for e in LEVELS:
        bounds=caps(row,w,e)
        for j,name in enumerate(("one","many")):
            allowed={i:min(bounds[i],x["spare"][j])for i,x in enumerate(data)
                     if i!=w and x["spare"][j] and bounds[i]}
            for limit in RANKS:
                experiment=trial(row,rank,allowed,limit)
                key=f"{name}-{e}-{limit}"
                if "changes" in experiment:
                    hits[key]=certify(row,rank,experiment)
                else:
                    stays[key]=experiment["remains"]
    return dict(winner=w,rival=rank[1],hits=hits,stays=stays)


def summary(graphs,results):
    rows={}
    totals=Counter(r.get("skipped","eligible")for r in results.values())
    for name in ("one","many"):
        for e in LEVELS:
            for k in RANKS:
                key=f"{name}-{e}-{k}"
                vals=[(r["hits"][key]["actual"]["full_loss"][0],graph)for graph,r in results.items()
                      if key in r.get("hits",{})]
                rows[key]=dict(count=len(vals),native=sum(graphs[g]["diagonal"]==[0,0] for _,g in vals),
                               losses_at_least_requested=sum(float(v)>=10**-e for v,g in vals),
                               top=sorted(vals,reverse=True)[:5])
    return dict(coverage=totals,trials=rows)


if __name__=="__main__":
    graphs=sample()
    results={k:one(row)for k,row in graphs.items()}
    info=summary(graphs,results)
    writefile("raises.json.gz",encoded(results))
    writefile("raises-summary.json",(json.dumps(info,indent=2,sort_keys=True)+"\n").encode())
    for key,r in info["trials"].items():
        if r["count"]:
            print(key,r["count"],r["native"],r["top"][:2])
