"""Strict support and score certificates for only the staircase input."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
from native import HERE,HOT,END,slot
from staircase import build,BLOCK,W,A,B,N,LOW
from certificate import Instance,exact_score,decimal,exp_minus


CL=10118721
DELTA=B-CL
STEP=500000000


def inequalities():
    groups={}
    def check(key,record,h,f,m,t,p,gleft):
        g=100000*h+14100*p+125000*m+161989*t+gleft
        r=1000*h+145*p+1200*m+818*t+max(0,t-1)
        d=STEP*f-450000000
        jc=W*d-DELTA*(g-LOW)
        jr=W*r-499000*(g-LOW)
        assert 4*jc>15*W*STEP and jr>5000*499000, (key,record,jc,jr)
        z=groups.setdefault(key,dict(rows=0,min_cost=[10**30],min_risk=[10**30]))
        z["rows"]+=1
        z["min_cost"]=min(z["min_cost"],[jc,record])
        z["min_risk"]=min(z["min_risk"],[jr,record])
    for x in range(14):
        for y in range(14,237+x):
            for m in (0,1):
                for t in range(14):
                    if x+m+t>14 or m+t==14 or m and y>246:
                        continue
                    if t>0 and y>264-BLOCK[t-1]:
                        continue
                    f=x*(472+x)+(14-x)*2*y-105+x*(x+1)//2
                    h=x-int(m and x>0)+2*y-15
                    pmax=max(0,233-max(77,y)) if x<=1 else 0
                    for p in sorted({0,pmax}):
                        check("middle" if x==0 else "front",[x,y,m,t,p],h,
                              f+2*p*int(x==0),m,t,p,0)
    for z in range(1,15):
        left=LOW-200000-99916*(z-1)
        assert left>=0
        for m in (0,1):
            for t in range(z-m):
                for x in range(z-m-t):
                    if x>0:
                        check("front_tail",[z,x,m,t],x+13,473+125*t,m,t,156,left)
                    else:
                        for p in (0,1,156):
                            if p or m or t:
                                f=max(153+2*p if p else 0,465*m)+125*t
                                check("marked_tail",[z,m,t,p],min(14-z,6)+z-1,f,m,t,p,left)
                            else:
                                for a in range(min(z,7)+1):
                                    u=min(14-z,6,0 if a==0 else max(2,2*a-1))
                                    for v in range(z):
                                        check("bare_tail",[z,a,v],u+v,8*a+13*v,0,0,0,left)
    return groups


def audit(doc,orders):
    assert (doc.n,doc.L,doc.Q,doc.B)==(500,1,6094284,3408059550285)
    assert doc.Q+49900000==N and 1<=doc.B<=10**15
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and t==1 for q,o,p,t in doc.items)
    assert len(doc.edges)==len(set(doc.edges))==340 and all(0<=u<v<500 for u,v in doc.edges)
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(doc.S,doc.R,strict=True))
    assert all(doc.S[501*i]==doc.R[501*i]==0 for i in range(500))
    assert doc.items[486][1:]==(49908,10000,1)
    assert all(doc.items[i][1:]==(50000,1,1) for i in range(487,500))
    assert all(doc.items[i][1:]==(0,10000-3*(i==340)-(i==344),1) for i in range(486))
    assert 920000*486+4*700000<450000000
    assert all((slot(j)-1,slot(j+1)-1) in doc.edges for j in range(1,236))
    assert all((slot(236)-1,slot(j)-1) in doc.edges for j in range(237,251))
    assert all((slot(j)-1,485) in doc.edges for j in range(237,250))
    assert all((485+i,485+j) in doc.edges for i,j in combinations(range(8,15),2))
    low,high,mid=orders
    assert low==list(range(1,501))
    assert high[:14]==[486+i for i in HOT]
    assert high[-14:]==[slot(236+i) for i in END]
    assert [high[slot(j)-1] for j in range(15,251)]==[slot(j) for j in range(1,237)]
    assert all(doc.windows[i-1]==(min(i,j),max(i,j)) for j,i in enumerate(high,1))
    assert len([1 for i,j in doc.windows if i==j])==236
    assert all(mid[slot(j+1)-1]==slot(j) for j in range(18,174))
    assert mid[slot(18)-1]==487
    assert list(BLOCK)==[175,176,177]+list(range(179,189))
    assert [mid[slot(j)-1] for j in BLOCK]==high[:13]
    assert mid[-14:]==high[-14:]
    assert all(a+b<=15 for a,b in zip(END,END[1:]))
    assert tuple(a for a in HOT if a<=7)==tuple(range(7,0,-1))
    assert tuple(a for a in HOT if a>7)==tuple(range(8,15))
    assert all((a<=7)!=(b<=7) for a,b in zip(HOT,HOT[1:]))
    tags={(i//500+1,i%500+1):(g,r) for i,(g,r) in enumerate(zip(doc.S,doc.R,strict=True)) if g or r}
    assert len(tags)==499+15+2*(14+156)
    for u,v in zip(high,high[1:]):
        assert tags.pop((u,v))==(100000,1000)
    assert tags.pop((485,486))==tags.pop((486,487))==(100000,0)
    for j in range(237,250):
        assert tags.pop((slot(j)-1,slot(j)))==(99916+int(j<=240),0)
    def test_marker(j,g,r):
        k=slot(j)
        assert doc.windows[k-2]==(k-1,k-1) and doc.windows[k]==(k+1,k+1)
        v=mid[k-1]
        left,right=tags.pop((k-1,v)),tags.pop((v,k+1))
        assert left[0]+right[0]==g and left[1]+right[1]==r
    test_marker(18,125000,1200)
    for j in range(19,175):
        test_marker(j,14100,145)
    for j in BLOCK:
        test_marker(j,161989,818+int(j<188))
    assert not tags


def verify(path):
    data,orders=build()
    assert gzip.decompress((HERE/"staircase.in.gz").read_bytes())==data
    path.write_bytes(data)
    doc=Instance(path)
    audit(doc,orders)
    rows=[]
    scores=[]
    for word,(c,g,r) in zip(orders,[(CL,LOW,0),(B,49900000,499000),(1171081469089,LOW+A,171466)],strict=True):
        judge=doc.judge(" ".join(map(str,word)).encode("ascii"))
        assert judge["valid"] and judge["cost"]==c and judge["risk_milli"]==r
        assert judge["quality_milli"]==doc.Q+g
        suffix=fee=0
        for v in reversed(word):
            _,o,p,q=doc.items[v-1]
            fee+=p+o*(suffix+q)
            suffix+=p
        pos={v:i for i,v in enumerate(word,1)}
        f=sum(v-pos[v] for v in range(487,501))
        k=sum(pos[v]<pos[487] for v in range(488,501))
        m=sum(pos[v]>pos[487] for v in range(1,487))
        discount=sum(weight*doc.items[v-1][1] for u,weight in ((341,3),(345,1))
                     for v in range(487,501) if pos[v]<pos[u])
        assert c==fee==CL+STEP*f+50000*9999*k-92*(10000*m-k)-discount
        lo,hi=exact_score(c,r,doc.Q+g,N,B)
        scores.append((lo,hi))
        rows.append({"judge":judge,"fee_terms":[f,k,m,discount],"score":[decimal(lo),decimal(hi)]})
    jc=W*(1171081469089-CL)-A*DELTA
    jr=W*171466-A*499000
    assert (jc,jr)==(159314004,8)
    grouped=inequalities()
    span=F(DELTA,B)+F(998,1000)
    p=F(N-W,W)
    assert 0<1/span-p<1
    penalty=F(CL,B)+1-span*p+F(15*STEP,4*B)
    upper=100*F(W,N)*exp_minus(penalty)[1]/span
    assert upper<F("21.763") and scores[2][0]>21774*10**21
    dlo=scores[2][0]-max(t[1] for t in scores[:2])
    dhi=scores[2][1]-max(t[0] for t in scores[:2])
    return {"sha256":sha256(data).hexdigest(),"records":rows,"third_slacks":[jc,jr],
            "groups":grouped,"all_other_below":"21.763","gap":[decimal(dlo),decimal(dhi)]}


def run():
    with TemporaryDirectory(dir=HERE,prefix="native-") as folder:
        return verify(Path(folder)/"case.in")


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
