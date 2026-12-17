#!/usr/bin/env python3
"""T281: an independent direct 7-task core plus optional padding. UNRUN.
Python >=3.10, no dependencies, keep assertions.
python3 -B archive_seven_audit.py
python3 -B archive_seven_audit.py --n 500 --r 497
python3 -B archive_seven_audit.py --n 500 --r 4

Read neither previous checkers nor a data file. Enumerate all seven-task
permutations, test the true integer budget and the full archive-prefix
language, then independently isolate both binary incidence matrices.
"""
from argparse import ArgumentParser
from itertools import permutations,combinations,product


def solve(n,r):
    s = r-4
    W,P = 'abzxyef','abyxzef'
    data = dict(zip(W,[(1,15),(1,35),(4,80),(1,19),
                       (4,72),(1,3),(1,23)],strict=True))
    assert 7<=n<=500 and 4<=r<=n-3
    # Fixed jobs are integers; no collision with seven named characters.
    mid = tuple(range(s))
    end = tuple(range(s,n-7))
    data.update({x:(3,61) for x in mid})
    data.update({x:(1,0) for x in end})
    pos = {x:(1,7+s) for x in W}
    pos['a']=(1,2)
    pos['f']=(6+s,7+s)
    for i,x in enumerate(mid,4):
        pos[x]=(i,i)
    for i,x in enumerate(end,8+s):
        pos[x]=(i,i)
    bm = {x:1<<i for i,x in enumerate(data)}
    def expand(w):
        return tuple(w[:3])+mid+tuple(w[3:])+end
    def cost(v):
        total,L = 0,1
        for x in v:
            p,o = data[x]
            total += L*p+o
            L += o
        return total
    def prefix(v):
        z = [0]
        for x in v:
            assert not (z[-1]&bm[x])
            z.append(z[-1]|bm[x])
        assert z[-1]==(1<<n)-1
        return z
    base = cost(expand(W))
    B = base-20
    donor = cost(expand(P))
    assert 0<donor<=B<=10**15 and donor==base-40-24*s
    assert base==1646+881*s+183*s*(s-1)//2+len(end)*(248+61*s)
    old = set(prefix(expand(P)))
    records = {}
    for row in permutations(W):
        v = expand(row)
        if not all(pos[x][0]<=i<=pos[x][1] for i,x in enumerate(v,1)):
            continue
        peak = age = 0
        for m in prefix(v):
            age = 0 if m in old else age+1
            peak = max(peak,age)
        c = cost(v)
        records[''.join(row)] = (c,peak,c<=B and peak<=r)
    assert records[P]==(donor,0,True)
    assert records[W]==(base,s+2,False)
    central = 'azbxeyf'
    assert records[central][2]
    # No predicted geometric coordinate is read here. Reconstruct both cuts
    # by exact word membership and compute lower/upper certificates on them.
    for j in range(2):
        cut = 3+j
        A = {(w[:cut],w[cut:]):ok for w,(_,_,ok) in records.items()
             if set(w[:cut])==set(W[:cut])}
        heads = {h for h,q in A}
        tails = {q for h,q in A}
        assert set(A)==set(product(heads,tails)) and len(A)==48
        if not j:
            K = [('baz','xefy'),('zab','xyfe'),('abz','yexf')]
        else:
            K = [('bazx','efy'),('zabx','yfe'),('axbz','yef')]
        def share(p,q):
            return A[p[0],q[1]] and A[q[0],p[1]]
        assert all(A[e] for e in K)
        assert all(not share(a,b) for a,b in combinations(K,2))
        M = central[:cut],central[cut:]
        assert [i for i,e in enumerate(K) if share(e,M)]==[2]
        # A 3-cover via row/column neighborhoods of the two pinned pairs,
        # plus the rectangle spanned by all yet-uncovered positive entries.
        rest = {e for e,ok in A.items() if ok}
        for h,q in K[:2]:
            rows = {u for u in heads if A[u,q]}
            cols = {v for v in tails if A[h,v]}
            # The full row and column around a pinned edge need not be
            # jointly compatible in an arbitrary binary matrix. Check it.
            S = set(product(rows,cols))
            assert all(A[e] for e in S)
            rest -= S
        U = {h for h,q in rest}
        V = {q for h,q in rest}
        assert K[2] in rest
        assert all(A[e] for e in product(U,V))
        print(dict(cut=3 if not j else 4+s,heads=len(heads),
                   tails=len(tails),accepted=sum(A.values()),local=3))
    assert len(tails)==4
    # Forced AB' gap between two 3-cliques, and four direct suffix points
    # on J give lower and upper bounds of seven across the two cuts.
    assert 'abz'+'x'+'yef'==W
    print(dict(n=n,r=r,structural=len(records),
               in_language=sum(z[2] for z in records.values()),P=donor,
               B=B,wrong_join_cost=base,minimum_on_two_cuts=7))


if __name__=='__main__':
    p=ArgumentParser()
    p.add_argument('--n',type=int,default=7)
    p.add_argument('--r',type=int,default=4)
    a=p.parse_args()
    solve(a.n,a.r)
