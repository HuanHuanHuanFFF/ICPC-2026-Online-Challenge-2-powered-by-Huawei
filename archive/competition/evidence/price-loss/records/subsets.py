"""Finite quantifiers over the reported historical rows, without changing any graph data."""
from collections import defaultdict
from fractions import Fraction as F
import json
from measure import sample,members,difference,interval,encoded,writefile
from prices import Menu
from scarcity import ranking
from limits import reduced


def test(row,ordered):
    r=row["records"]
    def same(i,j):
        return (r[i]["D"],r[i]["g"])==(r[j]["D"],r[j]["g"])
    out=[]
    for pos,w in enumerate(ordered):
        lo=pos
        while lo and same(w,ordered[lo-1]):
            lo-=1
        beats=ordered[:lo]
        full=Menu(row,[w,*beats])
        result=dict(winner=w,below=lo)
        cache={}
        def price_at(k):
            if k not in cache:
                m=Menu(row,[w,*beats[:k]]) if k!=lo else full
                cache[k]=m,m.certify(w)
            return cache[k]
        for key in ("fixed","full"):
            _,proofs=price_at(lo)
            if "excluded" not in proofs[key]:
                result[key]=dict(visible=proofs[key])
                continue
            a,b=0,lo
            while b-a>1:
                mid=(a+b)//2
                if "excluded" in price_at(mid)[1][key]:
                    b=mid
                else:
                    a=mid
            original,proof=price_at(b)
            support=reduced(original,w,key,proof[key])
            threshold=beats[b-1]
            assert any(same(alt,threshold)for alt in support)
            z=Menu(row,[w,*support])
            witness=z.certify(w)[key]
            assert "excluded" in witness
            actual=z.top(z.q,key)
            assert same(actual,threshold)
            result[key]=dict(tau=threshold,cut=b,core=sorted(support),exclusion=witness,
                             cannot_do_better=price_at(a)[1][key],
                             active=actual,price=z.cert[actual][key],
                             gap=interval(difference(z,z.q,w,actual)))
        out.append(result)
    return out


def profiles(graphs):
    answers={}
    groups=defaultdict(list)
    for name,row in graphs.items():
        ascending=ranking(row)[::-1]
        menus={}
        shared={}
        for tag in ("all","pinned","clock-end","REC","fixed","HPU","past","root","archived","no_internal"):
            ids=set(members(row,tag))
            if not ids:
                continue
            order=tuple(i for i in ascending if i in ids)
            if order in shared:
                menus[tag]=dict(same_as=shared[order])
                tests=menus[shared[order]]
            else:
                shared[order]=tag
                tests=test(row,order)
                menus[tag]=tests
            groups[tag].append((name,tests))
            if tag=="all":
                groups[row["kind"]].append((name,tests))
                if not any(row["diagonal"]):
                    groups["zero_diagonal"].append((name,tests))
                if len(ids)>=10:
                    groups["at_least_ten"].append((name,tests))
        answers[name]=menus
    def describe(pairs):
        out=dict(menus=len(pairs),words=sum(len(z)for _,z in pairs))
        for k in ("fixed","full"):
            hits=[(x[k]["gap"][0],n,x["winner"],len(x[k]["core"]))
                  for n,z in pairs for x in z if "core" in x[k]]
            out[k]=dict(graphs=len({h[1]for h in hits}),rows=len(hits),
                        best=sorted(hits,key=lambda h:-F(h[0]))[:10],
                        by_size={str(i):sum(x[3]==i for x in hits)for i in [1,2,3]})
        return out
    return answers,{k:describe(z)for k,z in groups.items()}


if __name__=="__main__":
    main,summary=profiles(sample())
    writefile("subsets.json.gz",encoded(main))
    writefile("subsets-summary.json",(json.dumps(summary,sort_keys=True,indent=2)+"\n").encode())
    for k,v in summary.items():
        print(k,v["words"],v["fixed"]["rows"],v["full"]["rows"],v["full"]["best"][:1])
