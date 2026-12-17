"""M T228–231, T240–246. Tiny independent checks, WRITTEN BUT NOT RUN.
No external data, no I/O except stdout. One case per invocation; Python 3.10+.
Planned: python3 -B anchor_fee_audit.py --mode planted --n 6 --seed 9
         python3 -B anchor_fee_audit.py --mode trap
         python3 -B anchor_fee_audit.py --mode clique --n 5 --k 3 --seed 2
Positions and task IDs are 1-based; root is always the identity.
"""
from argparse import ArgumentParser
from collections import defaultdict
from itertools import permutations,combinations
from random import Random


def subsets(A):
    A=tuple(sorted(A))
    for k in range(len(A)+1):
        for x in combinations(A,k):
            yield frozenset(x)


def rev(w,a,b):
    q=list(w)
    q[a-1],q[b-1]=q[b-1],q[a-1]
    return tuple(q)


def C(q,p,O):
    length=1
    c=0
    for x in q:
        c+=p[x]*length+O[x]
        length+=O[x]
    return c


def valid(q,W,H):
    pos={x:i for i,x in enumerate(q,1)}
    return all(W[x][0]<=i<=W[x][1] for x,i in pos.items()) and all(pos[x]<pos[y] for x,y in H)


def mask(q):
    I=frozenset()
    out=[I]
    for x in q:
        I=I|{x}
        out.append(I)
    return out


def prop(V,W,H):
    out=W.copy()
    for x,y in sorted(H):
        out[y]=(max(out[x][0],out[y][0]),out[y][1])
    for x,y in reversed(sorted(H)):
        out[x]=(out[x][0],min(out[x][1],out[y][1]))
    return out


def audit_packet(V,H,W,words):
    n=len(V)
    P=mask(V)
    sets=defaultdict(set)
    profiles=[]
    for q in words:
        pre=mask(q)
        e=tuple(len(I-P[s]) for s,I in enumerate(pre))
        profiles.append((e,pre))
        for s,I in enumerate(pre):
            sets[s].add(I)

    def left(a,b,t,V,W):
        # Independent direct count at each event (no range tables).
        if any(W[x][0]>t for x in b):
            return False
        for j in V:
            d=sum(W[x][0]<=j for x in a)-sum(W[x][0]<=j for x in b)
            if d>0 and sum(W[x][0]<=j for x in range(j+1,t+1))<d:
                return False
        return True

    RW={n+1-x:(n+1-r,n+1-l) for x,(l,r) in W.items()}
    for a in subsets(V):
        if not a:
            continue
        for b in combinations(range(max(a)+1,n+1),len(a)):
            b=frozenset(b)
            lo,hi=max(a),min(b)
            real=[]
            for t in range(lo,hi):
                I=(P[t]-a)|b
                ok=all(y not in I or x in I for x,y in H) and left(a,b,t,V,W)
                ok=ok and left({n+1-x for x in b},{n+1-x for x in a},n-t,V,RW)
                assert ok==(I in sets[t]),(a,b,t,W,H)
                if ok:
                    real.append(t)
            if real:
                assert real==list(range(real[0],real[-1]+1))
                want=tuple(min(len(a&S),len(b-S)) for S in P)
                assert any(e==want and all(pre[t]==(P[t]-a)|b for t in real)
                           for e,pre in profiles),(a,b,real,W,H)


