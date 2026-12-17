#!/usr/bin/env python3
"""Compare the capped two-cycle kernel to direct append/rotation enumeration on owned inputs."""
import argparse, itertools, math, os, random, subprocess
from pathlib import Path

ap=argparse.ArgumentParser()
ap.add_argument('--count',type=int,default=36)
ap.add_argument('--words',type=int,default=384)
ap.add_argument('--core',type=int,default=7)
ap.add_argument('--seed',type=int,default=20261217190418)
ap.add_argument('--out',type=Path,required=True)
a=ap.parse_args()
os.sched_setaffinity(0,{a.core});os.nice(15)
cwd=Path(__file__).resolve().parent.parent
a.out.mkdir(parents=True,exist_ok=False)
tot=got=0
for i in range(a.count):
    randomizer=random.Random(a.seed+i)
    r=randomizer
    n=r.randrange(5,40) if i<30 else [50,80,120,160,256,500][i%6]
    w=r.choice([1,2,5,n])
    dagtype=i%5
    nodes=[(r.randrange(0,100),r.randrange(50001),r.randrange(1,10001),r.randrange(1,10001)) for _ in range(n)]
    edges=[(x,y) for x in range(1,n+1) for y in range(x+1,n+1) if r.random()<(0 if dagtype==0 else 4/n)]
    left=[max(1,j-r.randrange(w+1)) for j in range(1,n+1)]
    right=[min(n,j+r.randrange(w+1)) for j in range(1,n+1)]
    if i%3==0:left,r1=[1]*n,right;right=[n]*n
    L=r.randrange(1,200001);cost=0;length=L
    for q,o,p,s in nodes:
        cost+=length*p+o*s;length+=o
    B=cost+r.choice([0,1,1,10000000,cost//5,cost])
    p=a.out/f'{i}.in';s=a.out/f'{i}.perms'
    lines=[f'{n} {L} {B}',*(' '.join(map(str,k)) for k in nodes)]
    lines.extend(' '.join(str(r.randrange(100001)/1000) for _ in range(n)) for _ in range(n))
    lines.extend(' '.join(str(r.randrange(1001)/1000) for _ in range(n)) for _ in range(n))
    lines.extend([str(len(edges)),*(f'{x} {y}' for x,y in edges),*(f'{u} {v}' for u,v in zip(left,right))])
    p.write_text('\n'.join(lines)+'\n')
    def succ(qs):
        q=[0]*(n+1)
        for run in qs:
            for x,y in zip(run,run[1:]+run[:1]):q[x]=y
        return q
    count=min(a.words,32) if n>160 else a.words
    with s.open('w') as f:
        f.write(' '.join(map(str,range(1,n+1)))+'\n')
        for j in range(count):
            start=r.randrange(1,n+1); stop=min(n+1,start+r.randrange(1,n+1))
            seq=list(range(n+1));c=seq[start:stop];seq=seq[:start]+seq[stop:]
            if i%5==0 and j%2:
                seq+=c;r.shuffle(seq);s1=r.randrange(1,n+1);c=seq[:s1];seq=seq[s1:]
            if j%7==0:
                r.shuffle(c)
            q=succ([seq,c])
            f.write(' '.join(map(str,q))+'\n')
    with p.open('rb') as f:
        z=subprocess.run([cwd/'bin/replay-alt',s],stdin=f,text=True,capture_output=True,timeout=140,check=True)
    result={k:int(v) for k,v in (x.split('=') for x in z.stdout.split())}
    print(i,n,*result.values(),flush=True)
    tot+=result['cases'];got+=result['gained']
print(f'TOTAL {tot} checked, {got} improve')
