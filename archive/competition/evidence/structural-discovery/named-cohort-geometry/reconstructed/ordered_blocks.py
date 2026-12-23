"""Projection of labelled, ordered disjoint contiguous blocks in a native unit DAG/window instance.
0-based positions. No third-party dependencies. All feasible block start vectors are a closure system.
"""
from collections import deque
from heapq import heappush, heappop
from bisect import bisect_right

class MinTree:
    def __init__(self,arr):
        self.n=len(arr);n=self.n;self.m=[0]*(4*n);self.lazy=[0]*(4*n)
        def init(v,l,r):
            if r-l==1:self.m[v]=arr[l];return
            mid=(l+r)//2;init(v*2,l,mid);init(v*2+1,mid,r);self.m[v]=min(self.m[v*2],self.m[v*2+1])
        init(1,0,n)
    def inc_suffix(self,a):
        def at(v,l,r):
            if r<=a:return
            if a<=l:self.m[v]+=1;self.lazy[v]+=1;return
            mid=(l+r)//2;at(v*2,l,mid);at(v*2+1,mid,r);self.m[v]=self.lazy[v]+min(self.m[v*2],self.m[v*2+1])
        at(1,0,self.n)
    def right_below(self,lim):
        if self.m[1]>=lim:return -1
        v,l,r=1,0,self.n
        while r-l>1:
            lim-=self.lazy[v];mid=(l+r)//2
            if self.m[2*v+1]<lim:v,l=2*v+1,mid
            else:v,r=2*v,mid
        return l

def reachable(G,s):
    seen={s};queue=deque([s])
    while queue:
        for v in G[queue.popleft()]:
            if v not in seen:seen.add(v);queue.append(v)
    return seen

def integer_cut(n,edges,S=0,T=1):
    G=[[] for _ in range(n)]
    def add(u,v,c):
        if c<=0 or u==v:return
        a=[v,c,None];b=[u,0,a];a[2]=b;G[u].append(a);G[v].append(b)
    for u,v,c in edges:add(u,v,c)
    flow=0
    while True:
        d=[-1]*n;d[S]=0;Q=deque([S])
        while Q:
            u=Q.popleft()
            for v,c,_ in G[u]:
                if c and d[v]<0:d[v]=d[u]+1;Q.append(v)
        if d[T]<0:return flow,{i for i,x in enumerate(d) if x>=0}
        ptr=[0]*n
        while True:
            path=[];vertices=[S]
            while vertices and vertices[-1]!=T:
                u=vertices[-1]
                while ptr[u]<len(G[u]) and not (G[u][ptr[u]][1] and d[G[u][ptr[u]][0]]==d[u]+1):ptr[u]+=1
                if ptr[u]==len(G[u]):
                    vertices.pop()
                    if path:path.pop();ptr[vertices[-1]]+=1
                else:
                    e=G[u][ptr[u]];path.append(e);vertices.append(e[0])
            if not vertices:break
            f=min(e[1] for e in path);flow+=f
            for e in path:e[1]-=f;e[2][1]+=f

