"""Integer inequalities covering the one explicit 500-task graph."""
from hashlib import sha256
import json
import sys
from itertools import pairwise
from build import S,A,Z,HERE

L,H=10118692,3408048520286
W,D=48390137,H-L
LOW=1509863
DROP=94*4870014+6*700000
STEP=500000000


def parameters():
    assert DROP<STEP
    assert A[10:]==(13,7,14,1) and A[0]==8 and A[7]==2
    assert tuple(i for i in A if i>=8)==tuple(range(8,15))
    assert all((i>=8)!=(j>=8) for i,j in pairwise(A))
    assert all(i+j<=15 for i,j in pairwise(Z))
    assert S==tuple(i for i in range(180,193) if i!=188)
    assert STEP*W*13 < 100000*D
    assert STEP*W*2 < 19400*D
    for g,r in [(100000,1000),(160000,1100),(157561,811),(19400,197)]:
        assert 499000*g>W*r


def check(tab,group,row,g,r,f):
    jc=(LOW-g)*D+W*max(0,STEP*f-DROP)
    jr=(LOW-g)*499000+W*r
    assert jc>13000*D and jr>7100*499000,(group,row,jc,jr)
    bucket=tab.setdefault(group,dict(count=0,cost=[10**40],risk=[10**40]))
    bucket['count']+=1
    for name,val in (("cost",jc),("risk",jr)):
        bucket[name]=min(bucket[name],[val,list(row),g,r,f])


def amounts(h,u,v,t,p,q):
    g=100000*h+160000*u+180000*v+157561*t+min(t,10)+19400*(p+q)
    r=1000*h+1100*(u+v)+811*t+197*(p+q)
    return g,r


def slots(u,v,t):
    return (23,)*u+(128,)*v+S[12-t:]


def regular(table):
    for x in range(14):
        for y in range(14,237+x):
            for u in (0,1):
                if u and y>241:
                    continue
                for v in (0,1):
                    if v and y>136:
                        continue
                    for t in range(13):
                        if x+u+v+t>14 or u+v+t==14 or t and y>264-S[t-1]:
                            continue
                        h=x+2*y-15-int(x>0 and u)
                        back=[y]*(14-x)
                        for i,j in enumerate(slots(u,v,t),x+1):
                            back[i-x-1]=max(y,250+i-j)
                        f=x*(472+x)+sum(2*a-i for i,a in enumerate(back,x+1))
                        first=back[0] if x==0 else 250
                        second=back[1-x] if x<=1 else 250
                        pmax=max(0,min(104,228-y)) if x<=1 else 0
                        qmax=max(0,min(51,124-y)) if x<=2 else 0
                        for p in sorted({0,pmax}):
                            a=max(first,124+p) if p else first
                            qs={0,qmax}
                            if qmax:
                                qs.add(1)
                                qs.update(j-73 for j in (a,second) if 73<j<73+qmax)
                            for q in sorted(qs):
                                c,d=(max(a,73+q),max(second,73+q)) if q else (a,second)
                                step=f+2*(c+d-first-second)
                                g,r=amounts(h,u,v,t,p,q)
                                desc=(x,y,u,v,t,p,q,h)
                                check(table,"ordinary_"+str(min(x,2)),desc,g,r,step)


def tail(table):
    # With no early marks, use only a = number of Y at offsets 8 through 14.
    # Reducing b to the minimum means a larger upper bound on hot edges.
    # Both J_C and J_R are worst at v=b cold edges for the given upper bounds.
    for a in range(8):
        b=max(0,a-1)
        hot=min(13-b,max(0,2*a-1)+int(a==6))
        f=8*a+a*(a-1)//2+13*b
        g=LOW-200000+100000*hot
        check(table,"unmarked",(a,b,hot),g,1000*(hot+b),f)
    assert 200000*499000-13*(100000*499000-1000*W)>7100*499000
    for b in range(14):
        z=b+1
        for x in range(b+1):
            for u in (0,1):
                for v in (0,1):
                    for t in range(13):
                        if x+u+v+t>b:
                            continue
                        marks=slots(u,v,t)
                        for p in (0,104):
                            if p and (x>1 or b<1):
                                continue
                            for q in (0,1,51):
                                if q and (x>2 or b<2):
                                    continue
                                if not x+u+v+t+p+q:
                                    continue
                                f=x*(472+x)
                                for i in range(x+1,b+1):
                                    cap=marks[i-x-1] if i<=x+len(marks) else 249
                                    if i==1 and p:
                                        cap=min(cap,127-p)
                                    if i<=2 and q:
                                        cap=min(cap,179-q)
                                    f+=500+i-2*cap
                                h=x+b+min(13-b,2*z-1+int(z>=6))
                                g,r=amounts(h,u,v,t,p,q)
                                desc=(b,x,u,v,t,p,q,h)
                                check(table,"marked",desc,g+LOW-200000-100000*b,r,f)


if __name__=="__main__":
    parameters()
    result={}
    regular(result)
    tail(result)
    text=json.dumps(result,indent=2)+"\n"
    dst=HERE/"cover.json"
    if "--record" in sys.argv:
        with dst.open("x",encoding="ascii",newline="\n") as f:
            f.write(text)
    assert dst.read_bytes()==text.encode("ascii")
    print(sha256(text.encode()).hexdigest())
