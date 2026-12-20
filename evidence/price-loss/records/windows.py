"""Order-sensitive checks. Contiguous means no omitted intervening eligible row on this graph."""
from collections import Counter
import json
from measure import sample,orders,native,writefile
from verify import Check,load
from prices import Menu


def inspect(row,tag,previous):
    ids=orders(row,tag)
    audit=Check(row)
    byword={x["winner"]:x for x in previous}
    rank={x["winner"]:k for k,x in enumerate(previous)}
    hits=[]
    stats=Counter()
    for first in range(len(ids)):
        current=set()
        w=ids[first]
        for last in range(first,len(ids)):
            j=ids[last]
            current.add(j)
            if rank[j]>rank[w]:
                w=j
            stats["intervals"]+=1
            if len(current)<3:
                continue
            stats["enough_words"]+=1
            # If W was supported against every strictly worse stored
            # opponent, any subset of those opponents also leaves it visible.
            p=byword[w]
            if "visible" in p["fixed"]:
                continue
            assert not any(audit.compare(audit.Q,audit.G,w,x)==0 for x in current if x!=w)
            stats["tested"]+=1
            m=Menu(row,sorted(current))
            z=native(m)
            if not z["hit"]["fixed"]:
                cert=json.loads(json.dumps(m.cert))
                audit.certificates(audit.G,m.ids,cert)
                audit.actual(audit.G,m.ids,z,cert)
                stats["fixed"]+=1
                stats["full"]+=not z["hit"]["full"]
                hits.append(dict(first=first+1,last=last+1,distinct=len(current),actual=z,proof=m.cert))
    return dict(counts=stats,findings=hits)


def run():
    graphs=sample()
    subsets=load("subsets.json.gz")
    result={}
    for tag in ("REC","clock-end"):
        scores={}
        for name,row in graphs.items():
            if tag not in subsets[name]:
                continue
            previous=subsets[name][tag]
            if isinstance(previous,dict):
                previous=subsets[name][previous["same_as"]]
            scores[name]=inspect(row,tag,previous)
        total=sum((x["counts"]for x in scores.values()),Counter())
        print(tag,total)
        result[tag]=dict(total=total,menus=scores)
    for family in ("fixed","full"):
        rank=[]
        for name,v in subsets.items():
            profile=v["all"]
            for x in profile:
                if "core" in x[family]:
                    k=len(profile)-x["below"]
                    rank.append((k,name,x["winner"]))
        top=min(rank)
        print(family,top)
        result[family]=dict(first_possible_rank=top[0],example=top[1:])
    writefile("windows.json",(json.dumps(result,sort_keys=True,indent=2)+"\n").encode())


if __name__=="__main__":
    run()
