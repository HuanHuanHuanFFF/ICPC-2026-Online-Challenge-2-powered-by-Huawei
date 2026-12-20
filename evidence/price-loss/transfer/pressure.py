"""Rational checks of the predetermined five-segment n=500 schedules."""
from fractions import Fraction as F
from hashlib import sha256
from curve import D,price_factor,show
from five10 import table,step,K,P,S,Q
from five10 import primitive


def enc():
    A,d,o,fee,stage,end=table()
    table_r={}
    initial=0
    for i,k in enumerate(K):
        left=(200,)*(10*i)
        begin=sum(fee[:1+10*i])*200+sum(stage[:1+10*i])*4
        a,b,c=stage[1+10*i],sum(stage[2+10*i:9+10*i]),sum(stage[9+10*i:10+10*i] if i<4 else stage[49:51])
        print(i,a,b,c)
        for w in range((k+2)*200+(i==4)):
            vals=[]
            if i and not w:
                vals.append((begin-stage[10*i]*4,0,0,0))
            for y in range(max(0,-((200-w)//(k+1))),min(200,w//(k+1))+1):
                t=w-k*y
                z=max(Q if i==4 and y>=Q else 0,t-200)
                for v in (z,z+1):
                    x=t-v
                    if x<y or v>y: break
                    vals.append((begin+fee[10*i+1]*w+a*step(x)+b*step(y)+c*step(v),x,y,v))
            vals.sort()
            assert vals
            table_r[5*(initial+w)]=tuple(p[0] for p in vals[:2])
        initial+=(k+2)*200
    table_r[498999]=(end-stage[50],)
    return table_r


def diagnose():
    t=enc()
    print("n",len(t),"max shift",max(a[0] for a in t.values()),"min gap",min((q[1]-q[0],r) for r,q in t.items() if len(q)>1))
    print("max up",sorted(((t[r][0]-t[r-5][0],r) for r in range(5,499001,5)),reverse=True)[:8])
    base,span=primitive()
    B=468358684487278
    print("base",base,span)
    print("min tax",min((v[0]*499000-r*t[499000][0],r) for r,v in t.items() if 0<r<499000))
    X=499000/(.998+span/B)
    from math import exp
    tr={}
    for i,(r,v) in enumerate(sorted(t.items())):
        if r==499000: continue
        j=0 if r==498999 else (499000-r)//5
        other=[(r-5,0),(r+5,0)]
        if r in (498999,498995):
            other=[(498995 if r==498999 else 498999,0),(499000,0)]
            if r==498995:other.append((498990,0))
        if len(v)>1:other.append((r,1))
        for x,b in other:
            if x<0 or x>499000: continue
            y=5*j+r
            z=5*j+x
            score=100*y/(5*j+499000)*exp(-r/500000-(base+r*P*S+v[0])/B)
            gap=score*((z-X)**2/(2*X**2)-(y-X)**2/(2*X**2)+(t[x][b]-v[0]-(x-r)*t[499000][0]/499000)/B)
            tr.setdefault(x-r,[]).append((gap*1e10,j,r,x,t[x][b]-v[0]))
    for k,v in tr.items():
        print(k,len(v),sum(x[0]<1 for x in v),sorted(v)[:4])


if __name__=="__main__":
    diagnose()
