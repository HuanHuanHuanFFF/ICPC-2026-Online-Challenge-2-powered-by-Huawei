#!/usr/bin/env python3
"""Independent tests of cut/deletion identities, slack equality, and U=1 examples.
Standard library only. The small audit counts naturally labelled orders, not isomorphism classes.
"""
from collections import Counter
from itertools import combinations
from math import isqrt


def natural(n):
    """All partial orders whose strict relation uses increasing labels."""
    if not n:
        yield ()
        return
    for pred in natural(n - 1):
        for below in range(1 << (n - 1)):
            if all(not ((below >> x) & 1) or (pred[x] & ~below) == 0 for x in range(n - 1)):
                yield pred + (below,)


def covers(pred):
    edges = set()
    for v, below in enumerate(pred):
        for x in range(v):
            if (below >> x) & 1 and not any(((below >> y) & (pred[y] >> x) & 1)
                                           for y in range(x + 1, v)):
                edges.add((x, v))
    return edges


class Diagram:
    """Enumerate actual path tuples, then obtain multiplicities by deduplicating prefixes/suffixes."""
    def __init__(self, n, edges):
        self.n, self.edges = n, frozenset(edges)
        children = {x: [] for x in range(n)}
        parents = {x: [] for x in range(n)}
        for x,y in self.edges:
            children[x].append(y)
            parents[y].append(x)
        self.children, self.parents = children, parents
        self.minima = {x for x in children if not parents[x]}
        self.maxima = {x for x in children if not children[x]}
        self.chains = set()
        def dfs(path):
            x = path[-1]
            if not children[x]:
                self.chains.add(path)
            for y in children[x]:
                dfs((*path, y))
        for x in self.minima:
            dfs((x,))
        self.prefix, self.suffix = [set() for _ in range(n)], [set() for _ in range(n)]
        for path in self.chains:
            for i,x in enumerate(path):
                self.prefix[x].add(path[:i+1])
                self.suffix[x].add(path[i:])
        self.d = [len(s) for s in self.prefix]
        self.u = [len(s) for s in self.suffix]
        self.gap = (n + len(self.chains)) - (len(edges) + len(self.minima) + len(self.maxima))

    def audit(self, A):
        assert A
        U = sum(self.d[a] * self.u[a] - 1 for a in A)
        L = sum((self.d[a] - 1) * (self.u[a] - 1) for a in A)
        I = {x for a in A for p in self.prefix[a] for x in p} - set(A)
        J = {x for a in A for p in self.suffix[a] for x in p} - set(A)
        assert not (I & J) and len(A) + len(I) + len(J) == self.n
        B = {(x,y) for x,y in self.edges if x in I and y in J}
        missed = {p for p in self.chains if not A.intersection(p)}
        W = sum(self.d[x] * self.u[y] - 1 for x,y in B)
        assert W == len(missed) - len(B)
        lower_merges = {x for x in (I|A) if len(self.parents[x])>1}
        upper_splits = {x for x in (J|A) if len(self.children[x])>1}
        bl = sum(len(self.parents[x])-1 for x in lower_merges)
        bu = sum(len(self.children[x])-1 for x in upper_splits)
        assert self.gap == U+W-bl-bu
        assert L+W <= self.gap <= U+W
        assert bool(self.gap == U+W) == (not lower_merges and not upper_splits)
        def to_A(x):
            return {p[p.index(x):] for a in A for p in self.prefix[a] if x in p}
        def from_A(x):
            return {p[:p.index(x)+1] for a in A for p in self.suffix[a] if x in p}
        assert bool(self.gap == L+W) == (all(len(to_A(x))==1 for x in lower_merges)
                                           and all(len(from_A(x))==1 for x in upper_splits))
        Q = Diagram(self.n, self.edges - B) if B else self
        assert Q.minima == self.minima and Q.maxima == self.maxima
        assert Q.chains == self.chains - missed and self.gap == Q.gap+W
        assert all(Q.d[a]==self.d[a] and Q.u[a]==self.u[a] for a in A)
        if U == 0:
            assert self.gap == 0
        if U == 1 and self.gap > 0:
            assert self.n >= self.gap + 3 + isqrt(4*self.gap-1)+1
        return self.gap, U


def small(limit=6):
    stats={}
    for n in range(1, limit+1):
        ct=Counter()
        for pred in natural(n):
            ct['orders'] += 1
            P=Diagram(n,covers(pred))
            for mask in range(1, 1<<n):
                A = {x for x in range(n) if (mask>>x)&1}
                if any(pred[a]&mask for a in A):
                    continue
                if any(not any(((pred[a]>>x) | (pred[x]>>a))&1 for a in A)
                       for x in range(n) if x not in A):
                    continue
                P.audit(A)
                ct['antichains']+=1
        stats[n]=dict(ct)
    return stats


def grid(t,k,cells):
    """An x-chain with k private y-chains; no assumption on rectangular occupancy."""
    p,q=0,1
    xs=list(range(2,t+2)); a=t+2
    bs=list(range(a+1,a+k+1))
    cells=sorted(cells)
    ys={ij:i+bs[-1]+1 for i,ij in enumerate(cells)}
    edges={(p,xs[0]),(q,xs[0]),(xs[-1],a),*zip(xs,xs[1:]),*((p,b) for b in bs)}
    for j,b in enumerate(bs):
        chain=[b]+[ys[i,j] for i in range(t) if (i,j) in ys]
        edges.update(zip(chain,chain[1:]))
    edges.update((xs[i],y) for (i,j),y in ys.items())
    return Diagram(2+t+1+k+len(ys),edges), {a,*bs}


if __name__=='__main__':
    for n,counts in small().items():
        print(n,counts)
    ntests=0
    for N in range(1,101):
        _,t,k=min((t + (N+t-1)//t, t, (N+t-1)//t) for t in range(1,N+1))
        cells=list((i,j) for i in range(t) for j in range(k))
        for chosen in (cells[:N],cells[-N:]):
            P,A=grid(t,k,chosen)
            assert P.audit(A) == (N,1)
            assert P.n == N+3+isqrt(4*N-1)+1
            if N==t*k:
                assert {len(p) for p in P.chains} == {t+2}
            ntests+=1
    print(f'Passed all cut and equality identities; {ntests} sharp-size example checks.')
