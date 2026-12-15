from pathlib import Path
from statistics import mean
import sys
root=Path("build/cf2291")
for f in sorted(root.glob(f"bench{sys.argv[1] if len(sys.argv)>1 else 0}-*.in")):
    t=iter(f.read_bytes().split())
    def i():return int(next(t))
    def d():return float(next(t))
    n,L,B=i(),i(),i()
    Q,O,P,X=zip(*[(d(),i(),i(),i()) for _ in range(n)])
    S=[[d() for b in range(n)] for a in range(n)]
    R=[[d() for b in range(n)] for a in range(n)]
    m=i()
    prev=[[] for _ in range(n)]
    succ=[[] for _ in range(n)]
    for _ in range(m):
        a,b=i()-1,i()-1
        prev[b].append(a)
        succ[a].append(b)
    l,r=map(list,zip(*[(i(),i()) for _ in range(n)]))
    deg=list(map(len,prev))
    topo=[a for a in range(n) if not deg[a]]
    for a in topo:
        for b in succ[a]:
            l[b]=max(l[b],l[a]+1)
            deg[b]-=1
            if not deg[b]:topo.append(b)
    for a in reversed(topo):
        for b in prev[a]:
            r[b]=min(r[b],r[a]-1)
    def cost(order):
        c=0
        s=L
        for a in order:
            c+=O[a]*X[a]+P[a]*s
            s+=O[a]
        return c/B
    todo=set(range(n))
    o=[]
    opts=[]
    for x in range(1,n+1):
        avail=[a for a in todo if l[a]<=x and not any(b in todo for b in prev[a])]
        opts.append(len(avail))
        a=min(avail,key=lambda a:(r[a],O[a]/P[a]))
        o.append(a)
        todo.remove(a)
    sr=[(S[a][b],R[a][b]) for a in range(n) for b in range(n) if a!=b]
    best=[min(((R[a][b]-500*S[a][b]/(sum(Q)+90*n),S[a][b],R[a][b]) for b in range(n) if a!=b)) for a in range(n)]
    score=lambda x:f'{min(x):g}/{mean(x):.2f}/{max(x):g}'
    print(f"{f.stem[7:]:7s} n={n} m={m:4} W={mean(b-a+1 for a,b in zip(l,r)):5.1f} opt={mean(opts):4.1f} L={L}, C(Smith/EDF)={cost(sorted(o,key=lambda a:O[a]/P[a])):.3f}/{cost(o):.3f} Q={mean(Q):.1f} S={score([s for s,risk in sr])} R={score([risk for s,risk in sr])} best(S,R)={mean(s for _,s,risk in best):.2f}/{mean(risk for _,s,risk in best):.3f}")