class OrderedBlocks:
    # nodes TRUE=0 and FALSE=1 pin the feasible closed sets.
    def __init__(self,windows,arcs,blocks):
        self.w=tuple(windows);self.arcs=tuple(arcs);self.B=tuple(tuple(b) for b in blocks)
        n=self.n=len(windows);g=self.g=len(self.B);M=self.marked=tuple(z for b in self.B for z in b);K=len(M)
        if any(not b for b in self.B) or any(z<0 or z>=n for z in M) or len(set(M))!=K:raise ValueError("invalid marked blocks")
        if any(not(0<=l<=r<n) for l,r in self.w) or any(not(0<=u<n and 0<=v<n) for u,v in self.arcs):raise ValueError("invalid native graph")
        c=self.c=n-K;self.T=[0]
        for b in self.B:self.T.append(self.T[-1]+len(b))
        G=self.G=[set() for _ in range(2+c*g)]
        def arc(x,y):
            if x!=1 and y!=0 and x!=y:G[x].add(y)
        self.valid=False
        out=[[] for _ in range(n)];deg=[0]*n
        for i,j in self.arcs:out[i].append(j);deg[j]+=1
        topo=[i for i in range(n) if not deg[i]];L=[l for l,_ in self.w];R=[r for _,r in self.w]
        for u in topo:
            for v in out[u]:
                L[v]=max(L[v],L[u]+1);deg[v]-=1
                if not deg[v]:topo.append(v)
        if len(topo)!=n:arc(0,1);return
        for u in reversed(topo):
            for v in out[u]:R[u]=min(R[u],R[v]-1)
        if any(l>r for l,r in zip(L,R)):arc(0,1);return
        last=[0]*n;first=[K+1]*n;mark=[0]*n
        for j,u in enumerate(M,1):mark[u]=j
        for u in topo:
            if mark[u] and last[u]>=mark[u]:arc(0,1);return
            for v in out[u]:last[v]=max(last[v],last[u],mark[u])
        for u in reversed(topo):
            for v in out[u]:first[u]=min(first[u],first[v],mark[v] or K+1)
        self.Ext=[i for i in range(n) if not mark[i]];self.L=L;self.R=R;self.p=last;self.q=[v-1 for v in first]
        self.toprank={v:i for i,v in enumerate(topo)}
        if any(last[v]>self.q[v] for v in self.Ext):arc(0,1);return
        for i in range(c):
            for b in range(1,g+1):
                arc(self.node(i,b),self.node(i+1,b))
                if b>=2:arc(self.node(i,b),self.node(i,b-1))
        for b,word in enumerate(self.B,1):
            for u in word:
                j=mark[u]-1;lo=max(0,L[u]-j);hi=min(c,R[u]-j)
                if lo>hi:arc(0,1);return
                if lo:arc(self.node(lo-1,b),1)
                if hi<c:arc(0,self.node(hi,b))
        # For each pair of possible tier boundaries, keep only the last bad right
        # external rank per left rank. All earlier right cuts imply that last rank.
        for x in range(g+1):
            Tx=self.T[x]
            E=[c-1 if self.p[v]>Tx else min(c-1,L[v]-Tx-1) for v in self.Ext]
            for y in range(x,g+1):
                Ty=self.T[y];byEnd=[[] for _ in range(c+1)];byStart=[0]*(c+1)
                for v,e in zip(self.Ext,E):
                    z=0 if self.q[v]<Ty else max(0,R[v]-Ty+1)
                    if e>=-1 and z<=c:byEnd[e+1].append(z);byStart[z]+=1
                cumul=0;f=[]
                for j,z in enumerate(byStart):cumul+=z;f.append(j-cumul)
                tree=MinTree(f)
                for i in range(-1,c):
                    lastbad=tree.right_below(i+1) # separate offset = -(i+1)
                    if lastbad>i:arc(self.node(lastbad,y),self.node(i,x+1))
                    for z in byEnd[i+1]:tree.inc_suffix(z)
        self.forced=reachable(G,0);self.valid=1 not in self.forced
        if self.valid:
            RG=[[] for _ in G]
            for u,ds in enumerate(G):
                for v in ds:RG[v].append(u)
            self.forbidden=reachable(RG,1)
    def node(self,i,b):
        if b<=0:return 0
        if b>self.g:return 1
        if i<0:return 1
        if i>=self.c:return 0
        return 2+i*self.g+b-1
    def _ranks(self,starts):
        if len(starts)!=self.g:return None
        X=[s-self.T[b] for b,s in enumerate(starts)]
        return X if all(0<=x<=self.c for x in X) and all(a<=b for a,b in zip(X,X[1:])) else None
    def accepts(self,starts):
        if not self.valid:return False
        X=self._ranks(starts)
        if X is None:return False
        vals=[True,False]+[x<=i for i in range(self.c) for x in X]
        return all(not vals[u] or all(vals[v] for v in ds) for u,ds in enumerate(self.G))
    def from_closed(self,yes):
        return tuple(self.T[b-1]+next((i for i in range(self.c) if self.node(i,b) in yes),self.c) for b in range(1,self.g+1))
    def extrema(self):
        if not self.valid:return None
        return self.from_closed(set(range(len(self.G)))-self.forbidden),self.from_closed(self.forced)
    def maximize(self,U):
        """U[b][x] integer reward when x exterior jobs precede block b; returns (max, physical_starts)."""
        if not self.valid:return None
        if len(U)!=self.g or any(len(v)!=self.c+1 for v in U):raise ValueError("unary table dimensions")
        weights={self.node(i,b+1):U[b][i]-U[b][i+1] for b in range(self.g) for i in range(self.c)}
        M=1+sum(abs(x) for x in weights.values());edges=[(u,v,M) for u,ds in enumerate(self.G) for v in ds]
        for u,value in weights.items():
            if value>0:edges.append((0,u,value))
            elif value<0:edges.append((u,1,-value))
        f,S=integer_cut(len(self.G),edges)
        return sum(v[-1] for v in U)+sum(max(x,0) for x in weights.values())-f,self.from_closed(S)
    def witness(self,starts):
        """Direct native clipped EDF, separate from the closure membership computation."""
        if not self.valid:return None
        X=self._ranks(starts)
        if X is None:return None
        word=[None]*self.n;seatmark=[None]
        for s,b in zip(starts,self.B):
            for i,u in enumerate(b):
                z=s+i
                if not self.L[u]<=z<=self.R[u]:return None
                word[z]=u;seatmark.append(z)
        at=[[] for _ in range(self.n)]
        for u in self.Ext:
            l=self.L[u];r=self.R[u]
            if self.p[u]:l=max(l,seatmark[self.p[u]]+1)
            if self.q[u]<len(seatmark)-1:r=min(r,seatmark[self.q[u]+1]-1)
            if l>r:return None
            at[l].append((r,self.toprank[u],u))
        queue=[]
        for t,u in enumerate(word):
            for e in at[t]:heappush(queue,e)
            if queue and queue[0][0]<t:return None
            if u is None:
                if not queue:return None
                word[t]=heappop(queue)[2]
        return tuple(word) if not queue else None
