#!/usr/bin/env python3
"""M / T254–265 synthetic structural oracle, UNRUN. Python 3.10+, keep asserts.
python3 -B archive_audit.py --n 6 --seed 264 --r 2 --donors 3
python3 -B archive_audit.py --n 6 --parity
No official instance, files, network, fee budget, random timing or performance claims.
"""
from argparse import ArgumentParser
from collections import defaultdict
from functools import lru_cache
from itertools import permutations
from random import Random


def bits(m):
    while m:
        b = m & -m
        yield b
        m ^= b


def trace(w):
    a = [0]
    for i in w:
        a.append(a[-1]|(1<<i))
    return tuple(a)


def run(a, old):
    m = t = 0
    for x in a:
        t = 0 if x in old else t+1
        m = max(m,t)
    return m


def local(path,old,ell,up):
    q = [i for i,x in enumerate(path) if x in old]
    if not q:
        return up[path[-1]]-ell[path[0]]-1
    ranks = [ell[path[0]]]+[path[i].bit_count() for i in q]+[up[path[-1]]]
    return max([0]+[b-a-1 for a,b in zip(ranks,ranks[1:])])


def small_side(keys):
    # Simple audit implementation of the smaller-side bit rule, no
    # time-complexity assertion about these Python list copies.
    stack = [sorted(keys)]
    while stack:
        L = stack.pop()
        if len(L)<=1:
            continue
        bit = 1 << ((L[0]^L[-1]).bit_length()-1)
        left = [x for x in L if not x&bit]
        right = [x for x in L if x&bit]
        assert left and right
        stack.extend((left,right))
        yield bit,(left if len(left)<=len(right) else right)


def pairs(L,U):
    for bit,side in small_side(set(L)|set(U)):
        for key in side:
            lo,hi = key & ~bit,key | bit
            if lo in L and hi in U:
                yield lo,hi


def aggregate(lower, upper, d, allbits):
    res = {s:allbits for s in upper}
    if not lower or not upper:
        return res
    if not d:
        return {s:lower.get(s,allbits) for s in upper}
    if d==1:
        for x,y in pairs(lower,upper):
            res[y] &= lower[x]
        return res
    lower2 = {}
    upper2 = defaultdict(list)
    for bit,side in small_side(set(lower)|set(upper)):
        for key in side:
            if key in lower and not key&bit:
                k = key|bit
                lower2[k] = lower2.get(k,allbits) & lower[key]
            elif key in upper and key&bit:
                upper2[key^bit].append(key)
    for key,val in aggregate(lower2,upper,d-1,allbits).items():
        res[key] &= val
    for key,val in aggregate(lower,set(upper2),d-1,allbits).items():
        for s in upper2[key]:
            res[s] &= val
    return res


def live(n,H,L,R,old,r):
    allbits = (1<<n)-1
    l,u = list(L),list(R)
    for i,j in sorted(H):
        l[j] = max(l[j],l[i])
    for i,j in sorted(H,reverse=True):
        u[i] = min(u[i],u[j])
    succ = [sum(1<<y for x,y in H if x==j) for j in range(n)]
    predecessors = set()
    near = {allbits:n}
    for t in range(n,0,-1):
        layer = {s for s in near if s.bit_count()==t}
        masks = {s:allbits for s in layer}
        for d in range(1,min(r+1,t)+1):
            lower = {z:z for z in old if z.bit_count()==t-d}
            combined = aggregate(lower,layer,d,allbits)
            for s in layer:
                brute = allbits
                for z in lower:
                    if not z&~s:
                        brute &= z
                assert combined[s]==brute
                if t-d >= near[s]-r-1:
                    masks[s] &= combined[s]
        for s in layer:
            members = [b.bit_length()-1 for b in bits(s)]
            lasttight = max(p for p in range(t)
                            if sum(l[i]<=p for i in members)==p)
            assert near[s]==min(z.bit_count() for z in old if not s&~z)
            for i in members:
                if (s & succ[i] or u[i]<t or l[i]<=lasttight
                        or masks[s]>>i&1):
                    continue
                v = s ^ (1<<i)
                k = t-1 if v in old else near[s]
                near[v] = min(near.get(v,n),k)
                predecessors.add((v,s))
    return set(near),predecessors


def half_graph(old,states,edges,r,n):
    a = (r+1)//2
    # Positive depth forward, negative waiting depth backward.
    N = {(s,0) for s in old}
    E = set()
    for s,t in edges:
        if s in old and t in old:
            E.add(((s,0),(t,0)))
    for d in range(a):
        for s,t in edges:
            if (s,d) in N and t not in old:
                E.add(((s,d),(t,d+1)))
                N.add((t,d+1))
            if (t,-d) in N and s not in old:
                E.add(((s,-d-1),(t,-d)))
                N.add((s,-d-1))
    for d in range(1,a+1):
        E.update(((s,d),(s,-d)) for s in states if (s,d) in N and (s,-d) in N)
        if 2*d+1<=r+1:
            E.update(((s,d),(t,-d)) for s,t in edges if (s,d) in N and (t,-d) in N)
    out = defaultdict(set)
    for s,t in E:
        out[s].add(t)
    terminal = ((1<<n)-1,0)
    @lru_cache(None)
    def seq(src):
        if src==terminal:
            return [()]
        ans = []
        for dst in out[src]:
            d = src[0]^dst[0]
            assert d == 0 or d.bit_count()==1
            add = () if d==0 else (d.bit_length()-1,)
            ans.extend(add+w for w in seq(dst))
        return ans
    words = seq((0,0))
    assert len(words)==len(set(words))
    return set(words),len(N),len(E)


