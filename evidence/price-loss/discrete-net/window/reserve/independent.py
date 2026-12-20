"""Second check at 23.2. Use a direct formula for the best positive q."""
from check import HERE,W,D,I,G0,thermal,Z,read,moved,L
from fractions import Fraction as F
from hashlib import sha256
from itertools import pairwise,combinations
import json
import sys

S=(184,185,186,187,188,190,191,192,193,194,195,196)
base=10*G0
early=8000
pair=173712
edge=768000


def add(table,name,desc,x):
    assert x>0,(name,desc,x)
    row=table.setdefault(name,dict(n=0,slack=[10**30]))
    row['slack']=min(row['slack'],[x,desc])
    row['n']+=1


def adjust(F):
    return 5402*max(0,10*F-9)


def common(m,t):
    return 1091200*m+1274674*t+10*min(t,5)


def ordinary(report):
    for x in range(15):
        for y in range(15,252 if x==14 else 237+x):
            for m in (0,1):
                if m and y>169:
                    continue
                for t in range(13):
                    if m+t+x>14 or t and y>265-S[t-1]:
                        continue
                    times=[251]*x+[y]*(14-x)
                    for i,j in enumerate((96,)*m+S[12-t:],x):
                        times[i]=max(times[i],252+i-j)
                    shift=x*(471+x)+sum(2*times[i]-2-i for i in range(x,14))
                    fixed=x==1 and t==12 and m
                    for c,bonus in [(16,900000),(17,887200),(30,0),(233,2000000),(0,0)]:
                        if c in (16,17) and (x>c-16 or y>235):
                            continue
                        h=min(2*y-16,485)
                        if c==233:
                            h=min(h,48 if y<=235 else 78)
                        if c==30 and y<=235:
                            h+=2
                        h=min(497,h+x-int(1<=x<=6))
                        value=common(m,t)+bonus+edge*h+418800*(x==1)
                        if 1<=x<=9 and not (fixed and c==17):
                            value+=1436800
                        for o in (0,1):
                            if o and (c==30 or x>1 or y>222 or c in (16,17) and (x or y>221)):
                                continue
                            nlim=0 if x else max(0,min(216,236-y,c-16 if c else 216,
                                                      80 if m else 216,13 if o else 216,
                                                      181-t if t else 216))
                            cap=0 if o else 2 if fixed and c==30 else 14
                            pmax=max(0,min(64+cap,236-y)) if x<=2 else 0
                            qmax=max(0,min(87,158-y)) if x<=3 else 0
                            if fixed and c==233:
                                pmax=qmax=0
                            for p in sorted({0,min(66,pmax),pmax}):
                                a,b=times[:2]
                                if p:
                                    a=max(a,157+p)
                                    if c==30 and p>66:
                                        a,b=max(223,a),max(223,b)
                                for q in ([0,max(1,min(qmax,max(a,b)-70))] if qmax else [0]):
                                    one,two=(max(a,70+q),max(b,70+q)) if q else (a,b)
                                    f=shift+2*(one+two-sum(times[:2]))
                                    expense=value+1100000*o+early*nlim+pair*(p+q)+2560*min(p,cap)
                                    add(report,"ordinary_"+str(min(2,x)),[x,y,t,m,c,o,p,q,f,h,nlim],
                                        base+adjust(f)-expense)


def bare(report,caps):
    for b in range(14):
        z=b+2
        for rest in combinations(range(1,14),b):
            labels=set(rest)|{14,15}
            vmax=sum(i in labels and j in labels for i,j in pairwise(Z))
            delay=2*sum(14-j for j in rest)
            for a in range(min(z,7)+1):
                f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+delay
                u=caps[b][a]
                v=vmax-int(a>0 and vmax==z-1)
                gap=2000000+768390*b-edge*(u+v)
                # Dropping the last cold edge costs less than the extra low reward.
                add(report,"bare_first",[z,a,u,v,f],gap+adjust(f))
                if b:
                    add(report,"bare_233",[z,a,u,v,f],gap+adjust(max(f+10,38))-216*early)


def marked(report,caps):
    for b in range(14):
        z=b+2
        for x in range(b+1):
            h=x+max(caps[b])+z-1
            for m in (0,1):
                for t in range(max(0,min(12,b-x-m)+1)):
                    if m+t+x>b:
                        continue
                    slots=(96,)*m+S[12-t:]
                    for o in (0,1):
                        if o and (x>1 or not b):
                            continue
                        v=common(m,t)+1100000*o+1855600*(x>0)
                        n=0 if x else min(216,13 if o else 216,80 if m else 216,181-t if t else 216)
                        for p in (0,78):
                            if p and (x>2 or not b):
                                continue
                            for q in (0,1,87):
                                if q and (x>3 or b<2):
                                    continue
                                if x+m+t+o+p+q==0:
                                    continue
                                f=x*(471+x)
                                for i in range(x+1,b+1):
                                    s=slots[i-x-1] if i<=x+len(slots) else 249
                                    if p and i==1:
                                        s=min(s,95-p)
                                    if q and i<=2:
                                        s=min(s,183-q)
                                    if o and i==1:
                                        s=min(s,29)
                                    f+=501+i-2*s
                                expense=v+early*n+edge*h+pair*(p+q)+(0 if o else 2560*min(14,p))
                                gap=2000000+768390*b+adjust(f)-expense
                                add(report,"marked",[z,x,m,t,o,p,q,f,h,n],gap)


if __name__=="__main__":
    assert 0<5402<F((5*W-116*I)*500000000,5*D)<5403
    assert 2*54020<pair<4*54020 and pair==228000-232*234
    assert pair+2560==212000-232*154
    assert early==472000-232*2000 and edge==1000000-232*1000
    assert 1498912==G0 and 418800==500000-232*350
    assert 1436800==1750000-232*1350
    assert 1855600==2250000-232*1700
    assert 1091200==1300000-232*900 and 1274674==1448210-232*748
    assert 887200==980000-232*400
    assert max(887200+1100000+early,1100000+13*early,216*early,2*edge+14*early)<2000000
    caps=thermal()
    assert all(max(caps[i])<=4 for i in range(3))
    report={}
    ordinary(report)
    bare(report,caps)
    marked(report,caps)
    for c in range(17,233):
        x,r,g=read(moved(L,c))
        assert x==0
        add(report,"zero",[c],232*r-10*g)
    assert report["ordinary_0"]["slack"][0]>early
    data=(json.dumps(report,indent=2)+"\n").encode()
    path=HERE/"planes.json"
    if "--record" in sys.argv:
        with path.open("xb") as f:
            f.write(data)
    assert path.read_bytes()==data
    print(sha256(data).hexdigest())
