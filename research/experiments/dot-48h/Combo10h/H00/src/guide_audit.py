#!/usr/bin/env python3
"""Independent small shape audit, and exact-set vs coarse-target versus shuffled hint replay."""
from pathlib import Path
import argparse,itertools,random,subprocess,os,time

args=argparse.ArgumentParser()
args.add_argument('--out',type=Path,required=True)
args.add_argument('--core',type=int,default=7)
a=args.parse_args()
os.sched_setaffinity(0,{a.core});os.nice(15)
folder=Path(__file__).resolve().parent.parent
raw=folder/'evidence'/'oracle-w1'
out=a.out.resolve();out.mkdir(parents=True,exist_ok=False)
run=folder/'bin'/'replay-guide'
def terms(root,target):
    b={x:y for x,y in zip(target,target[1:]+[0])}
    cut=[0]+[i for i in range(1,len(root)) if b[root[i-1]]!=root[i]]+[len(root)]
    by={root[i]:j for j,i in enumerate(cut[:-1])}
    seq=[by[x] for x in target if x in by]
    assert [x for i in seq for x in root[cut[i]:cut[i+1]]]==target
    return cut,seq
def line(cut,seq):
    return ' '.join(map(str,[len(seq),*cut,*seq]))
def smallpanel():
    count=0
    for i,path in enumerate(sorted(raw.glob('*.in'))):
        n,L,B=map(int,path.open().readline().split())
        q=out/f'case{i}.shape';r=random.Random(819439+i)
        rows=[list(range(1,n+1))]
        ls=[]
        for _ in range(128):
            k=r.randrange(3,min(12,n)+1)
            t=[0]+sorted(r.sample(range(1,n),k-1))+[n]
            seq=list(range(k));r.shuffle(seq)
            ls.append(line(t,seq))
        q.write_text(' '.join(map(str,rows[0]))+'\n'+'\n'.join(ls)+'\n')
        with path.open('rb') as f:
            p=subprocess.run([run,q],stdin=f,check=True,capture_output=True,text=True)
        (out/f'{i}.log').write_text(p.stdout); print(i,n,p.stderr.strip(),flush=True);count+=len(ls)
    print('METRIC AUDITED',count,'shapes',flush=True)
def reals():
    r=random.Random(21638)
    for name in ('blocky','cluster'):
        folder2=folder/'paired_cuts'
        i=folder2/f'{name}.in'
        p=[int(x) for x in (folder2/f'{name}.root').read_text().split()]
        q=[int(x) for x in (folder2/f'{name}.paired05_replay.out').read_text().split()]
        a,b=terms(p,q);n=len(p)
        s=[0]
        for j in a[1:-1]:s.append(max(s[-1]+1,1,4*(j//4)))
        s.append(n)
        assert all(i//4==j//4 for i,j in zip(s,a))
        fake=[]
        for k in range(12):
            e=b.copy();r.shuffle(e)
            if e!=b:fake.append(line(s,e))
        rows=[line(a,b),line(s,b)]+fake
        x=out/f'{name}.shape'
        x.write_text(' '.join(map(str,p))+'\n'+'\n'.join(rows)+'\n')
        with i.open('rb') as f:z=subprocess.run([run,x],stdin=f,check=True,capture_output=True,text=True)
        (out/f'{name}.log').write_text(z.stdout)
        print(name,'true-cuts',a,'bins',[i//4 for i in a],"coarse seed",s,"block shape",b, z.stderr.strip(), flush=True)
        print(z.stdout,flush=True,end='')
smallpanel()
reals()
