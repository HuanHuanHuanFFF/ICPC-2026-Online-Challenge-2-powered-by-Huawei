"""M T219–226: a tiny independent finite oracle, written but NOT run.
One planted instance, Python 3.10+, assertions on, no external input or files.
Suggested: python3 -B envelope_audit.py --n 5 --k 3 --seed 8709
Coordinates are 0-based items, 1-based slots; costs/budget deliberately absent.
"""
from argparse import ArgumentParser
from itertools import combinations,permutations
from math import comb
from random import Random


def subs(T):
    for j in range(len(T)+1):
        for A in combinations(sorted(T),j):
            yield frozenset(A)


def words(Q,V):
    for w in permutations(sorted(V)):
        p={x:j for j,x in enumerate(w)}
        if all(p[x]<p[y] for x,y in Q):
            yield w


def independent_maximal(P,V):
    """Try every subrelation, no reliance on concept or event representation."""
    good=[]
    for R in subs(P):
        d=[frozenset(x for x,y in R if y==z) for z in V]
        if any(not(x<=y or y<=x) for x,y in combinations(d,2)):
            continue
        if all(not(y==z) or (x,w) in R for x,y in R for z,w in R):
            good.append(R)
    ans=[]
    for R in sorted(good,key=len,reverse=True):
        if not any(R<=other for other in ans):
            ans.append(R)
    return set(ans)


def D_fun(P,V):
    return lambda C:frozenset(y for y in V if all((x,y) in P for x in C))


def concepts(P,V,D):
    def E(B):
        return frozenset(x for x in V if all((x,y) in P for y in B))
    lattice=[C for C in subs(V) if E(D(C))==C]
    def paths(C,start):
        if C==V:
            yield start
            return
        for target in lattice:
            if C<target and not any(C<W<target for W in lattice):
                yield from paths(target,start+[target])
    empty=frozenset()
    for path in paths(empty,[empty]):
        layers=[]
        Q=set()
        for a,b in zip(path,path[1:]):
            A=V-a-D(b)
            U=D(a)-D(b)
            B=b-a
            Q.update((x,y) for x in a for y in U)
            layers.append((a,b,A,U,B))
            assert not any((x,y) in P for x in B for y in U)
        yield frozenset(Q),layers


def truth(Q,V,W=None):
    I,E,T=set(),set(),set()
    n=0
    for x in words(Q,V):
        if W is not None and any(not W[t][0]<=j<=W[t][1] for j,t in enumerate(x,1)):
            continue
        n+=1
        for k in range(len(x)+1):
            S=frozenset(x[:k])
            I.add(S)
            if k<len(x):
                E.add((S,x[k]))
            if k+1<len(x):
                T.add((S,x[k],x[k+1]))
    assert n>0
    return I,E,T


def binary(r,k):
    return comb(r,k) if 0<=k<=r else 0


def counts(L,V,D):
    I=1
    E=T=0
    for j,(C,H,A,U,B) in enumerate(L):
        w=len(A)
        s=w-len(B)
        for k in range(1,w+1):
            h=binary(w,k)-binary(s,k)
            I+=h
            E+=h*k
            T+=h*k*(k-1)
        for i in range(j):
            _,end,_,_,older=L[i]
            if not D(end)&C:
                T+=len(older)*len(U)*(1<<(len(V)-len(D(end))-len(C)))
    return I,E,T


def ideal(I,H):
    return all(y not in I or x in I for x,y in H)


def layer(C,A,H,W):
    nodes=[C|t for t in subs(A) if ideal(C|t,H)]
    add={I:set() for I in nodes}
    for I in nodes:
        for x in A-I:
            if W[x][0]<=len(I)+1<=W[x][1] and I|{x} in add:
                add[I].add(x)
    return nodes,add


def hall_table(C,F,H,Q,W):
    c,f=len(C),len(F)
    lam={x:max([W[x][0]]+[W[y][0] for y,z in H|Q if z==x]) for x in C|F}
    tau=[]
    for j in range(1,f+2):
        tau.append(next(p for p in range(1,c+f+2)
                        if p-sum(lam[x]<=p for x in C)>=j))
    assert tau[-1]==c+f+1
    k0=max([0]+[j for j,t in enumerate(tau,1) if t<c+j])
    passed=set()
    for T in subs(F):
        if not ideal(C|T,H):
            continue
        rule=(len(T)>=k0 and all(sum(lam[x]<=p for x in T)>=k
                                  for k,p in enumerate(tau[:len(T)],1)))
        if rule:
            passed.add(C|T)
    return passed