def clock_count(words,old,r):
    by = defaultdict(lambda:defaultdict(set))
    A = defaultdict(set)
    B = defaultdict(set)
    for w in words:
        p = trace(w)
        for t,s in enumerate(p):
            by[s][w[:t]].add(w[t:])
            a = 0
            for k in reversed(p[:t+1]):
                if k in old:
                    break
                a += 1
            b = 0
            for k in p[t+1:]:
                if k in old:
                    break
                b += 1
            A[s].add(a)
            B[s].add(b)
    count = 0
    for s,rows in by.items():
        res = {frozenset(T) for T in rows.values()}
        stairs = {frozenset(b for b in B[s] if b+a<=r) for a in A[s]}
        assert len(stairs)==len(res)
        assert all(X<=Y or Y<=X for X in res for Y in res)
        count += len(res)
    return count


def tiny(n,seed,r,k):
    rng = Random(seed)
    L = [rng.randint(1,i+1) if rng.random()<.5 else 1 for i in range(n)]
    R = [rng.randint(i+1,n) if rng.random()<.5 else n for i in range(n)]
    H = [(i,j) for i in range(n) for j in range(i+1,n) if rng.random()<.16]
    def valid(w):
        return all(L[x]<=i<=R[x] for i,x in enumerate(w,1)) and all(
            w.index(x)<w.index(y) for x,y in H)
    words = [w for w in permutations(range(n)) if valid(w)]
    chosen = rng.sample(words,min(k,len(words)))
    old = set(s for w in chosen for s in trace(w))
    best = {}
    good = set()
    for w in words:
        p = trace(w)
        g = run(p,old)
        if g<=r:
            good.add(w)
        for i in range(n+1):
            for j in range(i+1,n+2):
                part = p[i:j]
                best[part] = min(g,best.get(part,n))
    allstates = {k[0] for k in best}
    ell = {s:max(z.bit_count() for z in old if not z&~s) for s in allstates}
    up = {s:min(z.bit_count() for z in old if not s&~z) for s in allstates}
    assert all(local(k,old,ell,up)==v for k,v in best.items())
    S,E = live(n,H,L,R,old,r)
    assert S=={k[0] for k,v in best.items() if len(k)==1 and v<=r}
    assert E=={k for k,v in best.items() if len(k)==2 and v<=r}
    allpairs = list(pairs(S,S))
    assert len(allpairs)==len(set(allpairs))
    assert set(allpairs)=={(x,y) for x in S for y in S
                           if not x&~y and (x^y).bit_count()==1}
    actual,pts,arcs = half_graph(old,S,E,r,n)
    assert actual==good
    c = clock_count(good,old,r)
    print(dict(n=n,seed=seed,r=r,donors=chosen,windows=list(zip(L,R)),H=H,
               structural=len(words),old=len(old),domain=len(good),
               live=len(S),live_edges=len(E),segments=len(best),
               half_pts=pts,half_edges=arcs,min_states=c))


def parity(n):
    old = {(1<<i)-1 for i in range(n+1)}
    ell = {s:min([i for i in range(n) if not s>>i&1]+[n])
           for s in range(1<<n)}
    up = {s:s.bit_length() for s in range(1<<n)}
    high = defaultdict(int)
    for w in permutations(range(n)):
        p = trace(w)
        g = run(p,old)
        for h in range(1,n):
            need = max(local(p[i:i+h],old,ell,up) for i in range(n+2-h))
            for r in range(need,n):
                high[h,r] = max(high[h,r],g)
    for (p,r),v in sorted(high.items()):
        bound = (r if r<p else 2*p-1 if r==p else
                 3*p if p%2==1 and r==p+1 else n-1)
        assert v<=bound, (p,r,v,bound)
        if bound<n and (r<=p or r==p+1 and p%2==1):
            assert v==bound
    print(dict(n=n,worst=dict(high)))


if __name__=='__main__':
    p = ArgumentParser()
    p.add_argument('--n',type=int,choices=range(2,8),default=6)
    p.add_argument('--seed',type=int,default=264)
    p.add_argument('--r',type=int,choices=range(8),default=2)
    p.add_argument('--donors',type=int,choices=range(1,30),default=3)
    p.add_argument('--parity',action='store_true')
    a = p.parse_args()
    if a.parity:
        parity(a.n)
    else:
        tiny(a.n,a.seed,a.r,a.donors)
