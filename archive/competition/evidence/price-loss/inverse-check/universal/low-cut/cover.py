"""Finite aggregate inequalities for the one prescribed low-threshold graph."""
from hashlib import sha256
from itertools import combinations,pairwise
from collections import Counter
from build import A,Z,S,HERE
import json
import sys

L,H,W=10118810,3408089380155,48390137
D=H-L
BASE=1509863
STEP=500000000
DROP=86*4870014+3*700000


def margins(g,r,f):
    return (BASE-g)*D+W*max(0,STEP*f-DROP),(BASE-g)*499000+W*r


def record(table,group,desc,g,r,f):
    c,e=margins(g,r,f)
    assert c>5000*D and e>3400*499000,(group,desc,g,r,f)
    row=table.setdefault(group,dict(count=0,cost=[10**30],risk=[10**30]))
    row["count"]+=1
    for name,v in (("cost",c),("risk",e)):
        row[name]=min(row[name],[v,list(desc),g,r,f])


def quantities(h,k,m,t,p):
    g=100000*h+99000*k+96000*m+180520*t+min(t,2)+27300*p
    r=1000*h+985*k+950*m+951*t+max(0,t-2)+275*p
    return g,r


def masks():
    # M keeps the order of labels 4..14 and shifts label 3 earlier across 8.
    # Label 2 is last in M and hence has no agreed successor.
    assert A==(8,3,9,6,2,10,5,11,4,12,7,14,13,1)
    table=[[0]*8 for _ in range(14)]
    counts=Counter()
    for bits in range(8192):
        used=[e for k,e in enumerate(pairwise(A)) if bits>>k&1]
        touch={i for e in used for i in e}
        d=list(range(15))
        for i,j in used:
            if min(i,j)<=7:
                d[i]=min(d[i],7)
                d[j]=min(d[j],8 if i==7 else 7)
        for i in reversed(A):
            for j in A[A.index(i)+1:]:
                if (i<j and i!=2) or (i,j) in used:
                    d[i]=min(d[i],d[j]-1)
        if any(d[i]<0 for i in touch):
            counts["early"]+=1
            continue
        if any(sum(d[i]<=w for i in touch)>w+1 for w in range(15)):
            counts["capacity"]+=1
            continue
        bmin=max(sum(v<=w for v in d[1:])-w-1 for w in range(15))
        amin=sum(v<=7 for v in d[8:])
        seen=False
        for b in range(14):
            if b<bmin or len(touch)>14-b:
                continue
            for a in range(amin,min(7,b+1)+1):
                seen=True
                table[b][a]=max(table[b][a],len(used))
        counts["retained" if seen else "incompatible"]+=1
    return table,dict(counts)


def regular(table):
    for x in range(15):
        for y in range(14,237+x):
            for m in (0,1):
                if m and y>249:
                    continue
                for t in range(13):
                    if x+m+t>14 or t and y>264-S[t-1]:
                        continue
                    slots=(15,)*m+S[12-t:]
                    base=[y]*(14-x)
                    for i,j in enumerate(slots,x+1):
                        base[i-x-1]=max(y,250+i-j)
                    f=x*(472+x)+sum(2*a-i for i,a in enumerate(base,x+1))
                    pmax=max(0,min(175,237-y)) if x<=2 else 0
                    early=base[:max(0,2-x)]
                    ps={0,pmax}
                    if pmax:
                        ps.add(1)
                        ps.update(z-y for z in early if y<z<y+pmax)
                    for k in range(3):
                        if k and x in (0,14):
                            continue
                        if k==2 and (x>12 or x==1 and m and t==12):
                            continue
                        h=min(497,x+2*y-15-min(x,k))
                        for p in sorted(ps):
                            f0=f+2*sum(max(0,p+y-z) for z in early)
                            if x==1 and k==2:
                                f0+=12
                            g,r=quantities(h,k,m,t,p)
                            row=(x,y,m,t,h,k,p)
                            record(table,"ordinary_"+str(min(x,3)),row,g,r,f0)


def terminal(table,hot):
    sets=0
    for b in range(14):
        z=b+1
        for rest in combinations(range(1,14),b):
            sets+=1
            cold={*rest,14}
            v=sum(i in cold and j in cold for i,j in pairwise(Z))
            for a in range(min(z,7)+1):
                f=2*sum(14-j for j in cold)+8*a+a*(a-1)//2+(z-a)*(z-a-1)//2
                h=hot[b][a]+v
                g,r=quantities(h,0,0,0,0)
                row=(b,a,h,v,sorted(cold))
                record(table,"bare",row,g+BASE-200000-100000*b,r,f)
        for x in range(b+1):
            for m in (0,1):
                for t in range(13):
                    if x+m+t>b:
                        continue
                    slots=(15,)*m+S[12-t:]
                    for p in (0,1,175):
                        if p and (b<2 or x>2):
                            continue
                        if x+m+t+p==0:
                            continue
                        f=x*(472+x)
                        for i in range(x+1,b+1):
                            latest=slots[i-x-1] if i<=x+len(slots) else 249
                            if p and i<=2:
                                latest=min(latest,190-p)
                            f+=500+i-2*latest
                        h=x+b+max(hot[b])
                        g,r=quantities(h,2*int(x>0),m,t,p)
                        row=(b,x,m,t,p,h)
                        record(table,"marked",row,g+BASE-200000-100000*b,r,f)
    assert sets==8192


def trials():
    # Provisional upper counts, not realizability claims.
    groups=[(18563931,176578,2334),(49780000,497300,6789),(13118742,120947,1631)]
    bad=[list(r)+list(margins(*r)) for r in groups]
    assert all(min(row[-2:])<0 for row in bad)
    return bad


if __name__=="__main__":
    assert DROP<STEP and S==tuple(range(191,203))
    for g,r in [(100000,1000),(99000,985),(96000,950),(180520,952),(27300,275)]:
        assert 499000*g>W*r
    hot,counts=masks()
    table={}
    regular(table)
    terminal(table,hot)
    result=dict(thermal=hot,mask_count=counts,groups=table,provisional=trials())
    text=json.dumps(result,indent=2)+"\n"
    path=HERE/"cover.json"
    if "--record" in sys.argv:
        with path.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert path.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
