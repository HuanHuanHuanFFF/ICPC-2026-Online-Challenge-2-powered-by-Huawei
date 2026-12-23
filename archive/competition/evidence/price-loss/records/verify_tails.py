"""Independent recount of the full pairwise loss distribution on the stored rows."""
from collections import Counter,defaultdict
from decimal import Decimal as D,localcontext
from itertools import combinations
from math import comb

from verify import Check,load


def checked_lists(a,lists,rank,known,triple):
    expected={i for i,v in known["by_winner"].items()if "fixed" in v}
    assert lists.keys()==expected
    ready={"fixed":defaultdict(list),"full":defaultdict(list)}
    for key,v in lists.items():
        w=int(key)
        counts=known["by_winner"][key]
        assert len(v["fixed"])==counts["fixed"][2]
        for mode in ready:
            assert len(set(tuple(row)for row in v[mode]))==len(v[mode])
            for row in v[mode]:
                assert row==sorted(set(row)) and all(rank[x]<rank[w]for x in row)
                ready[mode][rank[w]].append({rank[i]for i in row})
        for j,k in v["fixed"]:
            l,h=sorted((j,k),key=a.D.__getitem__)
            r=a.D[w]-a.D[l]
            s=a.D[h]-a.D[w]
            assert min(r,s)>0 and r*(a.G[h]-a.G[w])+s*(a.G[l]-a.G[w])>0
        if "full" not in counts:
            assert not v["full"]
            continue
        size=counts["full"]
        pairs=[choices for choices in v["full"] if len(choices)==2]
        assert len(pairs)==size[2]<=1
        if pairs:
            assert a.name=="dev-risk-coupled-01" and w==154
            assert pairs==[[54,279]]
            a.proof(a.G,[54,279,w],w,triple,"full")
        for q in v["full"]:
            if len(q)==2:
                continue
            assert len(q)==3 and (not pairs or not set(pairs[0])<=set(q))
            assert any({j,k}<=set(q)for j,k in v["fixed"])
            # For an irreducible three-rival obstruction on these menus
            # direct oriented C,r areas give positive cancelling weights.
            def det(i,j):
                return (a.C[i]-a.C[w])*(a.R[j]-a.R[w])-(a.C[j]-a.C[w])*(a.R[i]-a.R[w])
            i,j,k=q
            weights=[abs(det(j,k)),abs(det(k,i)),abs(det(i,j))]
            a.proof(a.G,[w,*q],w,{"excluded":list(zip(q,weights))},"full")
        assert len(v["full"])-len(pairs)+len(pairs)*(rank[w]-2)==size[3]
    return ready


def recount(boundary,core,tests):
    # Count by the actual set of higher labels hidden by a lower sublist.
    # Form the union of effects, including zero selections from each class.
    # Polynomial variable y = 1+z, where z marks one selected label.
    possible=defaultdict(Counter)
    for h in range(len(core)+1):
        for words in combinations(core,h):
            selected=set(words)
            eligible=0
            unique=Counter()
            for w,demands in tests.items():
                tags=set()
                for q in demands:
                    needed=q-selected
                    if not needed:
                        eligible|=1<<w
                        break
                    if len(needed)==1 and needed.isdisjoint(core):
                        tags.update(needed)
                else:
                    for row in tags:
                        unique[row]|=1<<w
            active={eligible:Counter({0:1})}
            for event,num in Counter(unique.values()).items():
                change=defaultdict(Counter)
                for past,poly in active.items():
                    for v,mass in poly.items():
                        change[past][v]+=mass
                        change[past|event][v]-=mass
                        change[past|event][v+num]+=mass
                active=change
            free=boundary-len(core)-len(unique)
            for exposed,poly in active.items():
                # Select a specific highest true label and any lower hidden
                # labels on the high side of the boundary.
                for w in tests:
                    if not (exposed>>w)&1:
                        continue
                    extra=(exposed&((1<<w)-1)).bit_count()
                    for j,mass in poly.items():
                        possible[w][h+1,free+extra+j]+=mass
    return possible


