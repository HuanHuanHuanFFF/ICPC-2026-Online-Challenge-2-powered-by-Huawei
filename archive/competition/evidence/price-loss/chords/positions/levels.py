"""Scalar certificates for precisely the two extra hot-position pairs in seats.py."""
from itertools import combinations
import json

from seats import FRAMES,HOT,TAIL

W,HI,LOW,D=48401088,499000,1498912,3408063341503
SIDE=23600*433


def constants(frame):
    assert frame.early in (5,9) and 2*frame.second-14 in (90,264)
    assert D*5601<(W-SIDE)*500000000
    assert 5*D*5373<(5*W-118*HI)*500000000
    assert 89*4870014+5*700000<450000000
    # Replace the sole possible high edge in the first block by the first hot marker.
    assert 175000-100000>9*5601
    assert (175000-100000)*5-118*(1350-1000)>9*5*5373
    assert (175000-100000)*HI>W*(1350-1000)
    for g,r in [(100000,1000),(175000,1350),(85000,450),(50000,350),(98000,400),
                (16000,164),(21200,154),(29200,300),(180000,1400),
                (frame.gain//10,frame.risk//10+1)]:
        assert HI*g>W*r
    assert HI*(21200-16000)>W*(154-164)
    assert 5*16000-118*164>5*2*5373 and 16000>2*5601
    assert HOT==(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
    assert TAIL==(8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)


def test(table,kind,desc,F,g,r,p,q,front,side):
    # All three forms use the same upper bound on the first fourteen one-seat delays.
    n=min(p,front)
    g+=16000*p+5200*n+29200*q
    r+=164*p-10*n+300*q
    step=max(0,10*F-9)
    mixed=5373*step+10*(LOW-g)+236*r
    risk=(LOW-g)*HI+W*r
    top=5601*step+10*(LOW+SIDE-g-23600*min(433,2*side))
    assert mixed>=10000 and risk>=1000*HI and top>=10000,(kind,desc,mixed,risk,top)
    group=table.setdefault(kind,dict(rows=0,mixed=[10**30],risk=[10**30],upper=[10**30]))
    group["rows"]+=1
    for key,value in (("mixed",mixed),("risk",risk),("upper",top)):
        if value<group[key][0]:
            group[key]=[value,desc]


def stationary(table):
    for c in range(17,233):
        g=LOW-200000+110000*(c<30)+98000*(c==17)+200000*(c==30)
        r=400*(c==17)+2000*(c==30)
        test(table,"zero",[c],0,g,r,0,0,0,c-16)
    # For the bare last sixteen positions the old geometry, fee and reward bounds
    # are unchanged. That proof already allowed the entire third supporter's bonus.
    from planes import bare_tail
    for z in range(2,16):
        bare_tail(table,z)


def known(frame,m,t,v):
    # Latest possible slots for the counted hot markers.
    j=frame.joint
    return ((frame.second,) if m else ())+((j,j+1)[2-v:])+frame.rest[10-t:]


def rewards(frame,m,t,v):
    return (180000*m+85000*v+100000*(v==2)+t*(frame.gain//10)+min(t,frame.gain%10),
            1400*m+450*v+1000*(v==2)+t*(frame.risk//10)+max(0,t-10+frame.risk%10))


def body(table,frame):
    f=frame.f
    e,j,b=frame.early,frame.joint,frame.second
    ptotal,qtotal=b-18,j-b-1
    for x in range(15):
        for y in range(15,238+x):
            cold=2*y-16-int(y>=266-j)
            for t in range(11):
                if t and y>265-frame.rest[t-1]:
                    continue
                for v in range(3):
                    if v and y>266-j-v:
                        continue
                    for m in (0,1):
                        if x+t+v+m>14 or (m and y>265-b):
                            continue
                        fixed=known(frame,m,t,v)
                        g0,r0=rewards(frame,m,t,v)
                        full=(x==1 and m+t+v==13)
                        late=(x<=1 and m+t+v==13)
                        caps=[]
                        for offset in (x,max(1,x)):
                            upper=[min(251+i-y,14-x+i if i<=x else 250) for i in range(1,15)]
                            for i,pos in enumerate(fixed,offset):
                                upper[i]=min(upper[i],pos)
                            caps.append((upper[0],upper[1],6909-sum(map(f,upper[2:]))))
                        for c in (16,17,30,233,0):
                            if c==16 and (x or y>235):
                                continue
                            if c==17 and (x>1 or y>235):
                                continue
                            h=min(cold,48 if y<=235 else 78) if c==233 else cold
                            h+=2*int(c==30 and y<=235)+x
                            early=1<=x<=15-e and not (full and c==17)
                            h-=int(early and x==1)
                            h=min(h,497-int(v==2))
                            for o in (0,1):
                                if o and (c==30 or x>1 or y>222 or c in (16,17) and (x or y>221)):
                                    continue
                                g=g0+100000*h+110000*o+90000*(c==16)+98000*(c==17)+200000*(c==233)
                                r=r0+1000*h+400*(c==17)
                                if x<=1 and c!=16 and not (o and c==17):
                                    g+=50000
                                    r+=350
                                if early:
                                    halves=1 if x==15-e else 2
                                    g+=87500*halves
                                    r+=675*halves
                                front=0 if o else (2 if late and c==30 else 14)
                                pmax=max(0,min(ptotal-14+front,236-y)) if x<=2 else 0
                                qmax=max(0,min(qtotal,254-b-y)) if x<=3 else 0
                                if late and c==233:
                                    pmax=qmax=0
                                nmax=0 if x else min(217,236-y,c-16 if c else 216,13 if o else 217,
                                                      fixed[0]-16 if fixed else 217)
                                for p in sorted({0,pmax,min(ptotal-12,pmax)}):
                                    a1,a2,base=caps[int(p>0)]
                                    n=min(nmax,ptotal if p else 217)
                                    if p:
                                        a1=min(a1,b-1-p)
                                        if c==30 and p>ptotal-12:
                                            a1,a2=min(a1,29),min(a2,29)
                                    choices={0,qmax}
                                    if qmax:
                                        choices.add(1)
                                        choices.update(u for u in (j-1-a1,j-1-a2,j-18-n) if 1<u<qmax)
                                    for q in sorted(choices):
                                        at=j-1-q if q else 250
                                        side=min(n,j-18-q if q else 217)
                                        charge=base-f(min(at,a1))-f(min(at,a2))
                                        charge+=(14-e)*int(early and x==1)
                                        desc=[x,y,t,v,m,c,o,p,q,charge,side]
                                        test(table,"middle_"+str(min(2,x)),desc,charge,g,r,p,q,front,side)


def tail(table,frame):
    j,b=frame.joint,frame.second
    ptotal,qtotal=b-18,j-b-1
    for z in range(2,16):
        before=z-2
        for x in range(before+1):
            h=x+min(15-z,6)+z-1
            for m in (0,1):
                for t in range(11):
                    for v in range(3):
                        if x+t+v+m>before:
                            continue
                        fixed=known(frame,m,t,v)
                        g0,r0=rewards(frame,m,t,v)
                        for extra in (0,1):
                            if extra and (not before or x>1):
                                continue
                            for left in (0,1):
                                if left and (x>1 or not before):
                                    continue
                                if x==0 and (left or extra) and m+t+v==before:
                                    continue
                                g=LOW-200000-76839*before+110000*extra+g0+100000*h
                                g+=175000*(x>0)+50000*left
                                r=r0+1000*h+1350*(x>0)+350*left
                                for p in (0,ptotal):
                                    if p and (not before or x>2):
                                        continue
                                    for q in (0,1,qtotal):
                                        if q and (before<2 or x>3):
                                            continue
                                        if not (x or m or t or v or left or extra or p or q):
                                            continue
                                        charge=x*(472+x)
                                        for i in range(x+1,before+1):
                                            at=fixed[i-x-1] if i<=x+len(fixed) else 249
                                            if i==1 and p:
                                                at=min(at,b-1-p)
                                            if i<=2 and q:
                                                at=min(at,j-1-q)
                                            if i==1 and extra:
                                                at=min(at,29)
                                            if i==1 and left:
                                                at=min(at,15)
                                            charge+=486+i-frame.f(at)
                                        side=0 if x or left else min(217,13 if extra else 217,
                                              ptotal if p else 217,j-19 if q else 217,
                                              fixed[0]-16 if fixed else 217)
                                        desc=[z,x,m,t,v,extra,left,p,q,charge,side]
                                        test(table,"tail",desc,charge,g,r,p,q,0 if extra else 14,side)


def run():
    results={}
    for frame in FRAMES:
        constants(frame)
        table={}
        stationary(table)
        body(table,frame)
        tail(table,frame)
        results[frame.label]=table
    return results


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

