"""Coverage inequalities for one fixed pair of 500-task graphs.
No permutations are searched. Every bound concerns aggregates of the named graph.
"""
from collections import Counter
from hashlib import sha256
from itertools import combinations, pairwise
from build import HERE, HOT, S, Y, L, H, U, W, G0
import json
import sys

D=H-L
STEP=500000000
DROP=89*4870014+5*700000


def constants():
    assert DROP<450000000
    assert S==(185,186,187,189,190,191,192,193,194,195,196,197)
    assert HOT==(8,6,9,5,10,4,11,3,12,7,2,14,13,1)
    assert HOT[HOT.index(7)+1]==2
    assert 14 not in HOT[:11] and HOT[0]==8
    assert 499000*23500>W*235
    assert 23500*D>W*2*STEP
    assert (170000-100000)*499000>W*(1300-1000)
    for g,r in [(100000,1000),(85000,650),(159913,846)]:
        assert g*499000>W*r and g>0
    assert (1,14)==Y[-2:]


def thermal():
    # Test all subsets of the 13 high edges between hot tasks.
    table=[[0]*8 for b in range(14)]
    cases=Counter()
    for bits in range(8192):
        use=[e for k,e in enumerate(pairwise(HOT)) if bits>>k&1]
        touch={i for e in use for i in e}
        latest=list(range(15))
        for i,j in use:
            if min(i,j)<=7:
                latest[i]=min(latest[i],7)
                latest[j]=min(latest[j],7)
        # Native precedence + marked adjacency all point forward in HOT.
        for i in reversed(HOT):
            for j in HOT[HOT.index(i)+1:]:
                if i<j or (i,j) in use:
                    latest[i]=min(latest[i],latest[j]-1)
        if any(latest[i]<0 for i in touch):
            cases["negative"]+=1
            continue
        if any(sum(latest[i]<=t for i in touch)>t+1 for t in range(15)):
            cases["terminal_prefix"]+=1
            continue
        before=max(sum(v<=t for v in latest[1:])-t-1 for t in range(15))
        a0=sum(v<=7 for v in latest[8:])
        seen=False
        for b in range(14):
            if b<before or len(touch)>14-b:
                continue
            for a in range(a0,min(b+1,7)+1):
                seen=True
                table[b][a]=max(table[b][a],len(use))
        cases["retained" if seen else "capacity"]+=1
    assert sum(cases.values())==8192
    assert all(t<=2*a+1 for row in table for a,t in enumerate(row))
    return table,dict(cases)


def marks(h,k,m,t,p,q):
    # Names k and m stand for the two early hot marks, h for high edges.
    g=100000*h+170000*(k+m)+159913*t+int(t>0)+23500*(p+q)
    r=1000*h+1300*(k+m)+846*t-int(t>0)+235*(p+q)
    return g,r


def margins(g,r,f):
    return ((G0-g)*D+W*max(0,STEP*f-DROP),
            (G0-g)*499000+W*r)


def record(table,group,desc,g,r,f):
    costs,risks=margins(g,r,f)
    assert costs>5000*D and risks>5000*499000,(group,desc,g,r,f)
    row=table.setdefault(group,dict(count=0,cost=[10**30],risk=[10**30]))
    row['count']+=1
    for label,v in [('cost',costs),('risk',risks)]:
        row[label]=min(row[label],[v,list(desc),g,r,f])


def relaxed(trials,group,desc,g,r,f):
    # Retain earlier unsuccessful sufficient-condition tests as diagnostics.
    c,d=margins(g,r,f)
    if group=="prefix":
        c=(G0-g)*(8*D+499000*U)+W*(8*max(0,STEP*f-DROP)+U*r)
    assert d>0
    if c<=0:
        row=trials.setdefault(group,dict(count=0,minimum=[10**30]))
        row['count']+=1
        row['minimum']=min(row['minimum'],[c,list(desc),g,r,f])


