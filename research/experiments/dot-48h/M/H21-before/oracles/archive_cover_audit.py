#!/usr/bin/env python3
"""M T268,272–274. UNRUN; standalone tiny generated examples only.
Python 3.10+, keep asserts. One case: python3 -B archive_cover_audit.py --seed 214
Direct generation of budget words, local rectangle set-cover DP, packing
certificates, and exact word-language comparison. Not a polynomial BRF solver.
"""
from argparse import ArgumentParser
from collections import defaultdict
from functools import lru_cache
from itertools import permutations, product
from random import Random


def le(p,q):
    return p[0]<=q[0] and p[1]<=q[1]


def bits(z):
    while z:
        b = z & -z
        yield b.bit_length()-1
        z ^= b


def cover(rects):
    # Strip the nonminimal rectangles before brute force.
    F = [(a,b) for a,b in rects if not any(
        (u,v)!=(a,b) and le(a,u) and le(v,b) for u,v in rects)]
    assert F
    if len(F)>24:
        raise RuntimeError('intended as tiny oracle; too many minimal rectangles')
    hits = {}
    for x,y in product({a[0] for a,b in F},{a[1] for a,b in F}):
        mask = sum(1<<i for i,(a,b) in enumerate(F) if le(a,(x,y)) and le((x,y),b))
        if mask:
            hits[mask] = min(hits.get(mask,(x,y)),(x,y))
    @lru_cache(None)
    def pick(S):
        if not S:
            return 0,0,()
        bit = S & -S
        return min((h+1,k+p[0],(p,)+Q)
                   for M,p in hits.items() if M & bit
                   for h,k,Q in [pick(S&~M)])
    @lru_cache(None)
    def pack(S):
        if not S:
            return ()
        i = next(bits(S))
        a,b = F[i]
        rest = S ^ (1<<i)
        possible = sum(1<<j for j in bits(rest)
                       if not le(a,F[j][1]) or not le(F[j][0],b))
        return max(pack(rest),(i,)+pack(possible),key=len)
    allset = (1<<len(F))-1
    number,_,pts = pick(allset)
    assert len(pack(allset))==number
    assert all(any(le(a,p) and le(p,b) for p in pts) for a,b in rects)
    return pts


def solve(n,r,seed):
    rng = Random(seed)
    P = [rng.randint(1,5) for _ in range(n)]
    O = [rng.randint(0,7) for _ in range(n)]
    root = tuple(range(n))
    H = [(x,y) for x in root for y in range(x+1,n) if rng.random()<.13]
    win = [(rng.randint(1,x+1) if rng.random()<.25 else 1,
            rng.randint(x+1,n) if rng.random()<.25 else n) for x in root]
    def structural(w):
        return (all(win[x][0]<=i<=win[x][1] for i,x in enumerate(w,1))
                and all(w.index(x)<w.index(y) for x,y in H))
    def layers(w):
        row = [0]
        for x in w:
            row.append(row[-1]|(1<<x))
        return row
    sums = [sum(O[x] for x in bits(S)) for S in range(1<<n)]
    def add(I,x):
        return P[x]*(1+sums[I])+O[x]
    def costs(w,I):
        f = [0]
        for S,x in zip(I,w):
            f.append(f[-1]+add(S,x))
        return f
    words = [w for w in permutations(root) if structural(w)]
    pairs = [(costs(w,layers(w))[-1],w) for w in words]
    B = sorted(pairs)[len(pairs)//2][0]
    ok = [w for c,w in pairs if c<=B]
    donors = rng.sample(ok,min(rng.randint(1,3),len(ok)))
    old = set().union(*(set(layers(w)) for w in donors))
    expected = set()
    F = defaultdict(set)
    E = defaultdict(set)
    for w in ok:
        I = layers(w)
        fees = costs(w,I)
        ages,wait = [0],[0]*(n+1)
        for S in I[1:]:
            ages.append(0 if S in old else ages[-1]+1)
        if max(ages)>r:
            continue
        for t in range(n-1,-1,-1):
            wait[t] = 0 if I[t+1] in old else wait[t+1]+1
        expected.add(w)
        for t,S in enumerate(I):
            row = (ages[t],fees[t])
            col = (r-wait[t],B-fees[-1]+fees[t])
            assert le(row,col)
            F[S].add((row,col))
            if t<n:
                E[S].add((I[t+1],w[t]))
    assert expected
    label = {}
    for S,G in F.items():
        A = {a for a,b in G}
        U = {b for a,b in G}
        assert G=={(a,b) for a in A for b in U if le(a,b)}
        pts = cover(G)
        if S in old:
            # one real threshold per distinct nonempty future class
            rows = {}
            for a in A:
                K = frozenset(b for b in U if le(a,b))
                rows[K] = max(rows.get(K,a),a)
            assert len(rows)==len(pts)
            final = set(rows.values())
        else:
            final = set()
            for p in pts:
                if p[0]==1:
                    p = max(a for a in A if le(a,p))
                elif p[0]==r:
                    p = min(b for b in U if le(p,b))
                final.add(p)
            # For r=1 both endpoints coincide; max history is real.
            assert all(any(le(a,p) and le(p,b) for p in final) for a,b in G)
        assert len(final)==len(pts)
        label[S] = final

    @lru_cache(None)
    def language(I,p):
        if I==(1<<n)-1:
            return {()}
        out = set()
        for J,x in E[I]:
            u = (0 if J in old else p[0]+1, p[1]+add(I,x))
            for q in label[J]:
                if J in old:
                    # Compare only actual current histories in the point's
                    # lower set, not its possibly slack upper fee coordinate.
                    yes = all(a[1]+add(I,x)<=q[1] for a,b in F[I] if le(a,p))
                else:
                    yes = le(u,q)
                if yes:
                    out.update((x,)+s for s in language(J,q))
        return out
    actual = set().union(*(language(0,p) for p in label[0]))
    assert actual==expected,(seed,n,r,expected-actual,actual-expected)
    print(dict(n=n,r=r,seed=seed,structural=len(words),legal=len(ok),
               budget=B,domain=len(expected),cuts=len(F),
               states=sum(map(len,label.values())),old=len(old)))


if __name__=='__main__':
    p = ArgumentParser()
    p.add_argument('--seed',type=int,default=214)
    p.add_argument('--n',type=int,choices=range(2,7),default=5)
    p.add_argument('--r',type=int,choices=(1,2,3),default=3)
    a = p.parse_args()
    solve(a.n,a.r,a.seed)
