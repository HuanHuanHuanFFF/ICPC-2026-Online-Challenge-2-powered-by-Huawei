"""Measure exact visibility thresholds for the prelisted independent edge capacities."""
from itertools import combinations
from fractions import Fraction as F
from collections import Counter
import json

from prices import Menu,PREC
from measure import sample,writefile,encoded,difference,interval,score

UNIT=10**10


def ceiling(row,upper,mode):
    # upper is either an inclusive ten-decimal score tick or a strictly
    # excluded (row, benefit) score on this graph.
    q=row["Q"]
    data=row["records"]
    if isinstance(upper,int):
        left=right=upper*(q+100000*(row["n"]-1))*PREC
        scale=100*UNIT
    else:
        i,g=upper
        assert q+g>0
        left,right=((q+g)*t for t in data[i]["factor"])
        scale=1
    changes={}
    high=[]
    for j,z in enumerate(data):
        if not isinstance(upper,int) and data[i]["D"]==z["D"]:
            bound=g-1
        else:
            min_exp,max_exp=z["factor"]
            low=left//(scale*max_exp)
            up=right//(scale*min_exp)
            assert low==up
            bound=low-q
        if z["g"]>bound:
            high.append(j)
        else:
            changes[j]=min(bound-z["g"],z["spare"][mode])
    return changes,high


def reduced(menu,j,which,certificate):
    keys=[i for i,_ in certificate["excluded"]]
    limit=2 if which=="fixed" else 3
    if len(keys)<=limit:
        return keys
    # At most four rows from eliminating both coordinates. Check sublists
    # directly so the edit record can be verified on at most three rivals.
    saved=menu.ids
    try:
        for subset in combinations(keys,limit):
            menu.ids=(*subset,j)
            menu.cert.pop(j,None)
            if "excluded" in menu.certify(j)[which]:
                return list(subset)
    finally:
        menu.ids=saved
    raise AssertionError("no small certificate")


def allowed(row,mode,which,winner,upper,need_rows=False):
    # High words are tested individually against exactly the low words.
    changes,high=ceiling(row,upper,mode)
    assert winner in high
    menu=Menu(row,range(len(row["records"])))
    for j,delta in changes.items():
        menu.g[j]+=delta
    originals=tuple(changes)
    useful=set()
    for j in [winner]+[i for i in high if i!=winner]:
        menu.ids=(*originals,j)
        if which=="fixed":
            # Check the one-dimensional inequalities alone for this branch.
            from prices import interval as line
            price,cert=line((menu.d[i]-menu.d[j],menu.g[i]-menu.g[j],((i,1),))for i in originals)
            if cert is None:
                cert=dict(s=[price.numerator,price.denominator])
        else:
            cert=menu.certify(j)[which]
        if "excluded" not in cert:
            return False,dict(high=j,price=cert)
        if need_rows:
            useful.update(reduced(menu,j,which,cert))
    return True,{i:changes[i]for i in sorted(useful) if changes[i]}


def exercise(row,w,mode,which):
    raw=row["records"]
    q=row["Q"]
    actual=(w,raw[w]["g"])
    possible,why=allowed(row,mode,which,w,actual)
    if not possible:
        return dict(zero=why)
    base=Menu(row,range(len(raw)))
    # Two finite comparison levels bracket one displayed tick of score.
    upper=score(base,q,w)[1]*UNIT
    a,b=0,upper.numerator//upper.denominator+1
    bound=actual
    while b-a>1:
        mid=(a+b)//2
        ok,_=allowed(row,mode,which,w,mid)
        if ok:
            b=bound=mid
        else:
            a=mid
    # Finish on exact record readings, not on the decimal comparison grid.
    checked=0
    while True:
        ok,changes=allowed(row,mode,which,w,bound,True)
        assert ok and changes
        m=Menu(row,range(len(raw)))
        for i,v in changes.items():
            m.g[i]+=v
        assert w in m.top(q,"true")
        visible=m.top(q,which)
        loss=difference(m,q,w,visible)
        assert loss[0]>0
        bound=(visible,m.g[visible])
        ok,upper_cert=allowed(row,mode,which,w,bound)
        checked+=1
        if not ok:
            return dict(visible=visible,changes=changes,loss=interval(loss),
                        proofs={i:s[which]for i,s in m.cert.items()},
                        strict_block=upper_cert,levels=checked)
        assert checked<=len(raw)+1


def trial(graphs):
    out={}
    for k,r in graphs.items():
        m=Menu(r,range(len(r["records"])))
        w=m.top(m.q,"true")[0]
        result=dict(winner=w)
        for mode in (0,1):
            for price_type in ("fixed","full"):
                result[["one","many"][mode]+"-"+price_type]=exercise(r,w,mode,price_type)
        out[k]=result
    return out


def summary(graphs,results):
    out={}
    for key in ("one-fixed","one-full","many-fixed","many-full"):
        z=[(w[key]["loss"][0],k)for k,w in results.items()if "zero" not in w[key]]
        out[key]=dict(positive=len(z),original_diagonal=sum(graphs[k]["diagonal"]==[0,0] for _,k in z),
                      above_one_milli=sum(F(x)>=F(1,1000)for x,k in z),rank=sorted(z,reverse=True),
                      words_changed=Counter(len(results[k][key]["changes"])for _,k in z))
    return out


if __name__=="__main__":
    graphs=sample()
    results=trial(graphs)
    info=summary(graphs,results)
    writefile("limits.json.gz",encoded(results))
    writefile("limits-summary.json",(json.dumps(info,indent=2,sort_keys=True)+"\n").encode())
    for key,r in info.items():
        print(key,r["positive"],r["words_changed"],r["rank"][:4])
