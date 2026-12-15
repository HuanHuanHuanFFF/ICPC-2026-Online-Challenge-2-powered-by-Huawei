"""Independent small-case reference, tight-budget and full-size stress tests."""
import itertools
import math
from pathlib import Path
from random import Random
import re
import subprocess
import sys

root = Path("build/cf2291")
out = root/"blankB13"
rng=Random(7193831)
exe=out/(sys.argv[1]+".exe")
params=sys.argv[2:]

def test(n,case,kind):
    p=[rng.randint(1,10000) for _ in range(n)]
    o=[rng.randint(0,50000) for _ in range(n)]
    q=[rng.randint(1,10000) for _ in range(n)]
    Q=[rng.randrange(101) for _ in range(n)]
    if kind=="zero":o=[0]*n
    L=200000
    g=[[rng.randrange(100001)/1000. for _ in range(n)] for _ in range(n)]
    r=[[rng.randrange(600)/1000. for _ in range(n)] for _ in range(n)]
    order=list(range(n))
    rng.shuffle(order)
    if kind=="smith":order.sort(key=lambda a:o[a]/p[a])
    edges=[]
    pred=[0]*n
    for i,u in enumerate(order):
        for v in order[i+1:]:
            if len(edges)<5000 and rng.random()<(2./n if kind!="dense" else 24./n):
                edges.append((u,v))
                pred[v]|=1<<u
    lo=[0]*n;hi=[n-1]*n
    if kind not in ("smith","zero"):
        for i,u in enumerate(order):
            d=rng.randint(0,max(5,n//4))
            lo[u]=max(0,i-d)
            hi[u]=min(n-1,i+rng.randint(0,d))
    const=sum(a*b for a,b in zip(o,q))+L*sum(p)
    def cost(a):
        c=const
        pref=0
        for u in a:
            c+=p[u]*pref
            pref+=o[u]
        return c
    if kind=="exact":
        # Independent, sparse Python ideal DP. These examples do not
        # encode an obvious feasible budget witness in the job numbering.
        active={0:(const,0)}
        for i in range(n):
            nxt={}
            for mask,(c,pref) in active.items():
                for u in range(n):
                    if not mask>>u&1 and not pred[u]&~mask and lo[u]<=i<=hi[u]:
                        nm=mask|1<<u
                        z=c+p[u]*pref
                        if nm not in nxt or z<nxt[nm][0]:
                            nxt[nm]=(z,pref+o[u])
            active=nxt
        B=active[(1<<n)-1][0]
    else:B=cost(order)
    f=out/f"self-{kind}-{case}.in"
    with f.open("w",encoding="ascii") as w:
        print(n,L,B,file=w)
        for row in zip(Q,o,p,q):print(*row,file=w)
        for a in g+r:print(*a,file=w)
        print(len(edges),file=w)
        for u,v in edges:print(u+1,v+1,file=w)
        for a,b in zip(lo,hi):print(a+1,b+1,file=w)
    dst=f.with_suffix(".out")
    with f.open("rb") as src,dst.open("wb") as f2:
        job=subprocess.run([exe,*params],stdin=src,stdout=f2,stderr=subprocess.PIPE)
    if job.returncode:raise RuntimeError(job.returncode,job.stderr.decode())
    sc=subprocess.run([root/"score.exe",f,dst],capture_output=True,text=True)
    points=float(re.search(r"points: ([.0-9]+)",sc.stdout)[1])
    if sc.returncode:
        print(kind,n,case,"invalid",sc.stdout)
        return False
    if n<=8:
        def valid(a):
            seen=0
            for i,u in enumerate(a):
                if pred[u]&~seen or not lo[u]<=i<=hi[u]:return False
                seen|=1<<u
            return cost(a)<=B
        def score(a):
            num=sum(Q)+sum(g[x][y] for x,y in zip(a,a[1:]))
            den=sum(Q)+100*(n-1)
            risk=sum(r[x][y] for x,y in zip(a,a[1:]))
            return 100*(num/den if den else 1.)*math.exp(-cost(a)/B-.002*risk)
        ans=max(score(a) for a in itertools.permutations(range(n)) if valid(a))
        assert abs(ans-points)<1.e-7,(ans,points)
    return True

cases=([(i%8+1,"random") for i in range(24)]
       +[(n,"exact") for n in (11,16,20,22,23,28,35,40) for _ in range(2)]
       +[(n,"smith") for n in (22,23,51,100,500)]
       +[(500,"dense"),(500,"zero")])
success=sum(test(n,i,kind) for i,(n,kind) in enumerate(cases))
print("passed",success,"of",len(cases))
