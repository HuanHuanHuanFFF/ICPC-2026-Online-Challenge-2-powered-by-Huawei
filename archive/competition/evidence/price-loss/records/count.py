"""Exact finite counts of hidden winners on subsets of the existing original rows."""
from bisect import bisect_left
from collections import Counter
from fractions import Fraction as F
from itertools import combinations
from math import comb
import json

from measure import sample,encoded,writefile
from verify import load
from prices import Menu


def missed(m,terms):
    # terms[(r,s)] strata require r rows, with s further rows freely chosen.
    visible=[0]*(m+1)
    for (r,s),n in terms.items():
        assert r>=0 and s>=0 and r+s<=m
        for j in range(s+1):
            visible[j+r]+=n*comb(s,j)
    hist=[comb(m,j)-x for j,x in enumerate(visible)]
    assert min(hist)>=0
    return hist


def proportional(w,lower):
    positive=[]
    upper=[]
    for i in lower:
        d=i["D"]-w["D"]
        g=i["g"]-w["g"]
        if d<0:
            assert g<0
            upper.append(F(g,d))
        elif d>0 and g>0:
            positive.append(F(g,d))
        elif d==0:
            assert g<0
    upper.sort()
    s=len(lower)-len(positive)
    terms=Counter({(0,s):1})
    for j,t in enumerate(sorted(positive)):
        terms[(1,s+j-bisect_left(upper,t))]+=1
    return missed(len(lower),terms)


def independent(w,lower):
    # In t=u+v, y=v coordinates the physical inequalities are c*t+(r-c)*y>=g.
    # The finite data have no vertical r=c row among these comparisons.
    rows=[(q["C"]-w["C"],q["r"]-w["r"],q["g"]-w["g"]) for q in lower]
    assert all(c!=r for c,r,g in rows)
    M=max(1,max(abs(x) for row in rows for x in row))
    inv=16*M**5
    lines=[(*z,i) for i,z in enumerate(rows)]+[(0,1,1,-1),(1,0,1,-2)]
    order=lambda z:(F(-z[0],z[1]-z[0]),z[3])
    left=sorted([z for z in lines if z[1]>z[0]],key=order)
    right=sorted([z for z in lines if z[1]<z[0]],key=order,reverse=True)
    lands={k:(True,j) for j,(c,r,g,k) in enumerate(left)}
    lands.update({k:(False,j) for j,(c,r,g,k) in enumerate(right)})
    ordinary=[(c,r,g,*lands[i])for c,r,g,i in lines if i>=0]
    shifted=[(c,r,(g*inv if i>=0 else 1),*lands[i],i<0)for c,r,g,i in lines]
    terms=Counter()
    for li,(c,r,g,i) in enumerate(left):
        for ri,(a,b,h,j) in enumerate(right):
            det=r*a-c*b
            if det<=0:
                continue
            must=(i>=0)+(j>=0)
            if must==2:
                # Both positive intersection coordinates exceed the imposed
                # floor automatically, by the integer determinant bound.
                x,y=r*h-b*g,a*g-c*h
                if x<=0 or y<=0:
                    continue
                count=0
                for dc,dr,dg,is_low,pos in ordinary:
                    gap=dc*x+dr*y-dg*det
                    count+=gap>0 or (gap==0 and pos>=(li if is_low else ri))
            else:
                ga,gb=(g*inv if i>=0 else 1),(h*inv if j>=0 else 1)
                x,y=r*gb-b*ga,a*ga-c*gb
                if min(x,y)<det:
                    continue
                count=0
                valid=True
                for dc,dr,dg,is_low,pos,virtual in shifted:
                    gap=dc*x+dr*y-dg*det
                    allowed=gap>0 or (gap==0 and pos>=(li if is_low else ri))
                    if virtual and not allowed:
                        valid=False
                        break
                    count+=allowed and not virtual
                if not valid:
                    continue
            terms[(must,count-must)]+=1
    return missed(len(lower),terms)


def counts(row,ordered):
    data=row["records"]
    hist={"fixed":[0]*(len(data)+1), "full":[0]*(len(data)+1)}
    witnesses={}
    # No tie at a positive-loss champion on this corpus. Check it explicitly.
    frequencies=Counter((d["g"],d["D"])for d in data)
    for x in ordered:
        v=x["winner"]
        lower=[q["winner"] for q in ordered[:x["below"]]]
        for key,fn in (("fixed",proportional),("full",independent)):
            if "visible" in x[key]:
                continue
            assert frequencies[(data[v]["g"],data[v]["D"])]==1
            missed_count=fn(data[v],[data[i]for i in lower])
            assert missed_count[-1]==1
            for m,c in enumerate(missed_count,1):
                hist[key][m]+=c
                assert hist[key][m]<=comb(len(data),m)
            witnesses.setdefault(v,{})[key]=missed_count
    assert all(x<=y for x,y in zip(hist["full"],hist["fixed"]))
    return dict(hist=hist,by_winner=witnesses)


def rate(results,sub,k,mode):
    return sum((F(results[name]["hist"][mode][k],comb(n,k)) for name,n in sub),F(0))/len(sub)


def describe(results,graphs):
    sizes={n:len(g["records"])for n,g in graphs.items()}
    def single(rows):
        return [len(rows)]+[float(rate(results,rows,k,mode)) for mode in ("fixed","full")]
    tab={}
    for name,lo in (("available",1),("at_least_10",10),("at_least_100",100)):
        grid={}
        for k in (3,4,5,10,20,50,100):
            rows=[(n,x)for n,x in sizes.items()if x>=max(k,lo)]
            grid[k]=single(rows)
        tab[name]=grid
    for n in (10,100):
        rows=[(name,x)for name,x in sizes.items()if x>=n]
        def summit(mode):
            r,k=max((rate(results,rows,k,mode),k)for k in range(1,n+1))
            return float(r),k
        tab[f"peak_same_{n}"]={mode:summit(mode) for mode in ("fixed","full")}
    return tab


def check_small(row,entry):
    v=entry["winner"]
    rivals=list(entry["full"]["core"])
    for i,q in sorted(enumerate(row["records"]),key=lambda t:-F(t[1]["score"])):
        if i not in rivals and F(q["score"])<F(row["records"][v]["score"]):
            rivals.append(i)
        if len(rivals)==8:
            break
    data=row["records"]
    ans={}
    for key,fn in (("fixed",proportional),("full",independent)):
        actual=[sum("excluded" in Menu(row,[v,*s]).certify(v)[key]
                    for s in combinations(rivals,h)) for h in range(len(rivals)+1)]
        assert fn(data[v],[data[i]for i in rivals])==actual
        ans[key]=actual
    return dict(winner=v,rivals=rivals,missed=ans)


if __name__=="__main__":
    graphs=sample()
    q=load("subsets.json.gz")
    results={k:counts(g,q[k]["all"]) for k,g in graphs.items()}
    summary=describe(results,graphs)
    name="shock-35001"
    summary["brute"]=check_small(graphs[name],next(e for e in q[name]["all"] if e["winner"]==153))
    writefile("counts.json.gz",encoded(results))
    writefile("count-summary.json",(json.dumps(summary,indent=2,sort_keys=True)+"\n").encode())
    print(summary)
