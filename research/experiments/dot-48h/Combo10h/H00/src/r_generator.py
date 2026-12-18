# Private own R01 generator, content addressed via original repo; use only eight known dev3 inputs.
import hashlib, math, numpy as np
from pathlib import Path
def mkcase(kind,n,seed,path):
    # Every synthetic instance has a known feasible witness. No generator imports another candidate.
    rng=np.random.default_rng(seed+int(hashlib.sha256(kind.encode()).hexdigest()[:7],16)+n*238)
    i=np.arange(n); L=int(rng.integers(1,200001));o=rng.integers(0,50001,n);p=rng.integers(1,10001,n);q=rng.integers(1,10001,n)
    Q=rng.integers(0,100001,n);S=rng.integers(0,100001,(n,n));R=rng.integers(0,1001,(n,n))
    ids=rng.permutation(n); edges=set()
    def dag(count,span=n):
        if n<2:return
        for x in range(count):
            a=int(rng.integers(n-1));b=int(rng.integers(a+1,min(a+span+1,n)))
            edges.add((a,b))
    def chains(width):
        runs=[[] for _ in range(width)]
        for a in range(n):
            c=int(rng.integers(width))
            if runs[c]:edges.add((runs[c][-1],a))
            runs[c].append(a)
    w=np.column_stack([i*0,i*0+n-1])
    def windows(rad,ratio=1,shift=1.0):
        sel=rng.random(n)<ratio
        w[sel,0]=np.maximum(0,i-rng.integers(0,rad+1,n))[sel]
        w[sel,1]=np.minimum(n-1,i+rng.integers(0,max(1,int(rad*shift))+1,n))[sel]
    margin=.035
    if kind=='free':margin=.01
    elif kind=='window':windows(max(10,n//5));dag(n//3)
    elif kind=='tight':windows(max(3,n//19));dag(2*n,max(3,n//8));windows(0,.05)
    elif kind=='narrow':windows(4);dag(n,10);margin=.001
    elif kind=='mix':dag(3*n);windows(max(10,n//3),.65); windows(4,.06); margin=.015
    elif kind=='dense':dag(min(5000,10*n));windows(max(20,n//4),.35)
    elif kind=='chains':chains(max(4,n//27));windows(n//3,.65)
    elif kind=='chains8':chains(8);dag(n//8);windows(n//4,.4);margin=.005
    elif kind=='sparse':dag(n);margin=.005
    elif kind=='local':dag(3*n,max(10,n//8));windows(n//5,.43);margin=.003
    elif kind=='ties':p[:]=1300;o[:]=1000;q[:]=7;S[:]=S//10000*10000;R[:]=R//200*200;dag(2*n);margin=0
    elif kind=='risk':S[:]=S//10+75000; windows(n//3,.6);dag(n)
    elif kind=='gain':R[:]=R//10;Q[:]=Q//10;dag(n);windows(n//3,.5)
    elif kind=='cluster':
        cl=rng.integers(12,size=n);same=cl[None,:]==cl[:,None]
        S[:]=S//2+same*50000;R[:]=R//2+(~same)*500;dag(n);windows(n//3,.6)
    elif kind=='geom':
        co=rng.normal(size=(n,3));dist=np.linalg.norm(co[:,None,:]-co[None,:,:],axis=2)
        S[:]=np.clip(92000-24000*dist+S*.08,0,100000);R[:]=np.clip(140*dist+R*.12,0,1000);dag(n//2)
    elif kind=='zero':Q[:]=0;S[:]=0;R[:]=0;dag(n);windows(n//5)
    elif kind=='locked':windows(0);dag(n);margin=0
    elif kind=='max':L=200000;o[:]=50000;p[:]=q[:]=10000;Q[:]=100000;S[:]=100000;R[:]=1000;dag(n);margin=0
    elif kind=='adverse':dag(2*n);windows(n//2,.6);margin=0;Q[:]=50000;S[:]=90000;R[:]=300
    elif kind=='skinny':chains(3);dag(n//5);margin=.005
    elif kind=='swap':dag(n//4);windows(n//2,.8);windows(0,.21);margin=.01
    elif kind=='steep':
        dag(n);windows(n//2,.7);o=rng.choice([0,1,10,50000,50000],n);p=rng.choice([1,1,10000,10000,5000],n);margin=.03
    elif kind=='flat':
        dag(n);windows(n//4,.5);o[:]=0;L=1;p[:]=1;q[:]=1;margin=0
    elif kind in ('sgain','srisk','pureG','pureR','regress','likewise','contrary','jitter','shallow','weakdag','mixedScale','pinched','planted','blocky','bipartite','smallhold'):
        if kind in ('sgain','srisk','pureG','pureR'):
            if kind in ('sgain','pureG'):R[:]=0
            else:S[:]=82000
            if kind in ('pureG','pureR'):o[:]=p[:]=q[:]=1
            else:dag(n//2);windows(n//3,.5)
        elif kind=='regress':
            dag(n);windows(n//5,.6);S[:]=42000+S//7;R[:]=350+R//20
        elif kind in ('likewise','contrary'):
            R[:]=np.clip((S//100 if kind=='likewise' else 1000-S//100)+R//4-125,0,1000);dag(n);windows(n//3,.6)
        elif kind=='jitter':
            S[:]=rng.integers(85000,100001,(n,n));R[:]=rng.integers(1,95,(n,n));dag(n//2);windows(n//3,.4)
        elif kind=='shallow':
            S[:]=S//2+22000;R[:]=R//3+150;dag(3*n);windows(n//3,.4)
        elif kind=='weakdag':
            dag(n//4);windows(n//3,.33);S[:]=S//2+36000;R[:]=R//2
        elif kind=='mixedScale':
            chains(max(4,n//25));windows(n//3,.6);S[:]=S//3+45000;R[:]=R//5+250
        elif kind=='pinched':
            dag(n);windows(3,.5);windows(n//6,.2);margin=0
        elif kind=='planted':
            dag(n//2);windows(n//3,.6);S[i[:-1],i[1:]]=99500;R[i[:-1],i[1:]]=1
        elif kind=='blocky':
            groups=rng.integers(0,8,n);related=(groups[:,None]+1)%8==groups[None,:];S[:]=S//4+related*70000;R[:]=R//3+(~related)*350
            dag(n);windows(n//2,.5)
        elif kind=='bipartite':
            binary=rng.integers(0,2,n);alt=binary[:,None]!=binary[None,:];S[:]=S//3+alt*60000;R[:]=R//4+(~alt)*650;dag(n//4);windows(n//2,.5)
        elif kind=='smallhold':
            dag(n);windows(n//3,.7);R[:]=R//3;S[:]=S//2
    else:raise KeyError(kind)
    np.fill_diagonal(S,0);np.fill_diagonal(R,0)
    cost=int(np.dot(L+np.cumsum(o)-o,p)+np.dot(o,q));B=min(10**15,math.ceil(cost*(1+margin)))
    idsrev=np.argsort(ids)
    def fp(x):return ('%d.%03d'%(x//1000,x%1000)).rstrip('0').rstrip('.')
    with open(path,'w') as f:
        print(n,L,B,file=f)
        for t in idsrev:print(fp(Q[t]),o[t],p[t],q[t],file=f)
        for mat in S,R:
            for t in idsrev:print(' '.join(map(fp,mat[t,idsrev].tolist())),file=f)
        print(len(edges),file=f)
        for a,b in sorted(edges):print(ids[a]+1,ids[b]+1,file=f)
        for t in idsrev:print(*(w[t]+1),file=f)
    witness=' '.join(str(x+1) for x in ids)
    Path(str(path)+'.witness').write_text(witness+'\n')
