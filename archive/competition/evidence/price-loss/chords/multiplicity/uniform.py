"""All-word bounds for the one 80-pair multiplicity graph."""
from bisect import bisect_right
from itertools import combinations
import json

from many import START,END,HOT,TAIL,SLOTS
from planes import W,HI,LOW,SIDE,audit_constants

def advance(c,o,d1,d2):
    # The initial continuous run can be followed by one additional mark per reversed pair.
    before=c or 232
    first=max(0,min(before,d1,29 if o else 265)-16)
    last=max(d1,min(before,d2))
    return first+bisect_right(END,last)-bisect_right(END,first+16)


def record(table,name,desc,h,charge,g,r,p,q,cap,n,tail=False):
    g+=100000*h+22800*(p+q)
    r+=1000*h+234*(p+q)
    d10=max(0,10*charge-9)
    top=5598*d10+10*(LOW+SIDE-g-47200*n-1-8000*tail)
    g-=1600*min(p,cap)
    r-=80*min(p,cap)
    mix=5373*d10+10*(LOW-g-1)+236*r
    risk=HI*(LOW-g-1)+W*r
    assert mix>=1000 and risk>=100*HI and top>=1000,(name,desc,mix,risk,top)
    group=table.setdefault(name,dict(rows=0,mixed=[10**30],risk=[10**30],upper=[10**30]))
    group["rows"]+=1
    for key,amount in (("mixed",mix),("risk",risk),("upper",top)):
        if amount<group[key][0]:
            group[key]=[amount,desc]


def ordered(table,early_edge):
    # For a cold high edge earned behind thirteen hot tasks, use the earliest such label.
    for x in range(14 if early_edge else 15):
        values=[251-j for j in START] if early_edge else range(15,1+(251 if x==14 else 236+x))
        for y in values:
            base=x*(471+x)+(14-x)*(2*y-1)-105+x*(x+1)//2-2*int(early_edge)
            for t in range(13):
                if not early_edge and t and y>265-SLOTS[t-1]:
                    continue
                if early_edge and t>1+bisect_right(SLOTS,264-y):
                    continue
                for m in (0,1):
                    if x+m+t>14 or (not early_edge and m and y>169):
                        continue
                    if early_edge and t and m and y>168:
                        continue
                    slots=((96,) if m else ())+SLOTS[12-t:]
                    if early_edge:
                        extra=max(0,y-266+(SLOTS[t-1] if t else 96 if m else 0))
                        assert 0<=extra<=y-70
                    else:
                        extra=0
                    implied=[max(y,251+i-slots[i-1-x]) if i<=x+len(slots) and
                             (not early_edge or i<14) else y for i in range(x+1,15)]
                    baseline=base-2*extra+2*sum(v-y for v in implied)
                    first=implied[0] if x==0 else 251
                    second=implied[1-x] if x<=1 else 251
                    for c in (16,17,30,233,0):
                        if early_edge and c==233:
                            continue
                        if c==16 and (x or y>235):
                            continue
                        if c==17 and (x>1 or y>235):
                            continue
                        cold=min(2*y-16,485)
                        if c==233:
                            cold=min(cold,(48 if y<=235 else 78)+2*sum(i>=252-y for i in START))
                        if c==30 and y<=235:
                            cold+=2
                        h=min(497,cold+x-int(1<=x<7))-extra
                        assert baseline>1 and h>=0
                        for o in (0,1):
                            if o and (c==30 or x>1 or y>222 or c in (16,17) and (x or y>221)):
                                continue
                            g=110000*o+130000*m+144821*t+min(5,t)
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
                            forced=x==1 and m+t==13
                            if 1<=x<=9 and not (forced and c==17):
                                g+=175000
                                r+=1350
                            cap=0 if o else (2 if forced and c==30 else 14)
                            pmax=max(0,min(64+cap,237-y)) if x<=3 else 0
                            qmax=max(0,min(87,159-y)) if x<=4 else 0
                            if forced and c==233:
                                pmax=qmax=0
                            for p in sorted({0,pmax,min(66,pmax)}):
                                t1,t2=first,second
                                if p:
                                    t1=max(t1,156+p)
                                    if c==30 and p>66:
                                        t1,t2=max(t1,223),max(t2,223)
                                qs={0,qmax,min(qmax,86)}
                                if qmax:
                                    qs.add(1)
                                    qs.update(v-69 for v in (t1,t2) if 69<v<69+qmax)
                                for q in sorted(qs):
                                    a,b=t1,t2
                                    if q:
                                        threshold=69+q+int(q==87)
                                        a,b=max(a,threshold),max(b,threshold)
                                    charge=baseline+2*(a-first+b-second)
                                    d1=15 if x else min(252-first,94 if p else 265,181 if q else 265)
                                    d2=15 if x>=2 else min(253-second,182 if q else 265)
                                    n=advance(c,o,d1,d2)
                                    desc=[x,y,t,m,c,o,p,q,h,charge,n,extra]
                                    key=("thirteen_" if early_edge else "ordinary_")+str(min(x,2))
                                    record(table,key,desc,h,charge,g,r,p,q,cap,n)


