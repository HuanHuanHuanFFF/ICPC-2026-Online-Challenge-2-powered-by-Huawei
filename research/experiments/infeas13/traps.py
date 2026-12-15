"""Synthetic open instances and tiny exhaustive corridor oracle. Run from root."""
from random import Random
from pathlib import Path
from itertools import permutations
from subprocess import run
import sys, re, math

b=Path("build/cf2291/infeas13")
def write(name,n,goal,edges,windows,sc=96,tasks=None,budget=1000000000,S=None,R=None):
    if tasks is None:tasks=[(50,1,1,1)]*n
    if R is None:R=[[0]*n]*n
    if S is None:
        S=[[0]*n for _ in range(n)]
        for i in range(n-1):
            S[i][i+1]=sc
        for x,y in zip(goal,goal[1:]):
            S[x][y]=100
    with (b/(name+".in")).open("w") as f:
        def emit(*a):print(*a,file=f)
        emit(n,1,budget)
        for x in tasks:emit(*x)
        for x in S:emit(*x)
        for x in R:emit(*x)
        emit(len(edges))
        for i,j in edges:emit(i+1,j+1)
        for i,j in windows:emit(i+1,j+1)
    for tag,arr in [("id",range(n)),("goal",goal)]:
        (b/(name+"."+tag)).write_text(" ".join(str(x+1) for x in arr)+"\n")

def braid(r):
    rows=17
    stride=22
    n=rows*stride
    f=[[stride*i+j*6+2 for j in range(r)] for i in range(rows)]
    goal=list(range(n))
    edges=[]
    w=[(i,i) for i in range(n)]
    for i,seq in enumerate(f):
        for j,x in enumerate(seq):
            goal[x]=f[(i+1)%rows][j]
            w[x]=(0,n-1)
            if j:edges.append((seq[j-1],x))
    write(f"braid{r}",n,goal,edges,w)
def chains(r,seed):
    rng=Random(seed)
    n=300
    base=[i%r for i in range(n)]
    rng.shuffle(base)
    target=base.copy()
    rng.shuffle(target)
    jobs=[[i for i,x in enumerate(base) if x==k] for k in range(r)]
    edges=[p for chain in jobs for p in zip(chain,chain[1:])]
    goal=[jobs[k].pop(0) for k in target]
    write(f"chain{r}",n,goal,edges,[(0,n-1)]*n,93)

