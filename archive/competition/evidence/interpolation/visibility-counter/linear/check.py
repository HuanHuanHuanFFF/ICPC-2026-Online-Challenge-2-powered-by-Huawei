"""Finite checks of the displayed witnesses; integer arithmetic, no route search."""
from random import Random
import json


def one(d,b):
    i = 2*d-2
    s = (9*i+19)//20
    m,n = i-s, i+s+1
    sizes = (1,b,i,m,n)
    assert sum(sizes)==b+3*i+2 and m>=d

    def scores(x,y,z,u,e):
        assert all(0 <= a <= size for a,size in zip((x,y,z,u,e),sizes))
        g = i-z+2*b*(1-x)-2*y
        v = e*s+(s+1)*u-(2*s+1)*g
        return 10*(i-z)+18*(b*(1-x)-y)-11*u-x+45*x*s*v-40*v*v

    def extend(zeros,ones):
        a0,b0,i0,m0,o0=zeros
        a1,b1,i1,m1,o1=ones
        assert sum(zeros)+sum(ones)==d
        if a0 or (not a1 and b0+i0<=d-2):
            lose=max(m0,o0)
            g=i-lose
            p=max(b0,(i1-lose+1)//2)
            q=g-2*p
            x,y,z,u,e=0,b-p,i-q,g-s,g+s+1
        else:
            u=m1
            g=min(i-2*b1-i1,2*i//5+u)
            y=(i-g-i1)//2
            z=i-g-2*y
            e=((2*s+1)*g-(s+1)*u+s-1)//s
            x=1
        point=(x,y,z,u,e)
        assert all(on<=cur<=size-off for off,on,cur,size in zip(zeros,ones,point,sizes))
        assert scores(*point)>0
        return x

    # Exercise both branches using boundary cases and reproducible partial assignments.
    zeros=(0,0,0,0,0)
    used=[0,0]
    for j in range(1,5):
        for l in range(1,5):
            for p in (0,1,d//2,d-2,d-1):
                if j==l and p not in (0,d-1):
                    continue
                for a in (0,1):
                    off=[1-a,0,0,0,0]
                    on=[a,0,0,0,0]
                    off[j]=p
                    on[l]=d-1-p
                    used[extend(off,on)] += 1
        for directed in (0,1):
            v=tuple(d*int(h==j) for h in range(5))
            used[extend(v if not directed else zeros, v if directed else zeros)] += 1
    rng=Random(1000*d+b)
    for _ in range(10000):
        a=rng.choice((-1,0,1))
        off=[int(a==0),0,0,0,0]
        on=[int(a==1),0,0,0,0]
        room=d-off[0]-on[0]
        cats=[(j,v) for j in range(1,5) for v in (off,on)]
        rng.shuffle(cats)
        for j,v in cats[:-1]:
            number=rng.choice((0,room,rng.randint(0,room)))
            v[j]+=number
            room-=number
        j,v=cats[-1]
        v[j]+=room
        used[extend(off,on)] += 1

    # Test all critical small supports for d=100. For larger d the proof is analytic.
    near=0
    if d==100:
        # For every fixed x,y,z,u in radius b+1, the E optimum is at a boundary
        # or next to the stationary point, because the score is quadratic in e.
        for x in (0,1):
            for p in range(min(b,b+1-x)+1):
                for q in range(min(i,b+1-x-p)+1):
                    y,z=b-p,i-q
                    for u in range(min(m,b+1-x-p-q)+1):
                        end=b+1-x-p-q-u
                        lower=int(x==p==q==u==0)
                        g=i-z+2*b*(1-x)-2*y
                        vertex=(16*((2*s+1)*g-(s+1)*u)+9*x*s)//(16*s)
                        for e in {min(end,max(lower,vertex)), min(end,max(lower,vertex+1))}:
                            assert scores(x,y,z,u,e)<0
                        near+=end+1-lower

    route=[]
    for g in range(i,-1,-1):
        if not g:
            break
        u=max(g-s,0)
        e=g+s+1 if g>=s else ((2*s+1)*g+s-1)//s
        route.append((1,0,i-g,u,e))
    route.append((1,1,i-2,0,0))
    assert route[0]==(1,0,0,m,n)
    assert min(scores(*p) for p in route)>0
    assert max(sum(abs(c-t) for c,t in zip(p,q)) for p,q in zip(route, route[1:]))<=5
    assert scores(0,b,i,0,0)==0 and scores(1,0,i,0,0)<0
    assert scores(1,0,i,1,0)>0 and scores(1,0,i,0,1)>0
    return dict(d=d,b=b,k=sum(sizes),r=b+2,w=sum(sizes)-b-1,s=s,
                projection_samples_by_x=used, path_vertices=len(route), near_counts_covered=near)


if __name__ == "__main__":
    print(json.dumps([one(d,b) for d in (100,101,500,10000)
                      for b in (2*d-2,2*d-1)],indent=2))
