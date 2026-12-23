"""Three strict linear inequalities for every word of the one explicit attainment graph."""
from itertools import combinations
import json
from attain import HOT,TAIL,SLOTS

W=48401088
N=55994284
D=3408063341503
LOW=1498912
SIDE=434*23600
HI=499000
STEP=500000000


def audit_constants():
    assert 89*4870014+5*700000<450000000
    assert 5*D*5373<(5*W-118*HI)*STEP
    assert D*5598<(W-SIDE)*STEP
    assert 118*HI==5*23600*499
    assert 5*W>118*HI
    for (g,r) in ((100000,1000),(87500,675),(50000,350),(21200,154),(22800,234),
                  (130000,900),(144821,748)):
        assert HI*g>W*r
    assert HI*(21200-22800)>W*(154-234)
    assert 5*(21200-22800)>118*(154-234)
    assert 5*22800-118*234>5*2*5373
    assert 22800>2*5598
    assert HOT==(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
    assert all((a>=8)!=(b>=8) for a,b in zip(HOT,HOT[1:]))
    assert tuple(i for i in HOT if i>=8)==tuple(range(8,15))
    assert all(a+b<=16 for a,b in zip(TAIL,TAIL[1:]))
    assert SLOTS==(184,185,186,187,188,190,191,192,193,194,195,196)


def record(table,name,desc,hot_edges,step,markers,extra,side_max):
    # (g,r) bounds are for the high edges and all non-passive marks.
    # 'extra' holds p+q together with the upper bound on the first fourteen p marks.
    pplusq,front=extra
    g=100000*hot_edges+markers[0]+22800*pplusq
    r=1000*hot_edges+markers[1]+234*pplusq
    gain_only=g+47200*side_max
    g-=1600*front
    r-=80*front
    d10=max(0,10*step-9)
    middle=5373*d10+10*(LOW-g)+236*r
    risk=HI*(LOW-g)+W*r
    top=5598*d10+10*(LOW+SIDE-gain_only)
    assert middle>=10000 and risk>=1000*HI and top>=10000,(name,desc,middle,risk,top)
    group=table.setdefault(name,{"rows":0,"mixed":[10**30],"risk":[10**30],"upper":[10**30]})
    group["rows"]+=1
    for key,n in (("mixed",middle),("risk",risk),("upper",top)):
        group[key]=min(group[key],[n,desc])


def ordinary(table):
    # x,y,t,m,c,o,p,q in attain.md. An omitted special position is denoted by 0.
    for x in range(15):
        for y in range(15,1+(251 if x==14 else 236+x)):
            basic=x*(471+x)+(14-x)*(2*y-1)-105+x*(x+1)//2
            for t in range(13):
                if t and y>265-SLOTS[t-1]:
                    continue
                for m in (0,1):
                    if x+m+t>14 or (m and y>169):
                        continue
                    slots=((96,) if m else ())+SLOTS[12-t:]
                    implied=[max(y,251+i-slots[i-1-x]) if i-x<=len(slots) else y
                             for i in range(x+1,15)]
                    baseline=basic+2*sum(v-y for v in implied)
                    first=implied[0] if x==0 else 251
                    second=implied[1-x] if x<=1 else 251
                    for c in (16,17,30,233,0):
                        if c==16 and (x or y>235):
                            continue
                        if c==17 and (x>1 or y>235):
                            continue
                        yc=min(2*y-16,485)
                        if c==233:
                            yc=min(yc,48 if y<=235 else 78)
                        if c==30 and y<=235:
                            yc+=2
                        h=min(497,yc+x-int(1<=x<7))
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
                            pmax=max(0,min(64+cap,236-y)) if x<=2 else 0
                            qmax=max(0,min(87,158-y)) if x<=3 else 0
                            if forced and c==233:
                                pmax=qmax=0
                            nmax=0 if x else min(217,236-y,c-16 if c else 216,
                                                80 if m else 217,13 if o else 217,
                                                181-t if t else 217)
                            for p in sorted({0,pmax,min(66,pmax)}):
                                t1,t2=first,second
                                if p:
                                    t1=max(t1,157+p)
                                    if c==30 and p>66:
                                        t1,t2=max(t1,223),max(t2,223)
                                qs={0,qmax}
                                if qmax:
                                    qs.add(1)
                                    qs.update(v-70 for v in (t1,t2) if 70<v<70+qmax)
                                for q in sorted(qs):
                                    a,b=t1,t2
                                    if q:
                                        a,b=max(a,70+q),max(b,70+q)
                                    f=baseline+2*(a-first+b-second)
                                    side=min(nmax,78 if p else 217,165 if q else 217)
                                    desc=[x,y,t,m,c,o,p,q,f,h,side]
                                    record(table,"ordinary_"+str(min(x,2)),desc,h,f,(g,r),
                                           (p+q,min(p,cap)),side)


def zero_crossings(table):
    # Every no-crossing word is determined by the moving position c of Y16.
    for c in range(17,233):
        side=c-16
        g=LOW-200000+110000*(c<30)+98000*(c==17)
        r=400*(c==17)
        record(table,"zero",[c],2*(c==30),0,(g,r),(0,0),side)


def bare_tail(table,z):
    b=z-2
    mask=[]
    for rest in combinations(range(1,14),b):
        cold=set(rest+(14,15))
        delay=sum(14-i for i in cold if i<15)
        matches=sum(i in cold and j in cold for i,j in zip(TAIL,TAIL[1:]))
        mask.append((matches,delay))
    for v in range(z):
        costs=[d for c,d in mask if c>=v]
        if not costs:
            continue
        for a in range(min(z,7)+1):
            u=min(15-z,6,2 if b==0 else (4 if b<=2 else 6),0 if a==0 else max(2,2*a-1))
            f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+2*min(costs)
            g=LOW-200000-76839*b-100000*(a>0 and v==z-1)
            record(table,"bare",[z,a,v,u,f],u+v,f,(g,0),(0,0),217)


def terminal(table):
    for z in range(2,16):
        b=z-2
        bare_tail(table,z)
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
                            if p and (not b or x>2):
                                continue
                            for q in (0,1,87):
                                if q and (b<2 or x>3):
                                    continue
                                if not (x or m or t or extra or p or q):
                                    continue
                                f=x*(471+x)
                                for i in range(x+1,b+1):
                                    at=slots[i-x-1] if i<=x+len(slots) else 249
                                    if i==1 and p:
                                        at=min(at,95-p)
                                    if i<=2 and q:
                                        at=min(at,183-q)
                                    if i==1 and extra:
                                        at=min(at,29)
                                    f+=501+i-2*at
                                n=0 if x else min(217,13 if extra else 217,80 if m else 217,
                                       78 if p else 217,165 if q else 217,181-t if t else 217)
                                desc=[z,x,m,t,extra,p,q,f,h,n]
                                record(table,"marked_tail",desc,h,f,(g,r),
                                       (p+q,min(0 if extra else 14,p)),n)


def run():
    audit_constants()
    table={}
    ordinary(table)
    zero_crossings(table)
    terminal(table)
    return table


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

