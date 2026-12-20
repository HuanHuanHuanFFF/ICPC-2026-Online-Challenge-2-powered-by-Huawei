"""Universal inequalities for the two explicitly fixed 500-task calendars in native.py."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
from itertools import combinations
import gzip
import json
import sys

from native import fixture,slot,HERE,HOT,END

sys.path.insert(0,str(HERE.parent))
from check import Instance,exact_score,decimal
from bound import exp_minus


G0=1260884
HIGH=49900000
WEIGHT=HIGH-G0
GSTAR=17974220
RSTAR=171466


def proof_rows(discount):
    maximum=68169987-14*discount
    groups={}
    def check(group,desc,d,h,t,retained):
        gain=100000*h+148159*t+retained
        risk=1000*h+890*t
        u=WEIGHT*d-(gain-G0)*maximum
        v=WEIGHT*risk-499000*(gain-G0)
        assert u>16000*WEIGHT and v>0,(group,desc,d,h,t,u,v)
        entry=groups.setdefault(group,dict(rows=0,least_cost=[10**30,()],least_risk=[10**30,()]))
        entry["rows"]+=1
        entry["least_cost"]=min(entry["least_cost"],[u,desc])
        entry["least_risk"]=min(entry["least_risk"],[v,desc])
    for x in range(14):
        for y in range(14,237+x):
            f=x*(472+x)+(14-x)*2*y-105+x*(x+1)//2
            for t in range(14):
                if t>14-x or t>0 and y>101-t:
                    continue
                check("at_least_14",(x,y,t),10000*f-14*discount,x+2*y-15,t,0)
    for z in range(1,15):
        kept=G0-200000-(z-1)*81606
        assert 0<=kept<=G0
        for t in range(z):
            if z>=t+2:
                check("early_X",(z,t),10000*(473+147*t)-14*discount,27,t,kept)
            for h in range(min(z,7)+1):
                u=min(6,14-z,0 if h==0 else max(2,2*h-1))
                for v in range(z):
                    before=max(13*v,146*t+(z-1-t)*(z-t))
                    after=8*h+h*(h-1)//2+(z-h)*(z-h-1)//2
                    d=max(0,10000*(before+after)-14*discount)
                    check("terminal",(z,t,h,u,v),d,u+v,t,kept)
    return groups


def displaced(word):
    # Compute the exact fee difference independently from the moving-task positions.
    pos={v:j for j,v in enumerate(word,1)}
    hot=[v for v in word if v>486]
    move=sum(v-pos[v] for v in hot)
    assert move==sum(pos[v]-v for v in range(1,487))
    correction=340*sum(pos[v]<slot(175)-1 for v in hot)+468*sum(pos[v]<slot(176)-1 for v in hot)
    return 10000*move+9999*hot.index(487),correction


def physical(file,discount,judge_path):
    raw=gzip.decompress(file.read_bytes())
    data,(old,high,third)=fixture(discount)
    assert raw==data
    judge_path.write_bytes(raw)
    doc=Instance(judge_path)
    assert doc.n==500 and doc.L==1 and doc.Q==6369654 and 1<=doc.B<=10**15
    assert len(doc.edges)==len(set(doc.edges))<=5000 and all(i<j for i,j in doc.edges)
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and t==1 for q,o,p,t in doc.items)
    assert all(1<=l<=r<=500 for l,r in doc.windows)
    assert all(0<=s<=100000 and 0<=e<=1000 for s,e in zip(doc.S,doc.R))
    assert not any(doc.S[501*i] or doc.R[501*i] for i in range(500))
    assert doc.items[486][1:]==(50000,10000,1)
    assert all(doc.items[i][1:]==(50000,1,1) for i in range(487,500))
    assert all(doc.items[i][1:]==(0,10000-int(discount and i==334)*340-int(discount and i==336)*468,1)
               for i in range(486))
    hpos={v:j for j,v in enumerate(high,1)}
    assert all(doc.windows[i-1]==(min(i,hpos[i]),max(i,hpos[i])) for i in old)
    assert len([i for i,j in doc.windows if i==j])==236
    assert all((486+i-1,486+j-1) in doc.edges for i,j in combinations(range(8,15),2))
    assert all((slot(j)-1,485) in doc.edges for j in range(237,250))
    assert all(a+b<=15 for a,b in zip(END,END[1:]))
    assert list(h for h in HOT if h<=7)==list(range(7,0,-1))
    assert list(h for h in HOT if h>7)==list(range(8,15))
    assert all((a<=7)!=(b<=7) for a,b in zip(HOT,HOT[1:]))
    # The two endpoint paths and marker positions partition every nonzero edge.
    marked={(i//500+1,i%500+1):(v,w) for i,(v,w) in enumerate(zip(doc.S,doc.R)) if v or w}
    assert len(marked)==499+15+28
    for a,b in zip(high,high[1:]):
        assert marked.pop((a,b))==(100000,1000)
    assert marked.pop((485,486))==marked.pop((486,487))==(100000,0)
    for j in range(237,250):
        s,r=marked.pop((slot(j)-1,slot(j)))
        assert s>=81606 and r==0
    for t in range(164,178):
        v=third[slot(t)-1]
        x,y=marked.pop((slot(t)-1,v)),marked.pop((v,slot(t)+1))
        assert x[0]+y[0]<=148159 and x[1]+y[1]>=890
    assert not marked
    expected=10120013-808*discount
    maximum=68169987-14*808*discount
    observations=[]
    enclosures=[]
    for order,g,e in ((old,G0,0),(high,HIGH,499000),(third,GSTAR,RSTAR)):
        row=doc.judge(" ".join(map(str,order)).encode("ascii"))
        assert row["valid"] and row["risk_milli"]==e and row["quality_milli"]==doc.Q+g
        fee,future=0,0
        for v in reversed(order):
            _,o,p,t=doc.items[v-1]
            fee+=p+o*(future+t)
            future+=p
        delta,slip=displaced(order)
        d=delta-discount*slip
        assert row["cost"]==fee==expected+50000*d
        lo,hi=exact_score(fee,e,doc.Q+g,doc.Q+HIGH,doc.B)
        enclosures.append((lo,hi))
        observations.append({"judge":row,"D":d,"exact_points":[decimal(lo),decimal(hi)]})
    assert observations[1]["D"]==maximum
    if not discount:
        assert expected*3408509470013==10120013*(expected+50000*maximum)
    marker_cost=WEIGHT*observations[2]["D"]-(GSTAR-G0)*maximum
    marker_risk=WEIGHT*RSTAR-499000*(GSTAR-G0)
    assert marker_cost>0 and marker_risk>0
    stats=proof_rows(808*discount)
    slack=min(z["least_cost"][0] for z in stats.values())
    span=F(50000*maximum,doc.B)+F(998,1000)
    p=F(doc.Q+G0,WEIGHT)
    assert 0<1/span-p<1
    assert slack>16000*WEIGHT
    penalty=F(expected,doc.B)+1-span*p+F(50000*16000,doc.B)
    upper=100*F(WEIGHT,doc.Q+HIGH)*exp_minus(penalty)[1]/span
    assert upper<F(2177,100)
    assert enclosures[2][0]>2177*10**22
    dlo=enclosures[2][0]-max(t[1] for t in enclosures[:2])
    dhi=enclosures[2][1]-max(t[0] for t in enclosures[:2])
    return dict(input_sha=sha256(raw).hexdigest(),arrows=len(doc.edges),records=observations,
                marker_slacks=[marker_cost,marker_risk],proof=stats,
                other_legal_below="21.77",gap=[decimal(dlo),decimal(dhi)])


def run():
    with TemporaryDirectory(dir=HERE,prefix="check-") as folder:
        return {name:physical(HERE/(name+".in.gz"),int(name=="adjusted"),Path(folder)/"case.in")
                for name in ("full","adjusted")}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
