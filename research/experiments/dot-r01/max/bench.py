"""Synthetic CF2291A harness. Uses no external instances or official hidden results.
Single trial: python3 bench.py test bin/d1 cases/example1.in
Run: python3 bench.py suite bin/d1 --suite dev --seeds 13,21 --seconds .3 --jobs 6 --out results/d1dev
Prepare: python3 bench.py gen --suite hold --seeds 691
"""
from __future__ import annotations
import os, sys, math, json, pathlib, time, argparse, hashlib, random, subprocess, concurrent.futures
import numpy as np
from dataclasses import dataclass
from pathlib import Path
@dataclass
class Instance:
    n:int
    L:int
    B:int
    Q:int # 1/1000
    o:np.ndarray
    p:np.ndarray
    q:np.ndarray
    s:np.ndarray # 1/1000
    r:np.ndarray # 1/1000
    edges:np.ndarray
    windows:np.ndarray # 0-based
def parse(path):
    with open(path,'rb') as f:
        x=np.fromstring(f.read().decode('ascii'),dtype=np.float64,sep=' ')
    n,L,B=map(int,x[:3]); nodes=x[3:3+n*4].reshape(n,4)
    A=x[3+n*4:3+n*4+2*n*n].reshape(2,n,n)
    t=x[3+n*4+2*n*n:]; m=int(t[0])
    return Instance(n,L,B,round(np.sum(nodes[:,0])*1000),*(nodes[:,i].astype(np.int64) for i in range(1,4)),*(np.rint(A[i]*1000).astype(np.int64) for i in range(2)),t[1:1+m*2].reshape(m,2).astype(np.int64)-1,t[1+m*2:].reshape(n,2).astype(np.int64)-1)
def score(z, order):
    n=z.n
    if len(order)!=n or sorted(order)!=list(range(n)):
        return {'status':'permutation','score':0.0}
    a=np.asarray(order,np.int64); pos=np.empty(n,np.int64);pos[a]=np.arange(n)
    if (pos[z.edges[:,0]]>=pos[z.edges[:,1]]).any():
        return {'status':'DAG','score':0.0}
    if ((pos<z.windows[:,0])|(pos>z.windows[:,1])).any():
        return {'status':'windows','score':0.0}
    o=z.o[a]; cost=int(np.dot(z.L+o.cumsum()-o,z.p[a])+np.dot(o,z.q[a]))
    tot=int(z.Q+z.s[a[:-1],a[1:]].sum()); E=int(z.r[a[:-1],a[1:]].sum())
    den=z.Q+100000*(n-1)
    sc=100*(tot/den if den>0 else 1)*math.exp(-cost/z.B-.000002*E)
    return dict(status='ok' if cost<=z.B else 'budget',score=sc if cost<=z.B else 0.0,raw=sc,cost=cost,B=z.B,rel=cost/z.B,quality=tot*.001,E=E*.001)
def inspect(z,raw):
    p=raw.split()
    if any(not x.isdigit() or len(x)>10 for x in p):return {'status':'token','score':0.0}
    return score(z,[int(x)-1 for x in p])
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
    assert inspect(parse(path),witness)['status']=='ok'
    Path(str(path)+'.witness').write_text(witness+'\n')
SUITES={
    'wide':'sgain:480 srisk:500 pureG:450 pureR:360 regress:430 likewise:370 contrary:500 jitter:450 shallow:500 weakdag:300 mixedScale:415 pinched:390 planted:480 blocky:430 bipartite:400 smallhold:90',
    'scale':'free:80 free:180 free:310 sparse:80 sparse:240 mix:70 mix:165 chains:160 chains8:145 dense:200 window:90 local:250 risk:240 gain:150 steep:290',

    'dev':'free:500 sparse:380 chains:500 chains8:310 tight:400 window:350 mix:500 dense:420 local:500 risk:400 gain:320 cluster:420 geom:330 steep:380 swap:330',
    'hold':'free:360 sparse:500 chains:370 chains8:450 tight:450 window:500 mix:340 dense:500 local:350 risk:500 gain:480 cluster:330 geom:450 steep:450 swap:480',
    'mini':'free:350 chains:360 chains8:380 tight:380 dense:380 mix:380 risk:380 local:380',
    'smoke':'free:1 zero:1 zero:54 max:500 narrow:500 locked:500 ties:160 adverse:360 skinny:480 swap:445 flat:500 steep:300',
    'heavy':'free:500 chains:500 chains8:500 mix:500 dense:500 local:500 sparse:500 swap:500 risk:500 cluster:500 window:500',
}
def paths(args):
    out=[]
    if args.suite in ['smoke','dev','hold']:out.extend([Path('cases/example1.in'),Path('cases/example2.in')])
    for seed in map(int,args.seeds.split(',')):
        for spec in SUITES.get(args.suite,args.suite).split():
            kind,sz=spec.split(':');n=int(sz);path=Path('cases')/('%s-%d-%s.in'%(kind,n,seed));out.append(path)
    return out
