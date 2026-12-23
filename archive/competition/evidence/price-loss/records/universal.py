"""A common pair of normalized prices on the existing lists. No new orders."""
from fractions import Fraction as F
import json
from measure import sample,members,writefile
from prices import M,full_price
from verify import load


def audit(graphs,record,cohort):
    tag="pinned" if cohort=="pinned" else "all"
    sizes={}
    winners={}
    for name,row in graphs.items():
        if cohort=="zero_diagonal" and any(row["diagonal"]):
            continue
        if cohort=="at_least_ten" and len(row["records"])<10:
            continue
        if tag not in record[name]["groups"]:
            continue
        ids=members(row,tag)
        w=record[name]["groups"][tag]["actual"]["champions"]
        sizes[name]=len(ids)
        winners[name]=w
    result=dict(menus=len(sizes),records=sum(sizes.values()))
    for scaling in ("champion","nominal_limit"):
        lo,hi,lp,hp=F(0),None,None,None
        p_low,p_high=F(0),None
        test=[]
        for name,ws in winners.items():
            z=graphs[name]
            ids=members(z,tag)
            data=z["records"]
            a=data[ws[0]]
            assert all([data[j][x] for x in ("g","C","r")]==[a[x] for x in ("g","C","r")]for j in ws)
            h=z["Q"]+(a["g"] if scaling=="champion" else 100000*(z["n"]-1))
            for j in ids:
                b=data[j]
                g=(b["g"]-a["g"])*M*z["B"]
                c=(b["C"]-a["C"])*M*h
                r=(b["r"]-a["r"])*z["B"]*h
                if c+r==0:
                    assert g<=0
                elif c+r>0 and F(g,c+r)>lo:
                    lo,lp=F(g,c+r),[name,ws[0],j]
                elif c+r<0 and (hi is None or F(g,c+r)<hi):
                    hi,hp=F(g,c+r),[name,ws[0],j]
                if scaling=="champion":
                    assert 2001*c+2000*r>=2000*g
                    if c>0:
                        p_low=max(p_low,F(g-r,c))
                    if c<0:
                        p_high=F(g-r,c) if p_high is None else min(p_high,F(g-r,c))
                if (name,j) in ([("bench0-risk",194),("bench0-risk",446),("bench0-small",74)]
                              if tag=="all" else
                              [("dev-fee-front-01",115),("dev-risk-coupled-02",3),("dev-risk-coupled-02",31)]):
                    assert len(ws)==1
                    test.append(dict(graph=name,winner=ws[0],alternative=j,c=c,r=r,g=g))
        entry=dict(equal_price=dict(lower=str(lo),upper=str(hi),lower_at=lp,upper_at=hp,
                                    compatible=hi>0 and lo<=hi))
        if scaling=="champion":
            assert p_low<=F(2001,2000)<=p_high
            entry.update(independent=[2001,2000,2000],v_equals_one=[str(p_low),str(p_high)])
        else:
            proof=full_price([(j,x["c"],x["r"],x["g"])for j,x in enumerate(test)])
            weights=proof["excluded"]
            for j,w in weights:
                assert w>0
                test[j]["weight"]=w
            c,r,g=[sum(test[j][k]*w for j,w in weights) for k in ("c","r","g")]
            assert c<=0 and r<=0 and g>=0 and (c<0 or r<0 or g>0)
            entry.update(obstruction=test,aggregate=[c,r,g])
        result[scaling]=entry
    return result


if __name__=="__main__":
    graphs=sample()
    findings=load("measurements.json.gz")
    result={k:audit(graphs,findings,k)for k in ("all","zero_diagonal","at_least_ten","pinned")}
    writefile("universal.json",(json.dumps(result,indent=2,sort_keys=True)+"\n").encode())
    for group,row in result.items():
        print(group,row["menus"],row["champion"]["equal_price"]["compatible"],
              row["nominal_limit"]["aggregate"])