def audit(V,W0,H,p,O,B):
    n=len(V)
    W=prop(V,W0,H)
    words=[q for q in permutations(V) if valid(q,W0,H)]
    assert words and words[0]==V
    assert set(words)=={q for q in permutations(V) if valid(q,W,H)}
    audit_packet(V,H,W,words)
    cost={q:C(q,p,O) for q in words}
    anchors=defaultdict(list)
    only_bad=bad_budget=weak_bad=strong_bad=False
    pure={}
    for q in words:
        a=mask(q)
        for T in subsets(range(1,n)):
            anchors[tuple((i,a[i]) for i in sorted(T))].append(q)
        pure[q]={(i,j) for i,j in combinations(V,2)
                  if q[i-1]>q[j-1] and W[q[i-1]][1]>=j and W[q[j-1]][0]<=i}
        for s,t in pure[q]:
            j,i=q[s-1],q[t-1]
            v=rev(q,s,t)
            S=q[s:t-1]
            unique=not any((h,k)!=(s,t) and s<=h and k<=t for h,k in pure[q])
            if unique:
                assert v in cost
                only_bad|=cost[v]>cost[q]
                bad_budget|=cost[q]<=B<cost[v]
            if v not in cost:
                continue
            a0=p[i]+sum(p[z] for z in S)
            a1=p[j]+sum(p[z] for z in S)
            b0=O[i]+sum(O[z] for z in S)
            b1=O[j]+sum(O[z] for z in S)
            assert cost[q]-cost[v]==a0*b1-a1*b0
            if cost[q]<cost[v]:
                weak_bad|=all((z>=i or W[z][0]>s) and (z<=j or W[z][1]<t) for z in S)
                strong_bad|=all((z>=j or W[z][0]>s) and (z<=i or W[z][1]<t) for z in S)
    actual_bad=actual_budget=False
    P=mask(V)
    ranks={q:tuple(len(x&y) for x in P for y in mask(q)) for q in words}
    for keys,F in anchors.items():
        cuts={i for i,t in keys}
        end=[q for q in F if not any(all(h not in cuts for h in range(i,j))
                                     for i,j in pure[q])]
        assert len(end)==1,(keys,F,W)
        z=end[0]
        assert all(all(r>=s for r,s in zip(ranks[z],ranks[q])) for q in F)
        assert all(not any((q[i-1]>q[j-1] and all(h not in cuts for h in range(i,j))
                            and rev(q,i,j) in cost) for i,j in combinations(V,2))
                   ==(q==z) for q in F)
        optimum=min(map(cost.get,F))
        actual_bad|=cost[z]>optimum
        actual_budget|=optimum<=B<cost[z]
    assert only_bad==weak_bad==strong_bad==actual_bad
    assert bad_budget==actual_budget

    def gain(i,j,S):
        return ((p[i]+sum(p[z] for z in S))*(O[j]+sum(O[z] for z in S))
                -(p[j]+sum(p[z] for z in S))*(O[i]+sum(O[z] for z in S)))
    for Z in (frozenset(V),frozenset(V[1:-1])):
        adjacent=all(gain(i,i+1,S)>=0 for i in V[:-1] for S in subsets(Z-{i,i+1}))
        entire=all(gain(i,j,S)>=0 for i,j in combinations(V,2) for S in subsets(Z-{i,j}))
        assert adjacent==entire
        if adjacent:
            assert not actual_bad
    return dict(orders=len(words),families=len(anchors),fee_failure=actual_bad,
                budget_failure=actual_budget,B=B)


def clique(v,k,rng):
    """T246: compare planted graph's clique answer against all possible filters.
    Does not exhaust other swaps (the analytical exclusion is still needed).
    """
    if not 2<=k<=v<=6:
        raise ValueError("2<=k<=n<=6")
    nodes=range(v)
    E=[e for e in combinations(nodes,2) if rng.random()<.65]
    has=any(all(e in E for e in combinations(G,2)) for G in combinations(nodes,k))
    if len(E)<k*(k-1)//2:
        assert not has
        return dict(early_no=True)
    N=len(E)+v+3
    T=k*(k+1)//2
    p0=N-T-1
    eids={edge:id for id,edge in enumerate(E,3)}
    vids={x:3+len(E)+x for x in nodes}
    H={(eids[e],vids[x]) for e in E for x in e}
    P=tuple(range(1,N+1))
    p={x:2 if x==2 or x in eids.values() else 1 for x in P}
    O={x:2*p[x] for x in P}
    O[1],O[2]=0,1
    W={x:(1,N) if x in (1,2) else (1,N-1) for x in P}
    W[N]=(p0-1,N)
    B=C(P,p,O)+1+5*sum(p[x] for x in P[2:])-3*k*k
    assert valid(P,W,H)
    found=False
    for S in subsets(P[2:-1]):
        if len(S)>T or any(x in S and y not in S for x,y in H):
            continue
        middle=tuple(sorted(S))
        left=tuple(i for i in P[2:-1] if i not in S)
        Y=left+(N,2)+middle+(1,)
        Z=left+(N,1)+middle+(2,)
        assert valid(Y,W,H) and valid(Z,W,H)
        found|=C(Y,p,O)<=B<C(Z,p,O)
        assert C(Z,p,O)-C(Y,p,O)==sum(p[i] for i in S)-1
    assert has==found
    return dict(answer=has,n=N,edges=E)


def main():
    if not __debug__:
        raise RuntimeError("assertions required")
    ap=ArgumentParser()
    ap.add_argument("--mode",choices=("trap","planted","clique"),default="planted")
    ap.add_argument("--n",type=int,choices=range(1,7),default=5)
    ap.add_argument("--k",type=int,default=3)
    ap.add_argument("--seed",type=int,default=9)
    a=ap.parse_args()
    rng=Random(a.seed)
    if a.mode=="clique":
        print(a,clique(a.n,a.k,rng))
        return
    if a.mode=="trap":
        V=(1,2,3,4)
        W={x:(1+(x==2),4) for x in V}
        H=set()
        p=dict(zip(V,[1,2,10,1]))
        O=dict(zip(V,[0,0,10,2]))
        B=62
    else:
        V=tuple(range(1,a.n+1))
        W={x:(rng.randint(1,x),rng.randint(x,a.n)) for x in V}
        H={(i,j) for i,j in combinations(V,2) if rng.random()<.08}
        p={x:rng.randint(1,8) for x in V}
        O={x:rng.randint(0,7) for x in V}
        B=C(V,p,O)+rng.randrange(60)
    result=audit(V,W,H,p,O,B)
    if a.mode=="trap":
        assert result["budget_failure"]
    print(a,result)


if __name__=="__main__":
    main()
