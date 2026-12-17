"""M / T228–238. Offline tiny oracle; written but NOT run. Python 3.10+, no I/O except stdout.
One synthetic case per call; 0-based names, 1-based time. No hard-budget filtering.
Planned: python3 -B alignment_audit.py --mode pair --n 6 --seed 2887
         python3 -B alignment_audit.py --mode calendar --n 5 --seed 33
         python3 -B alignment_audit.py --mode trap
"""
from argparse import ArgumentParser
from itertools import permutations, combinations
from random import Random


def pos(w):
    return {x:i for i,x in enumerate(w,1)}


def pre(w):
    return [frozenset(w[:i]) for i in range(len(w)+1)]


def rank(w,v):
    a,b = pre(w),pre(v)
    return tuple(len(x & y) for x in a for y in b)


def dominates(r,s):
    return all(a>=b for a,b in zip(r,s,strict=True))


def inv(w,v):
    p=pos(v)
    return sum(p[x]>p[y] for x,y in combinations(w,2))


def sparse(U,V,J,W):
    U,V,J=list(U),list(V),set(J)
    out=[{},{}]
    side=0
    while J:
        if V[0]<U[0]:
            U,V=V,U
            side^=1
        u=U[0]
        x=min((t for t in J if W[t][0]<=u), key=lambda t:(W[t][1],t))
        k=max(i for i,v in enumerate(V)
              if v<=W[x][1] and sum(W[t][1]<v for t in J)==i)
        v=V.pop(k)
        U.pop(0)
        out[side][u]=x
        out[1-side][v]=x
        J.remove(x)
    return out


def brute_calendar(U,V,J,W):
    def candidates(T):
        return [p for p in permutations(J)
                if all(W[x][0]<=i<=W[x][1] for i,x in zip(T,p))]
    a,b=candidates(U),candidates(V)
    out=sparse(U,V,J,W)
    x,y=tuple(out[0][i] for i in U),tuple(out[1][j] for j in V)
    assert x in a and y in b
    r=rank(x,y)
    for s in a:
        for t in b:
            assert dominates(r,rank(s,t)),(U,V,W,x,y,s,t)
    return len(a)*len(b)


def partition(q,rng):
    ans={}
    j=0
    for x in q:
        ans[x]=j
        j+=rng.random()<0.36
    return ans


def blocks(A):
    return [frozenset(z for z in A if A[z]==a) for a in sorted(set(A.values()))]


def ordered(q,A):
    return all(A[i]<=A[j] for i,j in zip(q,q[1:]))


def valid(q,W,H=()):
    p=pos(q)
    return all(W[x][0]<=p[x]<=W[x][1] for x in q) and all(p[x]<p[y] for x,y in H)


def projection(base,A,W):
    p=pos(base)
    ans=[]
    for G in blocks(A):
        a=len(ans)
        b=a+len(G)
        s=next(t for t in range(a,b+1) if t==a+sum(p[x]<=t for x in G))
        D={x for x in G if p[x]<=s}
        E=set(G)-D
        left=[]
        for k in range(s,a,-1):
            x=max((x for x in D if W[x][1]>=k),key=p.get)
            D.remove(x)
            left.append(x)
        ans.extend(reversed(left))
        for k in range(s+1,b+1):
            x=min((x for x in E if W[x][0]<=k),key=p.get)
            E.remove(x)
            ans.append(x)
        assert len(ans)==b and not D and not E
    return tuple(ans)


def check_single(base,A,W,H,cand):
    z=projection(base,A,W)
    assert z in cand,(base,A,z,W,H)
    p=pos(base)
    rz=rank(base,z)
    a=pre(z)
    t=0
    for G in blocks(A):
        u=t+len(G)
        for j in range(t,u+1):
            P=frozenset(base[:j])
            assert len(a[j]-P)==max(len(a[t]-P),len(P-a[u]))
        t=u
    for q in cand:
        assert dominates(rz,rank(base,q)) and inv(base,z)<=inv(base,q)
        moves=0
        for i,j in combinations(range(len(q)),2):
            x,y=q[i],q[j]
            if A[x]==A[y] and p[x]>p[y]:
                s=list(q)
                s[i],s[j]=y,x
                if valid(s,W,H):
                    moves+=1
        assert (moves==0)==(q==z)
    return z


def solve(Xinit,Yinit,A,B,W,H,ca,cb):
    # The two projections need not already be the claimed optimal pair.
    x=check_single(Yinit,A,W,H,ca)
    y=check_single(x,B,W,H,cb)
    # Also check the supplied other base.
    check_single(Xinit,B,W,H,cb)
    U,V=pos(x),pos(y)
    xx,yy={},{}
    for G in blocks(A):
        for K in blocks(B):
            J=G & K
            if not J:
                continue
            p,q=sparse(sorted(U[z] for z in J),sorted(V[z] for z in J),J,W)
            xx.update(p)
            yy.update(q)
    return tuple(xx[i] for i in sorted(xx)),tuple(yy[i] for i in sorted(yy))