def prep(path):
    if path.exists():return str(path)
    kind,n,seed=path.stem.split('-')
    tmp=path.with_suffix('.tmp.'+str(os.getpid()))
    mkcase(kind,int(n),int(seed),tmp)
    tmp.replace(path);Path(str(tmp)+'.witness').replace(str(path)+'.witness')
    return str(path)
def trial(inp):
    binary,path,s,seed,outdir,extra=inp
    z=parse(path)
    env=os.environ.copy()
    if s>0:env['SECONDS_OVERRIDE']=str(s)
    if seed is not None:env['SEED_OVERRIDE']=str(seed)
    for pair in extra.split():
        k,v=pair.split('=',1);env[k]=v
    tm=time.perf_counter()
    try:
        with open(path,'rb') as f:
            p=subprocess.run([binary],stdin=f,stderr=subprocess.PIPE,stdout=subprocess.PIPE,timeout=max(15,s*10),env=env)
        elapsed=time.perf_counter()-tm
        r=inspect(z,p.stdout) if p.returncode==0 else {'status':'exit'+str(p.returncode),'score':0.0}
        if outdir:
            label=path.stem+('' if seed is None else '_'+str(seed))
            Path(outdir,label+'.out').write_bytes(p.stdout)
            Path(outdir,label+'.log').write_bytes(p.stderr)
        r['diag']=p.stderr.decode('utf8','replace')[-1500:]
    except subprocess.TimeoutExpired:
        elapsed=time.perf_counter()-tm;r={'status':'timeout','score':0.0}
    r.update(case=path.stem,seconds=s,seed=seed,elapsed=elapsed)
    return r
def main():
    p=argparse.ArgumentParser();p.add_argument('mode',choices=['test','suite','gen','check'])
    p.add_argument('binary',nargs='?',default='');p.add_argument('file',nargs='?',default=None);p.add_argument('--suite',default='mini');p.add_argument('--seeds',default='13');p.add_argument('--jobs',default=5,type=int);p.add_argument('--seconds',type=float,default=0);p.add_argument('--repeat',default='');p.add_argument('--out',default='');p.add_argument('--extra',default='')
    a=p.parse_args()
    if a.mode=='check':
        print(inspect(parse(a.file),Path(a.binary).read_bytes()));return
    paths0=[Path(a.file)] if a.mode=='test' else paths(a)
    if a.out:Path(a.out).mkdir(parents=True,exist_ok=True)
    with concurrent.futures.ProcessPoolExecutor(a.jobs) as pool:
        list(pool.map(prep,paths0))
        if a.mode=='gen':return
        seeds=list(map(int,a.repeat.split(','))) if a.repeat else [None]
        items=[(a.binary,f,a.seconds,seed,a.out,a.extra) for f in paths0 for seed in seeds]
        scores=[]
        for r in pool.map(trial,items):
            scores.append(r);print('%-23s %4s %12.7f %6.3f %s'%(r['case'],r['seed'],r['score'],r['elapsed'],r['status']),flush=True)
            if a.mode=='test' or r['status']!='ok':print(r)
        print('SUM',sum(r['score'] for r in scores),'OK',sum(r['status']=='ok' for r in scores),'/',len(scores))
        if a.out:Path(a.out,'res.json').write_text(json.dumps(dict(args=vars(a),sha256=hashlib.sha256(Path(a.binary).read_bytes()).hexdigest(),scores=scores),indent=2))
if __name__=='__main__':main()
