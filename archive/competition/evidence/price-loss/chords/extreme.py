"""Saturated anchor fixture. Every activity is one of two fixed named chains."""
from hashlib import sha256
import gzip
import json
import sys
from fractions import Fraction as F
from pathlib import Path
from tempfile import TemporaryDirectory
from math import comb

from bound import exp_minus
from check import HERE, Instance, exact_score, decimal
from fixtures import millidecimal

SIZE=500
HIGH=49900000
DELTA=1497081659675
BASE=6942732
BUDGET=1497088692262
TAG=17146700
X=list(range(2,17,2))
Y=list(range(18,501,2))
L=Y+X
U=X+Y
M=Y[:24]+X[:3]+Y[24:241]+X[3:5]+Y[241:]+X[5:]


def materialize(v):
    w=list(range(1,501))
    w[1::2]=v
    return w


def balance(total,n):
    a,b=divmod(total,n)
    return [a]*(n-b)+[a+1]*b


def make():
    y=(balance(139839,24)+balance(1163179,209)+[10000]*4+[9681]+[10000]*4)
    assert len(y)==242 and sum(y)==1392699
    anchor={i:(10000-2*int(i==27) if 9<=i<=243 else 1) for i in range(1,251)}
    price=[0]*501
    output=[0]*501
    for i in range(1,251):
        price[2*i-1]=anchor[i]
        price[2*i]=1 if i<=8 else y[i-9]
        output[2*i]=50000*int(i<=8)
        output[2*i-1]=int(i in (246,250))
    # The target's first 24 Y labels have low-end slots. During the next
    # interval exactly three X labels precede each designated Y label.
    rewards={}
    prefix=paid=0
    for j in range(25,242):
        for i in range(1,4):
            h=2*(i+j)-1
            prefix+=50000*(y[j-1]+price[h])+output[h]*(y[j-1]-1)
        wanted=(HIGH*prefix+DELTA-1)//DELTA
        rewards[Y[j-1]]=wanted-paid
        paid=wanted
    rewards[Y[-1]]=TAG-paid
    extra=TAG//100-sum(v//100 for v in rewards.values())
    assert 0<=extra<len(rewards)
    risks={v:r//100+(i<extra) for i,(v,r) in enumerate(rewards.items())}
    declared={}
    for var in (L,U,M):
        for t,id_ in enumerate(var,1):
            if var is U:
                g,r=(200000,2000) if t!=250 else (100000,1000)
            elif var is M:
                g,r=rewards.get(id_,0),risks.get(id_,0)
            else:
                g,r=0,0
            incident=[(2*t-1,id_)]
            if t<250:
                incident.append((id_,2*t+1))
            for k,pair in enumerate(incident):
                a=(g+k)//len(incident)
                b=(r+k)//len(incident)
                assert 0<=a<=100000 and 0<=b<=1000
                if pair in declared:
                    assert declared[pair]==(a,b)
                declared[pair]=(a,b)
    rows=[f"500 1 {BUDGET}"]
    for i in range(1,501):
        rows.append(f"{millidecimal(15656+int(i<=362))} {output[i]} {price[i]} 1")
    for layer in (0,1):
        for u in range(1,501):
            cells=[]
            for v in range(1,501):
                default=(0,0 if u==v else 1000)
                value=declared.get((u,v),default)[layer]
                cells.append(str(value//1000) if value%1000==0 else millidecimal(value))
            rows.append(" ".join(cells))
    rows+=["248"]+[f"{v} {v+2}" for v in range(2,499,2) if v!=16]
    rows+=[f"{v} {v}" if v%2 else "1 500" for v in range(1,501)]
    return ("\n".join(rows)+"\n").encode("ascii")


def verify(raw,path):
    path.write_bytes(raw)
    g=Instance(path)
    assert (g.n,g.L,g.B,g.Q)==(500,1,BUDGET,7828362)
    assert g.edges==[(i,i+2) for i in range(1,498,2) if i!=15]
    assert g.windows==[(v,v) if v%2 else (1,500) for v in range(1,501)]
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and t==1 for q,o,p,t in g.items)
    assert all(0<=r<=1000 and 0<=s<=100000 for r,s in zip(g.R,g.S))
    assert not any(g.S[j*501] or g.R[j*501] for j in range(500))
    def activity(v,t):
        pairs=[(2*t-1,v)]+([(v,2*t+1)] if t<250 else [])
        return tuple(sum(mat[(u-1)*500+w-1] for u,w in pairs) for mat in (g.S,g.R))
    def report(var):
        order=materialize(var)
        d=g.judge(" ".join(map(str,order)).encode("ascii"))
        assert d["valid"]
        cost=future=0
        for v in reversed(order):
            _,o,p,q=g.items[v-1]
            cost+=p+o*(future+q)
            future+=p
        assert cost==d["cost"]
        interval=exact_score(cost,d["risk_milli"],d["quality_milli"],g.Q+HIGH,g.B)
        return d,interval
    records=[report(t) for t in (L,U,M)]
    assert [d["cost"]-BASE for d,_ in records]==[0,DELTA,514429059999]
    assert [d["quality_milli"]-g.Q for d,_ in records]==[0,HIGH,TAG]
    assert [d["risk_milli"] for d,_ in records]==[0,HIGH//100,TAG//100]
    allowed=0
    debt=0
    for t in range(1,251):
        for v in U:
            val,risk=activity(v,t)
            known=v in (L[t-1],U[t-1],M[t-1])
            if not known:
                assert val==0 and risk>=1000
                continue
            allowed+=1
            if U[t-1]==v:
                assert val==(100000 if t==250 else 200000) and 100*risk==val
            if L[t-1]==v:
                assert val==risk==0
            if M[t-1]==v:
                if v in X or v in Y[:24]:
                    assert val==risk==0
                assert abs(100*risk-val)<=99
                debt+=max(0,val-100*risk)
    # Count words made of declared slots by keeping only the two chain lengths.
    paths={(0,0):1}
    for i in range(250):
        nexts={}
        for (a,b),ways in paths.items():
            labels={L[i],U[i],M[i]}
            if a<8 and X[a] in labels:
                nexts[a+1,b]=nexts.get((a+1,b),0)+ways
            if b<242 and Y[b] in labels:
                nexts[a,b+1]=nexts.get((a,b+1),0)+ways
        paths=nexts
    assert paths=={(8,242):3}
    # Compute a cell as the fee difference on exactly three real tasks Y,H,X.
    w=[]
    for i,x in enumerate(X,1):
        row=[]
        for j,y in enumerate(Y,1):
            h=2*(i+j)-1
            def cost(seq):
                bill=tokens=0
                for v in seq:
                    _,o,p,q=g.items[v-1]
                    bill+=p*tokens+q*o
                    tokens+=o
                return bill
            row.append(cost((x,h,y))-cost((y,h,x)))
        w.append(row)
    assert min(map(min,w))>0 and sum(map(sum,w))==DELTA
    # No target-only Y slot: check the complete Cartesian range of extreme prefix/suffix counts.
    other=[]
    for x in range(8):
        for y in range(242):
            if not (x or y):
                continue
            extra=sum(map(sum,w[:x]))+sum(sum(t[242-y:]) for t in w[x:])
            gap=extra*HIGH-(200000*x+max(0,2*y-1)*100000)*DELTA
            assert gap>0
            other.append(gap)
    assert min(sum(t[:24])*HIGH-200000*DELTA for t in w)>0
    debt3=[0]
    tails=[]
    tally=0
    for j in range(25,242):
        gain=activity(Y[j-1],j+3)[0]
        assert gain>0
        tally+=gain
        uplift=sum(sum(t[24:j]) for t in w[:3])
        debt3.append(tally*DELTA-uplift*HIGH)
        assert 0<=debt3[-1]<DELTA
        suffix=sum(sum(t[j:]) for t in w)
        slack=suffix*HIGH-(2*(242-j)-1)*100000*DELTA-debt3[-1]
        assert slack>0
        tails.append((slack,j))
    last=activity(Y[-1],247)[0]
    assert last+tally==TAG
    final=sum(t[-1] for t in w[:5])*HIGH-last*DELTA
    assert final>debt3[-1] and sum(t[-1] for t in w[:3])*HIGH>DELTA
    # Any other word has at least one whole unmarked slot. Bound the entire
    # quality-risk continuum for those words by the maximum of the smooth chord.
    ratio=F(g.Q,HIGH)
    d=F(DELTA,g.B)+F(998,1000)
    exponent=1-d*ratio+F(BASE,g.B)+F(100000-250*99,50000000)
    invisible=100*exp_minus(exponent)[1]/((1+ratio)*d)
    assert invisible<F("21.75")
    lower=records[-1][1][0]-max(z[1][1] for z in records[:2])
    upper=records[-1][1][1]-max(z[1][0] for z in records[:2])
    return {"unpacked_sha":sha256(raw).hexdigest(),"geometry":comb(250,8),
            "declared_slots":allowed,"declared_words":paths[8,242],"maximum_local_debt_sum":debt,
            "prefix_suffix_cases":len(other),"minimum_slack":min(other),
            "third_row_envelopes":len(tails),"smallest_tail_slack_and_cut":min(tails),
            "final_gain_milli":last,"final_slack":final-debt3[-1],
            "any_other_below":"21.75","records":[{"judge":r,"bounds":list(map(decimal,x))} for r,x in records],
            "exact_gap_interval":[decimal(lower),decimal(upper)]}


def run(create):
    raw=make()
    target=HERE/"extreme.in.gz"
    if create:
        with target.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    assert gzip.decompress(target.read_bytes())==raw
    with TemporaryDirectory(dir=HERE,prefix="extreme-") as folder:
        return verify(raw,Path(folder)/"instance.in")


if __name__=="__main__":
    print(json.dumps(run(sys.argv[1:]==["--write-new"]),indent=2))
