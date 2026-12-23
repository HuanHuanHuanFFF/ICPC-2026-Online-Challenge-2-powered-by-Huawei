"""All-word counts for the two fixed graphs with 53 triple blocks."""
from bisect import bisect_right, bisect_left
import json
from blocks import THREES,P,Q,MEMBERS,SLOTS
from uniform import bare,audit_constants,W,HI,LOW,SIDE

EARLY=tuple(sorted((*THREES,*(j+1 for j in THREES))))
SECOND=tuple(j+1 for j in THREES)
THIRD=tuple(j+2 for j in THREES)


def above(start):
    return len(EARLY)-bisect_left(EARLY,start)


def advance(c,o,d1,d2,d3):
    mark=c or 232
    n=max(0,min(mark,d1,29 if o else 265)-16)
    first=max(d1,min(mark,d2))
    second=max(d2,min(mark,d3))
    return (n+bisect_right(SECOND,first)-bisect_right(SECOND,n+16)
             +bisect_right(THIRD,second)-bisect_right(THIRD,n+16))


def record(table,group,indices,h,F,g,r,p,q,n,cap,risk_cap=499,tail=False):
    charge=max(0,10*F-9)
    gain=g+100000*h+22800*(p+q)+1
    upper=5598*charge+10*(LOW+SIDE-gain-47200*n-8000*tail)
    gain-=1600*min(p,cap)
    risk=r+1000*h+234*(p+q)-80*min(p,cap)
    mixed=5373*charge+10*(LOW-gain)+236*risk
    only=HI*(LOW-gain)+W*risk
    only+=max(0,h-risk_cap)*(100000*HI-1000*W)
    assert 0<=n<=217 and h>=0 and F>=0
    assert mixed>=1000 and only>=100*HI and upper>=1000,(group,indices,h,F,n,mixed,only,upper)
    values=table.setdefault(group,dict(rows=0,mixed=[10**30],risk=[10**30],upper=[10**30]))
    values["rows"]+=1
    for key,amount in (("mixed",mixed),("risk",only),("upper",upper)):
        if amount<values[key][0]:
            values[key]=[amount,indices+[h,F,n,risk_cap]]


