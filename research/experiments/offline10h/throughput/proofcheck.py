"""Finite sanity checks that complement the arguments in README. No contest code is called."""
from itertools import combinations,product
from random import Random
from pathlib import Path
import time
def run():
    rng=Random(71218351)
    motions=law=upper=defer=0
    for i in range(160):
        n=rng.randint(2,13)
        # independent relabeling; deliberately repeated low hash bits
        labels=rng.sample(range(1,65),n)
        if i%3==0:labels=[65,129,193,257,321,385,449]+labels
        n=len(labels)
        o=[rng.randint(0,50000) for _ in range(n)]
        p=[rng.randint(1,10000) for _ in range(n)]
        edges=[pair for pair in combinations(range(n),2) if rng.random()<.2]
        l=[rng.randrange(j+1) for j in range(n)];r=[rng.randrange(j,n) for j in range(n)]
        pre=[0]*n;bit=[1<<(x%64) for x in labels]
        for x,y in edges:pre[y]|=bit[x]
        a=list(range(n))
        def price(b):
            h=s=0
            for j in b:s+=h*p[j];h+=o[j]
            return s
        base=price(a)
        for b,c,d,e in combinations(range(n+1),4):
            v=a[:b]+a[d:e]+a[c:d]+a[b:c]+a[e:]
            x,y=range(b,d),range(c,e)
            d1=sum(o[k] for k in y)*sum(p[k] for k in x)-sum(o[k] for k in x)*sum(p[k] for k in y)
            assert price(v)-base==d1
            motions+=1
        for x,b,d in combinations(range(n+1),3):
            v=a[:x]+a[b:d]+a[x:b]+a[d:]
            pos=[v.index(j) for j in a]
            legal=all(pos[y]<pos[z] for y,z in edges) and all(l[j]<=pos[j]<=r[j] for j in a)
            mask=0
            for j in range(x,b):mask|=bit[j]
            right=all(j+d-b<=r[j] for j in range(x,b))
            hazard=any((mask&pre[j]) and any(z==j and y>=x and y<b for y,z in edges) for j in range(b,d))
            cross=all(j-b+x>=l[j] for j in range(b,d)) and not hazard
            exact=all(min([j-l[j]]+[y-x for y,z in edges if z==j and y>=x])>=b-x for j in range(b,d))
            assert legal==(right and cross)==(right and exact)
            law+=1
    S=1<<23
    for e in product([0,S//2,-S//2,-1,-S-50,-2*S+67,-51*S-250000],repeat=4):
        low=min(e)
        if low>=-S//2:continue
        a=list(e);r=(S//2-low)>>23
        a[a.index(low)]+=r*S
        b=[x+(x==low)*r*S for x in e]
        if e.count(low)==1:assert a==b
        else:assert min(a)<-S//2
        defer+=1
    for z in range(60000):
        g=sorted([rng.randint(0,250000) for _ in range(3)],reverse=True)
        u,v=sorted([rng.randint(0,250000) for _ in range(2)],reverse=True)
        low=rng.random()*50000;cap=rng.random()*120000;discount=rng.choice([0,.85])
        def clamp(x):return min(cap,max(0,x-low))
        def credit(a,b):return max(0,a-u)+discount*clamp(max(v,min(a,u),b))
        ub=max(0,g[0]-u)+discount*clamp(max(g[1],u))
        for bits in range(8):
            keep=[x for k,x in enumerate(g) if (bits>>k)&1]+[0,0]
            assert credit(*keep[:2])<=credit(*g[:2])<=ub
            upper+=1
    print('det',motions,'rotation',law,'ledger',defer,'upper',upper)
if __name__=='__main__':
    t=time.process_time();run();print('CPU',time.process_time()-t)