def same_blocks(x,y):
    # The rooted permutation is only used to build paired slot indices.
    p=pos(y)
    return tuple(p[z] for z in x)


def audit_components(x,y,A,B,W,H,opt,rng):
    n=len(x)
    v=same_blocks(x,y)
    a=range(n)
    can=[[A[x[e]]==A[z] and B[x[e]]==B[z]
          and W[z][0]<=min(e+1,v[e]) and max(e+1,v[e])<=W[z][1]
          for e in a] for z in a]
    reach=[can[t].copy() for t in x]
    for k in a:
        for i in a:
            if reach[i][k]:
                for j in a:
                    reach[i][j]|=reach[k][j]
    comp=[min(j for j in a if reach[i][j] and reach[j][i]) for i in a]
    # Every same-cell inversion is bracketed by a closed system of interior jobs.
    for i,j in combinations(a,2):
        if v[i]<v[j]:
            continue
        assert comp[i]!=comp[j]
        if (A[x[i]],B[x[i]])==(A[x[j]],B[x[j]]):
            if i+1<=v[j]:
                assert i+1<W[x[j]][0] and W[x[j]][1]<v[i]
            else:
                assert v[j]<W[x[i]][0] and W[x[i]][1]<j+1
    for order in (list(a),sorted(a,key=v.__getitem__)):
        for i,j,k,h in combinations(order,4):
            assert not(comp[i]==comp[k] and comp[j]==comp[h] and comp[i]!=comp[j])
    owner={z:comp[i] for i,z in enumerate(x)}
    kernel=[[rng.randrange(-7,8) for _ in a] for _ in a]

    def fee(w):
        return sum(kernel[i][j] for i,j in combinations(w,2))

    def mate(u):
        z=[None]*n
        for i,t in enumerate(u):
            z[v[i]-1]=t
        return tuple(z)

    ref=fee(x)-fee(y)
    actual=set()
    for u in permutations(a):
        if not all(can[t][e] for e,t in enumerate(u)):
            continue
        z=mate(u)
        assert all(owner[t]==comp[i] for i,t in enumerate(u))
        internal=[(i,j) for i,j in H if owner[i]==owner[j]]
        if not valid(u,W,internal):
            continue
        assert valid(u,W,H) and valid(z,W,H)
        actual.add((u,z))
        delta=ref
        for g in set(comp):
            t=tuple(u[i] if comp[i]==g else x[i] for i in a)
            assert valid(t,W,H) and valid(mate(t),W,H)
            delta+=fee(t)-fee(mate(t))-ref
        assert delta==fee(u)-fee(z)
    assert actual==opt
    return len(set(comp))


def audit_pair(n,rng):
    a=tuple(range(n))
    b=list(a)
    rng.shuffle(b)
    b=tuple(b)
    p=pos(b)
    # Two orders legal by construction. IDs are a topological ordering.
    H=[(i,j) for i,j in combinations(a,2) if p[i]<p[j] and rng.random()<0.26]
    W0=[(rng.randint(1,min(i+1,p[i])),rng.randint(max(i+1,p[i]),n)) for i in a]
    W=list(W0)
    for i,j in sorted(H):
        W[j]=(max(W[j][0],W[i][0]),W[j][1])
    for i,j in reversed(sorted(H)):
        W[i]=(W[i][0],min(W[i][1],W[j][1]))
    A,B=partition(a,rng),partition(b,rng)
    words=[q for q in permutations(a) if valid(q,W0,H)]
    ca=[q for q in words if ordered(q,A)]
    cb=[q for q in words if ordered(q,B)]
    x,y=solve(a,b,A,B,W,H,ca,cb)
    assert x in ca and y in cb
    R=rank(x,y)
    opt=set()
    for s in ca:
        for t in cb:
            rs=rank(s,t)
            assert dominates(R,rs),(a,b,A,B,W,H,x,y,s,t)
            if R==rs:
                opt.add((s,t))
    k=audit_components(x,y,A,B,W,H,opt,rng)
    return dict(orders=len(words),pairs=len(ca)*len(cb),optimal_pairs=len(opt),
                components=k,aligned=(x,y))


def main():
    if not __debug__:
        raise RuntimeError("assertions required")
    arg=ArgumentParser()
    arg.add_argument("--mode",choices=["calendar","pair","trap"],default="pair")
    arg.add_argument("--n",type=int,choices=range(1,7),default=5)
    arg.add_argument("--seed",type=int,default=2887)
    a=arg.parse_args()
    rng=Random(a.seed)
    if a.mode=="pair":
        print(a,audit_pair(a.n,rng))
        return
    if a.mode=="trap":
        U,V,W=[1,3,4],[2,4,6],[(3,4),(2,5),(1,6)]
    else:
        m=a.n
        U,V=(sorted(rng.sample(range(1,2*m+1),m)) for _ in range(2))
        z=V.copy()
        rng.shuffle(z)
        W=[(rng.randint(1,min(u,v)),rng.randint(max(u,v),2*m)) for u,v in zip(U,z)]
    print(a,dict(pairs=brute_calendar(U,V,range(len(U)),W)))


if __name__=="__main__":
    main()