def isolated(size,depth,seed,name=None,tiny=False):
    rng=Random(seed)
    n=size*(3 if tiny else max(4,380//size))
    gap=n//size
    x=[gap*i+1 for i in range(size)]
    chains=list(range(size//depth))*depth
    rng.shuffle(chains)
    jobs=[[x[i] for i,c in enumerate(chains) if c==k] for k in range(size//depth)]
    edges=[p for chain in jobs for p in zip(chain,chain[1:])]
    w=[(i,i) for i in range(n)]
    S=[[0]*n for _ in range(n)]
    for i in range(n-1):S[i][i+1]=90
    for i in x:
        w[i]=(0,n-1)
        for j in x:
            S[j-1][i]=rng.randint(0,100);S[i][j+1]=rng.randint(0,100)
    write(name or f"iso{size}d{depth}s{seed}",n,range(n),edges,w,S=S)
    return x,edges,S

def toxic(r,seed):
    rng=Random(seed)
    rows=13;gap=7;n=rows*r*gap
    f=[[gap*(r*i+j)+1 for j in range(r)] for i in range(rows)]
    w=[(i,i) for i in range(n)]
    edges=[]
    S=[[0]*n for _ in range(n)]
    goal=list(range(n))
    for i in range(n-1):S[i][i+1]=80
    for i,seq in enumerate(f):
        for j,x in enumerate(seq):
            if j:edges.append((seq[j-1],x))
            w[x]=(0,n-1)
            y=f[(i+1)%rows][j]
            goal[x]=y
            S[x-1][y]=65 if j==0 else 94
            S[y][x+1]=80 if j==0 else 86
            if j>=1 and rng.random()<.15:
                z=f[rng.randrange(rows)][j]
                if z not in (x,y):S[x-1][z]=100;S[z][x+1]=100
    write(f"toxic{r}s{seed}",n,goal,edges,w,S=S)

def variable(size,depth,seed):
    rng=Random(12+seed*107)
    n=420
    # For odd seeds remove the guaranteed gap between consecutive slots.
    free=sorted(rng.sample(range(1,n-1),size)) if seed%2 else sorted(rng.sample(range(1,n-1,2),size))
    labels=[i%(size//depth) for i in range(size)]
    rng.shuffle(labels)
    groups=[[x for x,c in zip(free,labels) if c==k] for k in set(labels)]
    edges=[p for chain in groups for p in zip(chain,chain[1:])]
    for _ in range(size//6):
        e=tuple(sorted(rng.sample(free,2)))
        if e not in edges:edges.append(e)
    w=[(i,i) for i in range(n)]
    S=[[45]*n for _ in range(n)]
    R=[[.275]*n for _ in range(n)]
    tasks=[(rng.randint(25,85),rng.randint(1,50000),rng.randint(1,10000),rng.randint(1,10000)) for _ in range(n)]
    l=1;cost=0
    for _,o,p,q in tasks:
        cost+=p*l+o*q
        l+=o
    for i in free:
        w[i]=(rng.randrange(i+1),rng.randrange(i,n)) if rng.randrange(3)==0 else (0,n-1)
        for j in range(n):
            S[i][j]=rng.randint(0,100);S[j][i]=rng.randint(0,100)
            R[i][j]=rng.randrange(751)/1000;R[j][i]=rng.randrange(751)/1000
    write(f"var{size}s{seed}",n,range(n),edges,w,tasks=tasks,budget=int(cost*1.18),S=S,R=R)

def brute_iso(exe,mode="cpl:1000:1:1000000"):
    for h in range(50):
        x,edges,S=isolated(8,[2,4][h%2],h,"micro",True)
        def value(p):return sum(S[i-1][j]+S[j][i+1] for i,j in zip(x,p))
        opt=max(value(p) for p in permutations(x) if all(p.index(i)<p.index(j) for i,j in edges))
        with (b/"micro.in").open("rb") as fi:
            p=run([str(b/(exe+".exe")),mode,str(b/"micro.id")],stdin=fi,capture_output=True,check=True,text=True)
        ids=list(int(i)-1 for i in p.stdout.split())
        got=value([ids[i] for i in x])
        assert got==opt,(h,opt,got,p.stderr)
    print("isolated ok: 50 cases x 8 slots")

def brute(exe):
    rng=Random(66)
    for z in range(35):
        n=8
        edges=[(i,j) for i in range(n) for j in range(i+1,n) if rng.random()<.07]
        windows=[(rng.randint(0,i),rng.randint(i,n-1)) if rng.random()<.4 else (0,n-1) for i in range(n)]
        tasks=[(rng.randint(0,100),rng.randint(1,220),rng.randint(1,300),1) for _ in range(n)]
        S=[[rng.randint(0,100) for _ in range(n)] for _ in range(n)]
        R=[[rng.randint(0,1000)/1000 for _ in range(n)] for _ in range(n)]
        budget=3000000
        D=sum(t[0] for t in tasks)+sum(S[i][i+1] for i in range(n-1))
        write("micro",n,range(n),edges,windows,tasks=tasks,budget=budget,S=S,R=R)
        opt=[-1e99]*3
        for p in permutations(range(n)):
            if any(not(windows[x][0]<=i<=windows[x][1]) for i,x in enumerate(p)):continue
            if any(p.index(x)>p.index(y) for x,y in edges):continue
            k=max(sum(p[j]>i for j in range(i+1)) for i in range(n))
            if k>2:continue
            G=sum(S[x][y] for x,y in zip(p,p[1:]))
            E=sum(R[x][y] for x,y in zip(p,p[1:]))
            C=sum(tasks[x][1]*tasks[y][2] for i,x in enumerate(p) for y in p[i+1:])
            v=1000*(G-D*(.002*E+C/budget))
            for h in range(k,3):opt[h]=max(opt[h],v)
        for h in [1,2]:
            with (b/"micro.in").open("rb") as fi:
                p=run([str(b/(exe+".exe")),f"x{h}",str(b/"micro.id")],stdin=fi,capture_output=True,check=True,text=True)
            val=float(re.search("linear=([-0-9.]+)",p.stderr)[1])
            assert abs(val-opt[h])<1e-5,(z,h,opt[h],val,p.stderr)
    print("brute ok: 35 cases x 2 corridors")

if __name__=="__main__":
    for r in (1,2,3):braid(r)
    for r in (4,8,12):chains(r,777)
    for seed in range(3):
        for n,d in [(24,2),(24,4),(48,2),(48,4),(48,8),(80,4)]:isolated(n,d,seed)
        for r in (2,3,4):toxic(r,seed)
    if len(sys.argv)>1:
        if sys.argv[1]=="var":
            for n,d in [(48,4),(72,8),(104,4)]:
                for seed in range(4):variable(n,d,seed)
        elif len(sys.argv)>2:brute_iso(sys.argv[1],{"ports":"ports:1000:200:40","candidate":"candidate:1000"}.get(sys.argv[2],"cpl:1000:1:1000000"))
        else:brute(sys.argv[1])
