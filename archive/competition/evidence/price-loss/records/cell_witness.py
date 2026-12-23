"""Physical re-scoring of every single-cell full-price loss example with archived orders."""
from itertools import pairwise
import json
from sample import archives,inputs,sha,Instance,native_bytes
from measure import writefile
from verify import Check,load
from verify_cell import Audit


def fee_threshold(a,mask):
    # Cover an entire matrix cell with three small, human-readable prices.
    uses=[(mask>>j)&1 for j in a.all]
    assert uses[16]==1 and not uses[10] and not uses[34]
    def amounts(x):
        return [g+t*(x-89365) for g,t in zip(a.G,uses)]
    def strict(g,w,u,v,d):
        assert min(u,v,d)>0
        assert all(d*(g[w]-g[j])>u*(a.C[w]-a.C[j])+v*(a.R[w]-a.R[j])for j in a.all if j!=w)
    def fixed(g,w,k):
        strict(g,w,500000*k,a.B*k,500000*a.B)
    assert all(a.compare(a.Q,amounts(13132),34,i)>0 for i in a.all if i!=34)
    for x in (13133,100000):
        assert all(a.compare(a.Q,amounts(x),16,i)>0 for i in a.all if i!=16)
    for x in (13133,13374):
        assert all(a.compare(a.Q,amounts(x),34,i)>0 for i in a.all if i not in (16,34))
    fixed(amounts(13374),34,68000000)
    fixed(amounts(13375),16,65777200)
    strict(amounts(13349),16,1,131530310000,1000000000)
    a.proof(amounts(13348),a.all,16,{"excluded":[[10,34],[34,33]]},"full")
    a.proof(amounts(13374),a.all,16,{"excluded":[[10,a.D[16]-a.D[34]],[34,a.D[10]-a.D[16]]]},"fixed")


def main():
    files,_=archives()
    raw=inputs(files)
    graphs=load("bills.json.gz")["graphs"]
    edges=load("anycell.json.gz")["graphs"]
    periods=load("periods.json.gz")
    summary=load("anycell-summary.json")["full"]
    words=load("sensitive.json.gz")
    first="dev-risk-coupled-01"
    words[first]=load("words.json.gz")[first]
    assert words.keys()==summary["by_graph"].keys()
    saved={}
    for name,orders in sorted(words.items()):
        row=graphs[name]
        a=Check(row)
        assert len(orders)==len(a.all)
        assert sha(raw[name])==row["raw_sha"]
        native,changes=native_bytes(raw[name],orders[0])
        assert list(changes)==row["diagonal"] and sha(native)==row["native_sha"]
        matrix=Instance(native)
        assert matrix.Q==a.Q and matrix.B==a.B and matrix.n==a.n
        users={}
        for i,w in enumerate(orders):
            for x,y in pairwise(w):
                p=(x-1)*a.n+y-1
                users[p]=users.get(p,0)|(1<<i)
            value,(c,h,r),digest=matrix.check(w)
            assert digest==a.digests[i] and (h-a.Q,c,r)==(a.G[i],a.C[i],a.R[i])
            assert format(value,".24f")==a.items[i]["score"]
        grouped={}
        for p,mask in sorted(users.items()):
            grouped.setdefault(format(mask,"x"),[]).append([p,matrix.G[p]])
        Audit(row).audit_edges(grouped,edges[name])
        cases=[]
        for key,intervals in periods[name].items():
            for item in intervals:
                if "full" not in item:
                    continue
                results=item["full"]
                w=item["w"]
                b=results["visible"]
                points=edges[name]["candidates"][key]["edges"]
                assert len(points)==1
                position,old=points[0]
                x,y=divmod(position,a.n)
                assert x!=y and matrix.G[position]==old
                if name=="feefront500-witness-plus-one":
                    assert (x+1,y+1,old)==(150,293,89365)
                    fee_threshold(a,int(key,16))
                delta=results["delta"]
                matrix.G[position]+=delta
                assert 0<=matrix.G[position]<=100000
                actual=a.G.copy()
                scores=[]
                for i,word in enumerate(orders):
                    value,(c,h,r),digest=matrix.check(word)
                    assert digest==a.digests[i] and (c,r)==(a.C[i],a.R[i])
                    actual[i]=h-a.Q
                    assert actual[i]==a.G[i]+delta*((int(key,16)>>i)&1)
                    scores.append(value)
                assert all(scores[i]<scores[w] for i in a.all if i!=w)
                for k,z in results["proof"].items():
                    a.proof(actual,a.all,int(k),z,"full")
                a.supported(a.Q,actual,a.all,b,"full",{k:{"full":z}for k,z in results["proof"].items()})
                a.loss(a.difference(a.Q,actual,w,b),results["gap"])
                terms=results["proof"][str(w)]["excluded"]
                change=[sum((q[j]-q[w])*t for j,t in terms)for q in (actual,a.C,a.R)]
                tracked=sorted({w,b,*[j for j,t in terms]})
                rows=[dict(i=i,word=a.digests[i],old_g=a.G[i],new_g=actual[i],C=a.C[i],r=a.R[i],
                           before=a.items[i]["score"],after=format(scores[i],".24f"),roles=a.items[i]["roles"])
                      for i in tracked]
                cases.append(dict(users=int(key,16).bit_count(),winner=w,visible=b,gap=results["gap"],
                                  x=x+1,y=y+1,old=old,new=matrix.G[position],proof=terms,
                                  aggregate_g_C_r=change,values=[old+results["first"],old+results["last"]],
                                  rows=rows))
                matrix.G[position]=old
        saved[name]=sorted(cases,key=lambda v:(v["x"],v["y"]))
        print(name,len(orders),len(cases))
    assert sum(map(len,saved.values()))==summary["total"]["cells"]
    writefile("cell-witness.json",(json.dumps(saved,indent=2,sort_keys=True)+"\n").encode())


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep assertions enabled")
    main()
