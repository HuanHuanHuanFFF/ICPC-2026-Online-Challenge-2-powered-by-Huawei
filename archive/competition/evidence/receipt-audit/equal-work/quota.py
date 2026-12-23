"""Compute exact finite contrasts on the archived rounded score ledger. Use no random draws."""
from fractions import Fraction as F
from itertools import combinations
from statistics import median, mean

from records import ARMS, TREATMENTS


def sign(x):
    return int(x>0)-int(x<0)


def pair_values(observations,x_name,y_name,precision):
    high, new, b1, b2 = [], [], [], []
    for q in observations:
        score={k:F(round(v,precision)) for k,v in q["scores"].items()}
        high.append(median(score[k] for k in ARMS[q["group"]]) if x_name=="median" else score[x_name])
        new.append(mean(score[k] for k in TREATMENTS) if y_name=="mean" else score[y_name])
        b1.append(score["B1"])
        b2.append(score["B2"])
    return high, new, b1, b2


def layout(w):
    return dict(select1_eval1=float(w[0]),select1_eval2=float(w[1]),
                select2_eval2=float(w[2]),select2_eval1=float(w[3]),
                average_shared=float((w[0]+w[2])/2), average_crossed=float((w[1]+w[3])/2),
                shift=float((w[0]+w[2]-w[1]-w[3])/2))


def compare(observations,x_name="median",y_name="mean",precision=24,details=False):
    x,y,b1,b2=pair_values(observations,x_name,y_name,precision)
    n=len(x)
    a=[t-z for t,z in zip(x,b1)]
    b=[t-z for t,z in zip(x,b2)]
    d=[t-u for u,t in zip(b1,b2)]
    v=[t-z for t,z in zip(y,b1)]
    w=[t-z for t,z in zip(y,b2)]
    assert all(u-j==k for u,j,k in zip(a,b,d))

    def contrasts(first,second):
        return tuple(sum(p*g for p,g in zip(weights,score))/n
                     for weights,score in ((first,v),(first,w),(second,w),(second,v)))
    gate1,gate2=[int(t>0) for t in a],[int(t>0) for t in b]
    gate=contrasts(gate1,gate2)
    straddled=[i for i in range(n) if gate1[i]!=gate2[i]]
    assert gate[0]+gate[2]-gate[1]-gate[3]==sum(abs(d[i])for i in straddled)/n
    def wins(weight,values):
        totals=[p*t for p,t in zip(weight,values)]
        return [sum(t>0 for t in totals),sum(t<0 for t in totals),sum(t==0 for t in totals)]
    def ranks(values):
        return [(sum(u>t for u in values),values.count(t)) for t in values]
    rank1,rank2=ranks(a),ranks(b)
    def top(r,k):
        return [F(max(0,min(ties,k-higher)),ties) for higher,ties in r]
    def net(weight,k):
        assert sum(weight)==k
        return [p-F(k,n) for p in weight]
    rows=[]
    for k in range(1,n):
        s,t=top(rank1,k),top(rank2,k)
        gain=contrasts(net(s,k),net(t,k))
        lhs=gain[0]+gain[2]-gain[1]-gain[3]
        rhs=sum((i-j)*delta for i,j,delta in zip(s,t,d))/n
        assert lhs==rhs and rhs>=0
        rows.append(gain)
    average=tuple(map(mean,zip(*rows)))
    terms=[]
    for i,j in combinations(range(n),2):
        weight=F(abs(sign(a[i]-a[j])-sign(b[i]-b[j])),2)
        if weight:
            amt=weight*abs(d[i]-d[j])
            terms.append((i,j,weight,amt))
    extra=(average[0]+average[2]-average[1]-average[3])/2
    assert extra==sum((cost for i,j,wt,cost in terms),F(0))/(2*n*(n-1))
    def averaged(r):
        return [F(1,2)-F(2*above+ties-1,2*(n-1)) for above,ties in r]
    assert contrasts(averaged(rank1),averaged(rank2))==average
    result=dict(n=n,gate=layout(gate), selected1=sum(gate1),selected2=sum(gate2),
                early_gate_sign_shared=wins(gate1,v),early_gate_sign_fresh=wins(gate1,w),
                switch_all_1=float(mean(v)),switch_all_2=float(mean(w)),
                mean_quota=layout(average),half_quota=layout(rows[n//2-1]),
                all_quotas_with_shift=sum(g[0]+g[2]>g[1]+g[3] for g in rows),
                all_quotas_shared_positive_crossed_negative=sum(g[0]+g[2]>0>g[1]+g[3] for g in rows),
                n_reversals=sum(t[2]==1 for t in terms), n_half=sum(t[2]<1 for t in terms))
    if details:
        result.update(quotas=[dict(k=i+1,**layout(g)) for i,g in enumerate(rows)],
                      changed_gate=[observations[i]["case"]for i in straddled],shift_exact=str(extra),
                      changed_pairs=[[observations[i]["case"],observations[j]["case"],
                                      str(weight),str(cost)] for i,j,weight,cost in terms])
    return result


def panel(rows):
    full=compare(rows,details=True)
    other=compare(rows,precision=10)
    # Recorded ten-decimal comparison scores and rechecked 24-decimal scores
    # must lead to the same substantive conclusion on every primary panel.
    for name in ("gate","half_quota","mean_quota"):
        assert max(abs(value-other[name][k]) for k,value in full[name].items())<1e-9
    choices={f"{x}/{y}":compare(rows,x,y) for x in (*ARMS[rows[0]["group"]],"median")
             for y in (*TREATMENTS,"mean")}
    leave={kind:compare([r for r in rows if r["family"]!=kind])
           for kind in sorted({r["family"] for r in rows})}
    return dict(primary=full,by_candidate=choices,leave_family=leave)


def analyze(rows):
    a=[r for r in rows if r["group"]=="bench23"]
    b=[r for r in rows if r["group"]=="bench0"]
    t=min(r["output_ns"][k]-int(r["seconds"][k]*10**9) for r in b for k in TREATMENTS)
    answer=dict(bench23=panel(a),bench0=panel(b))
    for name in ("bench2","bench3"):
        answer[name]=panel([r for r in a if r["case"].startswith(name+"-")])
    for seconds in (0,2):
        sub=[r for r in b if max(r["output_ns"][k]for k in (*ARMS["bench0"],"B1"))<=t-seconds*10**9]
        answer[f"bench0_early_{seconds}s"]=dict(cases=[r["case"]for r in sub],primary=compare(sub,details=True))
    return answer