def small_fee(table):
    # For c=16, a nonempty collection of inverted pairs costs exactly one
    # unit in the middle plane per inversion. The unchanged U at c=233 is unique.
    for k in range(1,81):
        assert 47200*k<SIDE
        assert k*(2000*W-47199*HI)>100*HI
        assert k*(2000*118-47199*5)==5*k
    for c in range(17,233):
        g=LOW-200000+110000*(c<30)+98000*(c==17)
        r=400*(c==17)
        record(table,"zero",[c],2*(c==30),0,g,r,0,0,0,advance(c,c<30,250,250))


def bare(table,z):
    b=z-2
    masks=[]
    for other in combinations(range(1,14),b):
        cold=set(other+(14,15))
        matches=sum(i in cold and j in cold for i,j in zip(TAIL,TAIL[1:]))
        masks.append((matches,sum(14-i for i in cold if i<15)))
    for v in range(z):
        costs=[cost for m,cost in masks if m>=v]
        if not costs:
            continue
        for a in range(min(z,7)+1):
            u=min(15-z,6,2 if b==0 else 4 if b<=2 else 6,0 if not a else max(2,2*a-1))
            f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+2*min(costs)
            g=LOW-200000-76839*b-100000*(a>0 and v==z-1)
            record(table,"bare",[z,a,v,u,f],u+v,f,g,0,0,0,0,217,True)


def terminal(table):
    for z in range(2,16):
        b=z-2
        bare(table,z)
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
                            if p and (not b or x>3):
                                continue
                            for q in (0,1,87):
                                if q and (b<2 or x>4):
                                    continue
                                if not (x or m or t or extra or p or q):
                                    continue
                                f=x*(471+x)
                                for i in range(x+1,b+1):
                                    at=slots[i-x-1] if i<=x+len(slots) else 249
                                    if i==1 and p:
                                        at=min(at,96-p)
                                    if i<=2 and q:
                                        at=min(at,184-q)
                                    if i==1 and extra:
                                        at=min(at,29)
                                    f+=501+i-2*at
                                d1=min(15 if x else (slots[0] if slots else 249),
                                       29 if extra else 249,94 if p else 250,181 if q else 250)
                                d2=min(15 if x>=2 else (slots[1-x] if len(slots)>1-x else 249),
                                       182 if q else 250)
                                n=advance(233,extra,d1,d2)
                                desc=[z,x,t,m,extra,p,q,f,n]
                                record(table,"tail",desc,h,f,g,r,p,q,0 if extra else 14,n,True)


def run():
    audit_constants()
    assert len(START)==len(END)==80 and max(START)==178
    assert all(b-a>=2 for a,b in zip(START,START[1:]))
    # Charge for a one-unit reduction in the actual late cold count.
    assert 100000>2*5598 and 100000-23600>2*5373 and 100000*HI>W*1000
    # If the last hot task is in the terminal region, the extra 111 high edges
    # of the relaxed bound cover the remaining low bonus and the last displacement.
    assert 111*(100000*HI-W*1000)>HI*100000
    assert 111*(100000-23600)>100000+5598*(2*234-15)
    table={}
    ordered(table,False)
    ordered(table,True)
    small_fee(table)
    terminal(table)
    return table


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