def calendar(table,k,visit=record):
    # k hot tasks have yet to appear at the first premature cold high edge, or k=0 if none.
    for x in range(15-k):
        offered=([251-j for j in (THREES if k==2 else EARLY)] if k
                 else range(15,1+(251 if x==14 else 236+x)))
        for Y in offered:
            y=Y-int(k==2)
            base=x*(471+x)+(14-x)*(2*y-1)-105+x*(x+1)//2
            for t in range(13):
                if not k and t and Y>265-SLOTS[t-1]:
                    continue
                if k and t>k+bisect_right(SLOTS,264-Y):
                    continue
                for m in (0,1):
                    if x+m+t>14 or (not k and m and Y>169):
                        continue
                    if k and t+m>k and Y>168:
                        continue
                    slots=((96,) if m else ())+SLOTS[12-t:]
                    delta=max(k-1,Y-266+(SLOTS[t-1] if t else 96 if m else 0)) if k else 0
                    if k:
                        assert delta<=Y-70 and t<=8
                    levels=[max(y,251+i-slots[i-x-1]) if i<=x+len(slots) and i<=14-k
                            else y for i in range(x+1,15)]
                    baseline=base+2*sum(v-y for v in levels)-2*k*(delta+2+int(k==1))
                    first=levels[0] if x==0 else 251
                    second=levels[1-x] if x<=1 else 251
                    third=levels[2-x] if x<=2 else 251
                    force=x==1 and m+t==13
                    for c in (16,17,30,233,0):
                        if k==2 and c==233:
                            continue
                        if c==16 and (x or y>235):
                            continue
                        if c==17 and (x>1 or y>235):
                            continue
                        cold=min(2*Y-16,485)
                        if c==233 and not k:
                            cold=min(cold,(48 if Y<=235 else 78)+2*above(252-Y))
                        if c==30 and Y<=235:
                            cold+=2
                        h=min(497,cold+x-int(1<=x<7))-2*((delta+1)//3)
                        risk_cap=78+2*above(251-Y)+x if c==233 and k else 499
                        for o in (0,1):
                            if o and (c==30 or x>1 or y>222 or c in (16,17) and (x or y>221)):
                                continue
                            g=110000*o+130000*m+144821*t+min(t,5)
                            r=900*m+748*t
                            if c==16:
                                g+=90000
                            if c==17:
                                g+=98000
                                r+=400
                            if c==233:
                                g+=200000
                            if x==1:
                                g+=50000
                                r+=350
                            if 1<=x<=9 and not (force and c==17):
                                g+=175000
                                r+=1350
                            cap=0 if o else (2 if force and c==30 else 14)
                            pmax=max(0,min(64+cap,238-y)) if x<=4 else 0
                            if pmax:
                                end=251-y+int(c not in (16,17))
                                pmax=min(pmax,sum((MEMBERS.get(i,(i,))[0]<=end) for i in range(17,95)))
                            qmax=max(0,min(87,160-y)) if x<=5 else 0
                            if force and c==233:
                                pmax=qmax=0
                            for p in sorted({0,pmax,min(66,pmax)}):
                                lo1,lo2=first,second
                                if p:
                                    lo1=max(lo1,155+p)
                                    if c==30 and p>66:
                                        lo1,lo2=max(lo1,223),max(lo2,223)
                                options={0,qmax,min(qmax,86)}
                                if qmax:
                                    options.add(1)
                                    options.update(v-68 for v in (lo1,lo2) if 68<v<68+qmax)
                                for q in sorted(options):
                                    a,b=lo1,lo2
                                    if q:
                                        d=68+q+2*int(q==87)
                                        a,b=max(a,d),max(b,d)
                                    F=baseline+2*(a-first+b-second)+8*int(x==1 and not(force and c==17))
                                    d1=15 if x>=1 else min(252-first,94 if p else 265,181 if q else 265)
                                    d2=15 if x>=2 else min(253-second,182 if q else 265)
                                    d3=15 if x>=3 else 254-third
                                    n=advance(c,o,d1,d2,d3)
                                    visit(table,"remaining_"+str(k),[x,Y,t,m,c,o,p,q,delta],
                                          h,F,g,r,p,q,n,cap,risk_cap)


def tail(table,visit=record,bare_case=bare):
    for c in range(17,233):
        g=LOW-200000+110000*(c<30)+98000*(c==17)
        r=400*(c==17)
        visit(table,"zero",[c],2*int(c==30),0,g,r,0,0,advance(c,c<30,250,250,250),0)
    for z in range(2,16):
        b=z-2
        bare_case(table,z)
        for x in range(b+1):
            for m in (0,1):
                for t in range(13):
                    if x+m+t>b:
                        continue
                    slots=((96,) if m else ())+SLOTS[12-t:]
                    h=x+min(15-z,6)+z-1
                    for extra in (0,1):
                        if extra and (not b or x>1):
                            continue
                        g=LOW-200000-76839*b+extra*110000
                        g+=225000*(x>0)+130000*m+144821*t+min(5,t)
                        r=1700*(x>0)+900*m+748*t
                        for p in (0,78):
                            if p and (not b or x>4):
                                continue
                            for q in (0,1,87):
                                if q and (b<2 or x>5):
                                    continue
                                if not (x or m or t or extra or p or q):
                                    continue
                                F=x*(471+x)
                                for i in range(x+1,b+1):
                                    at=slots[i-x-1] if i<=x+len(slots) else 249
                                    if i==1 and p:
                                        at=min(at,97-p)
                                    if i<=2 and q:
                                        at=min(at,185-q)
                                    if i==1 and extra:
                                        at=min(at,29)
                                    F+=501+i-2*at
                                d1=min(15 if x else (slots[0] if slots else 249),
                                       29 if extra else 249,94 if p else 250,181 if q else 250)
                                d2=min(15 if x>=2 else (slots[1-x] if len(slots)>1-x else 249),
                                       182 if q else 250)
                                d3=15 if x>=3 else 249
                                n=advance(233,extra,d1,d2,d3)
                                visit(table,"tail",[z,x,t,m,extra,p,q],h,F,g,r,p,q,n,
                                      0 if extra else 14,tail=True)


def run():
    audit_constants()
    assert len(P)==25 and len(Q)==28 and len(set(MEMBERS))==159
    assert len(EARLY)==len(set(EARLY))==106
    assert all(i+2 not in EARLY for i in EARLY if i+1 in EARLY)
    assert max(EARLY)==178
    assert 175000>8*5598 and 5*175000-118*1350>5*8*5373
    assert 100000*HI>1000*W and 2*(100000-23600)>12*5598
    # Two final hot tasks permit at most one ordinary low entry and one low end arc.
    loss=100000+76840
    for i in EARLY:
        Y=251-i
        assert 2*Y-16-2*((Y-70+1)//3)-2*above(i)-15>=111
    assert 111*(100000-23600)>loss+4*234*5598
    assert 63*(100000*HI-1000*W)>loss*HI
    table={}
    for k in (0,1,2):
        calendar(table,k)
    tail(table)
    return table


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