def filtered(Q,L,V,D,H,W):
    """Build forward/backward layer reachability without enumerating full words."""
    left=[]
    start={frozenset()}
    for a,b,A,U,B in L:
        assert start==hall_table(a,V-a-D(a),H,Q,W)
        nodes,add=layer(a,A,H,W)
        now=set(start)
        for I in nodes:
            if I in now:
                now.update(I|{x} for x in add[I])
        left.append((now,add))
        start={I for I in now if b<=I}
    assert start=={V}
    right=[None]*len(L)
    finish={V}
    n=len(V)
    RH=frozenset((y,x) for x,y in H)
    RQ=frozenset((y,x) for x,y in Q)
    RW={x:(n+1-r,n+1-l) for x,(l,r) in W.items()}
    for j in reversed(range(len(L))):
        a,b,A,U,B=L[j]
        assert {V-I for I in finish}==hall_table(D(b),V-b-D(b),RH,RQ,RW)
        nodes,add=layer(a,A,H,W)
        now=set(finish)
        for I in reversed(nodes):
            if any(I|{x} in now for x in add[I]):
                now.add(I)
        right[j]=now
        finish={I for I in now if not I&D(a)}
    assert finish=={frozenset()}
    vs,es,steps={V},set(),set()
    for j,(a,b,A,U,B) in enumerate(L):
        reach,add=left[j]
        for I in reach:
            if b<=I:
                continue
            if I in right[j]:
                vs.add(I)
            for x in add[I]:
                if I|{x} in right[j]:
                    es.add((I,x))
                for y in add[I|{x}]:
                    if I|{x,y} in right[j]:
                        steps.add((I,x,y))
        for i in range(j):
            _,end,_,_,older=L[i]
            if D(end)&a:
                continue
            for T in subs(V-D(end)-a):
                for x in older:
                    I=(a-{x})|T
                    for y in U:
                        if I in left[i][0] and I|{x,y} in right[j] and ideal(I|{x},H):
                            t=len(I)
                            if W[x][0]<=t+1<=W[x][1] and W[y][0]<=t+2<=W[y][1]:
                                steps.add((I,x,y))
    return vs,es,steps


def main():
    if not __debug__:
        raise RuntimeError("assertions required")
    arg=ArgumentParser()
    arg.add_argument("--n",type=int,choices=range(1,6),default=5)
    arg.add_argument("--k",type=int,choices=range(1,7),default=3)
    arg.add_argument("--seed",type=int,default=8709)
    a=arg.parse_args()
    rng=Random(a.seed)
    V=frozenset(range(a.n))
    pp=[rng.sample(sorted(V),len(V)) for _ in range(a.k)]
    pos=[{x:i for i,x in enumerate(p,1)} for p in pp]
    P=frozenset((x,y) for x in V for y in V if all(h[x]<h[y] for h in pos))
    H={(x,y) for x,y in sorted(P) if rng.random()<0.45}
    H=frozenset((x,y) for x,y in P if (x,y) in H or
                any((x,z) in H and (z,y) in H for z in V))
    while True:
        h=H|frozenset((x,y) for x,y in P if any((x,z) in H and (z,y) in H for z in V))
        if h==H:
            break
        H=h
    W={x:(rng.randint(1,min(h[x] for h in pos)),rng.randint(max(h[x] for h in pos),a.n))
       for x in V}
    D=D_fun(P,V)
    exact=independent_maximal(P,V)
    seen=set()
    report=[]
    for Q,L in concepts(P,V,D):
        assert Q<=P and Q not in seen
        seen.add(Q)
        bare=truth(Q,V)
        assert tuple(map(len,bare))==counts(L,V,D)
        real=truth(Q|H,V,W)
        assert filtered(Q,L,V,D,H,W)==real,(P,H,W,L)
        report.append((max(len(a[2]) for a in L),*map(len,bare),*map(len,real)))
    assert seen==exact,(P,seen,exact)
    print(a,dict(parents=pp,maximum_orders=len(seen),metrics=report))


if __name__=="__main__":
    main()