def ordinary(table,trials):
    for x in range(15):
        for y in range(14,1+(250 if x==14 else 236+x)):
            for m in (0,1):
                if m and y>189:
                    continue
                for t in range(13):
                    if x+t+m>14 or t and y>264-S[t-1]:
                        continue
                    k=int(1<=x<=7 and not (x==1 and m and t==12))
                    h=min(497,x+2*y-15-int(x==1 and k))
                    slots=((75,) if m else ())+S[12-t:]
                    base=[y]*(14-x)
                    for i,slot in enumerate(slots,x+1):
                        base[i-x-1]=max(y,250+i-slot)
                    f=x*(472+x)+sum(2*b-i for i,b in enumerate(base,x+1))
                    first=base[0] if x==0 else 250
                    second=base[1-x] if x<=1 else 250
                    pmax=max(0,min(60,237-y)) if x<=1 else 0
                    qmax=max(0,min(109,177-y)) if x<=2 else 0
                    for p in sorted({0,pmax}):
                        a=max(first,177+p) if p else first
                        checks={0,qmax}
                        if qmax:
                            checks.add(1)
                            checks.update(z-68 for z in (a,second) if 68<z<68+qmax)
                        for q in sorted(checks):
                            one,two=a,second
                            if q:
                                one,two=max(a,68+q),max(second,68+q)
                            f0=f+2*(one+two-first-second)
                            g,r=marks(h,k,m,t,p,q)
                            desc=(x,y,m,t,k,h,p,q)
                            record(table,"ordinary_"+str(min(3,x)),desc,g,r,f0)
                            if x==1 and k:
                                relaxed(trials,"prefix",desc,g+100000,r+1000,f0)


def terminal(table,trials,hot):
    cold_masks=0
    for b in range(14):
        z=b+1
        for cut in combinations(range(1,14),b):
            cold_masks+=1
            labels=set(cut)|{14}
            v=sum(i in labels and j in labels for i,j in pairwise(Y))
            delay=2*sum(14-j for j in labels)
            for a in range(min(z,7)+1):
                f=delay+8*a+a*(a-1)//2+(z-a)*(z-a-1)//2
                u=hot[b][a]
                g,r=marks(v+u,0,0,0,0,0)
                low=G0-200000-99916*b
                desc=(b,a,u,v,sorted(labels))
                record(table,"no_marks",desc,g+low,r,f)
                old=min(14-z,2*a+1)
                relaxed(trials,"bare",desc,low+100000*(v+old),1000*(v+old),f)
        for x in range(b+1):
            for m in (0,1):
                for t in range(13):
                    if x+m+t>b:
                        continue
                    slots=((75,) if m else ())+S[12-t:]
                    for p in (0,60):
                        if p and (b<1 or x>1):
                            continue
                        for q in (0,1,109):
                            if q and (b<2 or x>2):
                                continue
                            if not x+m+t+p+q:
                                continue
                            f=x*(472+x)
                            for i in range(x+1,b+1):
                                pos=slots[i-x-1] if i<=x+len(slots) else 249
                                if p and i==1:
                                    pos=min(pos,74-p)
                                if q and i<=2:
                                    pos=min(pos,184-q)
                                f+=500+i-2*pos
                            h=x+b+max(hot[b])
                            g,r=marks(h,int(x>0),m,t,p,q)
                            low=G0-200000-99916*b
                            desc=(b,x,m,t,p,q,h)
                            record(table,"marked",desc,g+low,r,f)
                            g1,r1=marks(x+min(13,3*z),int(x>0),m,t,p,q)
                            relaxed(trials,"marked",desc,g1+low,r1,f)
    assert cold_masks==8192
    return cold_masks


if __name__=="__main__":
    constants()
    hot,summary=thermal()
    table={}
    trials={}
    ordinary(table,trials)
    cold=terminal(table,trials,hot)
    result=dict(thermal=hot,counts=summary,cold=cold,table=table,unresolved=trials)
    text=json.dumps(result,indent=2)+"\n"
    path=HERE/"cover.json"
    if "--record" in sys.argv:
        with path.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert path.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
