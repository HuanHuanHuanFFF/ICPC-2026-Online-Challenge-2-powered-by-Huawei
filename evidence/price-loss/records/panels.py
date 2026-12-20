"""Small witnesses on existing rows for loss above each distinct score cut."""
from collections import defaultdict,Counter
from itertools import combinations,product
from fractions import Fraction as F
from math import comb
import json

from prices import full_price
from verify import Check,load
from measure import writefile,encoded


def blockers(a,steps,counts):
    out={}
    def price(v,alternatives):
        q=full_price([(i,a.C[i]-a.C[v],a.R[i]-a.R[v],a.G[i]-a.G[v])for i in alternatives])
        a.proof(a.G,[v,*alternatives],v,q,"full")
        return "excluded"in q
    for step in steps:
        if "visible" in step["fixed"]:
            continue
        v=step["winner"]
        lower=[q["winner"]for q in steps[:step["below"]]]
        below=[i for i in lower if a.D[i]<a.D[v]]
        above=[i for i in lower if a.D[i]>a.D[v] and a.G[i]>a.G[v]]
        assert all(a.G[i]<a.G[v]for i in below)
        pairs=[]
        for i,j in product(below,above):
            if (a.G[j]-a.G[v])*(a.D[v]-a.D[i]) > (a.G[v]-a.G[i])*(a.D[j]-a.D[v]):
                pairs.append(tuple(sorted((i,j))))
        assert len(pairs)==counts["by_winner"][str(v)]["fixed"][2]
        full=[]
        if "core" in step["full"]:
            twins={s for s in pairs if price(v,s)}
            todo={tuple(sorted([i,j,k])) for i,j in pairs for k in lower if i!=k!=j}
            full=sorted(twins)
            inherited=0
            for q in sorted(todo):
                if any(s in twins for s in combinations(q,2)):
                    inherited+=1
                    continue
                if price(v,q):
                    full.append(q)
            stats=counts["by_winner"][str(v)]["full"]
            assert len(twins)==stats[2] and len(full)-len(twins)+inherited==stats[3]
        out[v]=dict(fixed=sorted(pairs),full=full)
    return out


def cuts(table,steps,mode):
    rank={s["winner"]:k for k,s in enumerate(steps)}
    info=defaultdict(lambda:defaultdict(list))
    for v,paths in table.items():
        w=rank[int(v)]
        for row in paths[mode]:
            need=sorted(rank[i]for i in row)
            for x in range(max(need)+1,w+1):
                info[x][w].append(tuple(need))
    return info


def notice():
    graphs=load("bills.json.gz")["graphs"]
    profiles=load("subsets.json.gz")
    counts=load("counts.json.gz")
    out={}
    sizes=defaultdict(list)
    for name,row in graphs.items():
        steps=profiles[name]["all"]
        out[name]=blockers(Check(row),steps,counts[name])
        for mode in ("fixed","full"):
            for x,tests in cuts(out[name],steps,mode).items():
                live={i for q in tests.values()for path in q for i in path}
                sizes[mode].append((len(live),len(tests),sum(map(len,tests.values())),name,x))
    for mode,items in sizes.items():
        print(mode,len(items),sorted(items,reverse=True)[:8])
        print(Counter(q[0]for q in items))
    writefile("blockers.json.gz",encoded(out))


if __name__=="__main__":
    notice()