def actual_vector(n,poly):
    a=[0]*(n+1)
    for (x,y),s in poly.items():
        if not s:
            continue
        assert 0<x<=n and y>=0 and x+y<=n
        term=s
        for i in range(y+1):
            a[x+i]+=term
            term=term*(y-i)//(i+1)
    assert min(a)>=0
    return a


def check_cells(n,record,rank,stored,mode):
    pairs={}
    for item in stored:
        w,v=rank[item["i"]],rank[item["j"]]
        assert w>v and (w,v) not in pairs
        counts=actual_vector(n,{(a,b):s for a,b,s in item["poly"]})
        assert sum(counts)>0
        pairs[w,v]=counts
    saved={}
    for cut in range(1,n):
        upper={w:[q for q in patterns if max(q)<cut]
               for w,patterns in record[mode].items() if w>=cut}
        tests={w:q for w,q in upper.items()if q}
        if not tests:
            continue
        # Use only one selected pair present within each active witness.
        # This can be smaller than the list used by the first count.
        core=set()
        for w,patterns in tests.items():
            for q in patterns:
                core.update(next(s for s in record["fixed"][w] if s<=q))
        assert len(core)<=11
        for w,tally in recount(cut,core,tests).items():
            xs=actual_vector(n,tally)
            z=saved.get(w,[0]*(n+1))
            diff=[v-u for u,v in zip(z,xs)]
            if max(diff)>0:
                assert pairs[w,cut-1]==diff
                del pairs[w,cut-1]
            else:
                assert not any(diff)
            saved[w]=xs
    assert not pairs


def means(a,stored):
    raw=[D(100)*(a.Q+a.G[i])/(a.Q+100000*(a.n-1))*
         (-D(a.C[i])/a.B-D(a.R[i])/500000).exp()for i in a.all]
    n=len(a.all)
    y=[D(0)]*101
    for x in stored:
        gap=raw[x["i"]]-raw[x["j"]]
        assert gap>0
        counts=actual_vector(n,{(a,b):s for a,b,s in x["poly"]})
        for k in range(1,101):
            y[k]+=gap*counts[k]
    return [v/comb(n,k)for k,v in enumerate(y)]


def main():
    lists=load("blockers.json.gz")
    counts=load("counts.json.gz")
    data=load("bills.json.gz")["graphs"]
    tails=load("tails.json.gz")
    results=load("tails-summary.json")
    triple=load("natural.json")["dev-risk-coupled-01"]["certificate"]
    avg={"fixed":{},"full":{}}
    for name,row in data.items():
        c=Check(row)
        c.name=name
        order=sorted(c.all,key=lambda i:D(c.items[i]["score"]))
        rank={i:k for k,i in enumerate(order)}
        all_rows=checked_lists(c,lists[name],rank,counts[name],triple)
        for mode in avg:
            observed=tails[mode][name]
            check_cells(len(order),all_rows,rank,observed,mode)
            if len(order)>=100:
                avg[mode][name]=means(c,observed)
    for mode,lines in avg.items():
        for key,v in results[mode].items():
            keep=[k for k in lines if key=="all" or key=="native" and not any(data[k]["diagonal"]) or
                  key=="without_risk" and not k.startswith("dev-risk-coupled-")]
            values={k:sum(lines[n][k] for n in keep)/len(keep)for k in range(1,101)}
            assert max(values,key=values.get)==v["peak_mean"]
            for k,x in values.items():
                left,right=map(D,v["points"][str(k)]["mean"])
                assert left<=x<=right
        print(mode,len(data),"menus,",sum(len(z)for z in tails[mode].values()),"pairs; peak",results[mode]["all"]["peak_mean"])


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep assertions enabled")
    with localcontext()as ctx:
        ctx.prec=76
        main()
