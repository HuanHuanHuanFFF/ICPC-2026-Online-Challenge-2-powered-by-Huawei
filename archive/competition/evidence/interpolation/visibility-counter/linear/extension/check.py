"""Integer diagnostics of the five-group formula. No optimization routines."""
from collections import Counter
from math import isqrt
from random import Random
import json


def one(d, b):
    D = 2*d-2
    i = min(b,D)
    s = d+isqrt(d-1)+1
    s += 1-s%2
    m, n = D-s, D+(s+1)//2
    sizes = (1,b,i,m,n)
    k = sum(sizes)
    assert (15*d-2*k)**2 >= d and 2*k < 15*d
    assert s%2 == 1 and (s-d)**2 >= d and (s-2-d)**2 < d
    stats = Counter()

    def value(w):
        # 800*s^3 times the true quadratic. V=2s v, lambda=J-a= (3s+1)/(2s)-9/(40s^2).
        assert all(0<=v<=q for v,q in zip(w,sizes))
        x,y,z,u,e = w
        g = i-z+2*b*(1-x)-2*y
        V = 2*s*e+(s+1)*u-(3*s+1)*g
        return (18*s*(10*(i-z)+18*(b*(1-x)-y)-11*u-x)
                +x*V*(200*s*(3*s+1)-90)-200*s*V*V)

    def sample(off,on):
        assert sum(off)+sum(on)==d and all(x+y<=n for x,y,n in zip(off,on,sizes))
        a0,b0,i0,m0,o0=off
        _,b1,i1,m1,o1=on
        if a0 or (not on[0] and b0+i0<=d-2):
            x=0
            l=max(m0,o0)
            if m-l>=m1:
                g,u,e=D-l,m-l,n-l
                stats["balanced"]+=1
            else:
                A=m-m1
                j=(l-A+2)//3
                g,u,e=D-A-2*j,m1,n-A-3*j
                stats["compensation"]+=1
                assert 2*s*e+(s+1)*u-(3*s+1)*g==2*j
            p=max(b0,(g-i+i1+1)//2)
            y,z=b-p,i-g+2*p
        else:
            x,u=1,m1
            g=min(i-2*b1-i1,4*d//5+u)
            y=(i-g-i1)//2
            z=i-g-2*y
            e=0 if g<0 else ((3*s+1)*g-(s+1)*u+2*s-1)//(2*s)
            stats["negative" if g<0 else "ceil"]+=1
        word=(x,y,z,u,e)
        assert all(y<=v<=n-x for x,y,v,n in zip(off,on,word,sizes)), (off,on,word)
        assert value(word)>0,(off,on,word)

    for p in range(d-m+1):
        # The branch where exact compensation calls for too few M ones.
        sample([1,0,0,0,d-1-p], [0,0,0,p,0])
        sample([0,0,0,0,d-p], [0,0,0,p,0])
    sample([0]*5,[1,d-1,0,0,0])
    sample([0,d,0,0,0],[0]*5)
    sample([0,0,d,0,0],[0]*5)
    sample([1,d-1,0,0,0],[0]*5)
    rng=Random(10000*d+b)
    for _ in range(2000):
        a=rng.choice((-1,0,1))
        off=[int(a==0),0,0,0,0]
        on=[int(a==1),0,0,0,0]
        remaining=d-off[0]-on[0]
        groups=[(j,v) for j in (1,2,3,4) for v in (off,on)]
        rng.shuffle(groups)
        for j,v in groups:
            free=sizes[j]-off[j]-on[j]
            cap=min(remaining,free)
            put=rng.choice((0,cap,rng.randrange(cap+1)))
            v[j]+=put
            remaining-=put
        for j,v in groups:
            put=min(remaining,sizes[j]-off[j]-on[j])
            v[j]+=put
            remaining-=put
        assert remaining==0
        sample(off,on)
    points=[(1,0,0,m,n)]
    for g in range(i,0,-1):
        if g>=s:
            u,e=g-s,g+(s+1)//2
        else:
            u,e=0,((3*s+1)*g+2*s-1)//(2*s)
        w=(1,0,i-g,u,e)
        assert value(w)>0
        assert sum(abs(x-y) for x,y in zip(points[0],w))<=3
        points[0]=w
    assert value((0,b,i,0,0))==0 and value((1,0,0,m,n))>0
    assert value((1,0,i-2,0,0))<0 and value((1,1,i-2,0,0))>0
    assert value((1,0,i,0,0))<0
    assert value((1,0,i,0,1))>0 and value((1,0,i,1,0))>0
    assert stats["compensation"] and bool(stats["negative"])==(b==D-1)
    return dict(d=d,b=b,k=k,m=m,n=n,s=s,r=b+2,w=k-b-1,patterns=stats)


if __name__ == "__main__":
    print(json.dumps([one(d,b) for d in (*range(10000,10021),50000,100000)
                      for b in range(2*d-3,2*d)],indent=2))
