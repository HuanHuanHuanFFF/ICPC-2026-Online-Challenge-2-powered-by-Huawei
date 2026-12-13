from pathlib import Path
import math, statistics as st

b = Path("build/cf2291/blankC13")
b.mkdir(parents=True, exist_ok=True)
def inspect(p):
    vals = iter(p.read_bytes().split())
    n,init,budget = (int(next(vals)) for i in range(3))
    q,vol,price,pout = zip(*((float(next(vals)),int(next(vals)),int(next(vals)),int(next(vals))) for i in range(n)))
    base = init*sum(price)+sum(o*k for o,k in zip(vol,pout))
    def frac(order):
        c = base
        v = 0
        for u in order:
            c += v*price[u]
            v += vol[u]
        return c/budget
    order = sorted(range(n),key=lambda i:vol[i]/price[i])
    lo,hi = frac(order),frac(order[::-1])
    gain = [[float(next(vals)) for i in order] for j in order]
    risk = [[float(next(vals)) for i in order] for j in order]
    m=int(next(vals))
    pred, succ = [[] for i in order],[[] for i in order]
    for _ in range(m):
        i,j=int(next(vals))-1,int(next(vals))-1
        pred[j].append(i)
        succ[i].append(j)
    L,R=map(list,zip(*((int(next(vals))-1,int(next(vals))-1) for i in order)))
    raw = st.mean(r-l+1 for l,r in zip(L,R))
    cnt = list(map(len,pred))
    top = [i for i in order if cnt[i]==0]
    depth=[1]*n
    before = [0]*n
    after = [0]*n
    for i in top:
        L[i]=max(L[i],before[i].bit_count())
        for j in succ[i]:
            before[j] |= before[i]|(1<<i)
            L[j]=max(L[j],L[i]+1)
            depth[j]=max(depth[j],depth[i]+1)
            cnt[j]-=1
            if not cnt[j]:
                top.append(j)
    for i in top[::-1]:
        R[i]=min(R[i],n-1-after[i].bit_count())
        for j in pred[i]:
            after[j] |= after[i]|(1<<i)
            R[j]=min(R[j],R[i]-1)
    e = []
    factor=(sum(q)+90*(n-1))*0.002
    for i in order:
        v=sorted((gain[i][j]-factor*risk[i][j] for j in order if i!=j and L[i]+1<=R[j] and R[i]+1>=L[j] and not(before[i]>>j&1)),reverse=True)
        if v:e.append(v)
    return (f"{p.stem} n={n} m={m} closure={sum(i.bit_count() for i in before)} depth={max(depth)} W={raw:.0f}->{st.mean(r-l+1 for l,r in zip(L,R)):.0f} "
            f"fixed={sum(r==l for l,r in zip(L,R))} C={lo:.3f}~{hi:.3f} avg={(lo+hi)*0.5:.3f} "
            f"Q={st.mean(q):.1f} Emean={st.mean(st.mean(v) for v in e):.1f} Erms={st.mean(st.pstdev(v) for v in e):.1f} "
            f"deg={st.mean(len(v) for v in e):.1f} E1,5,20="+' '.join(f"{st.mean(v[min(k-1,len(v)-1)] for v in e):.1f}" for k in [1,5,20]))

lines=[inspect(p) for p in sorted(b.parent.glob("bench0-*.in"))]
print(*lines,sep="\n")
(b/"stats.txt").write_text("\n".join(lines)+"\n")
