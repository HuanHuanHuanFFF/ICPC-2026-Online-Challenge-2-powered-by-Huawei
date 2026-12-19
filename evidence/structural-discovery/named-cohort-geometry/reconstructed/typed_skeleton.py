"""Typed exterior-rank skeleton with arbitrary native dates and DAG, 0-based.
Exact union of implicational clock geometries. Cross-type residual arcs are
split into minimal rank-separation rectangles, never silently dropped.
"""
from bisect import bisect_left,bisect_right
from collections import defaultdict
from copy import copy
from heapq import heappush,heappop
from ordered_blocks import OrderedBlocks,MinTree,reachable
from projected_fee import raw_full

def separators(U,V):
    """Maximal separated rectangles for rank_u<rank_v, on disjoint ordered domains."""
    U,V=tuple(U),tuple(V);xs=sorted([(x,0) for x in U]+[(x,1) for x in V])
    return [(x,y) for (x,s),(y,t) in zip(xs,xs[1:]) if s==0 and t==1]

def certify_graph(S):
    S.forced=reachable(S.G,0);S.valid=1 not in S.forced
    if S.valid:
        back=[[] for _ in S.G]
        for u,ds in enumerate(S.G):
            for v in ds:back[v].append(u)
        S.forbidden=reachable(back,1)

class TypedGeometry:
    def __init__(self,w,edges,words,types,sequence,bounds=None,max_nodes=30000):
        self.base=S=OrderedBlocks(w,edges,words);self.leaves=[];self.branch_nodes=0;self.invalid_rank=0
        self.typ=types=dict(types);self.seq=tuple(sequence);self.initial_residual=None;self.max_nodes=max_nodes
        if not S.valid:return
        E=set(S.Ext);n=S.n;c=S.c;K=n-c
        if set(types)!=E or len(sequence)!=c:raise ValueError("exterior label set or rank signature length")
        self.sites=defaultdict(list);self.rows=defaultdict(list)
        for i,t in enumerate(self.seq):self.sites[t].append(i)
        for v in S.Ext:self.rows[types[v]].append(v)
        if set(self.sites)!=set(self.rows) or any(len(I)!=len(self.rows[t]) for t,I in self.sites.items()):return
        self.arcs=[(u,v) for u,v in S.arcs if u in E and v in E]
        self.out={v:[] for v in E};self.pr={v:[] for v in E}
        for u,v in self.arcs:self.out[u].append(v);self.pr[v].append(u)
        self.top=sorted(E,key=S.toprank.__getitem__)
        lo=[0]*n;hi=[c-1]*n
        for v in E:
            a=bisect_left(S.T,S.p[v]);b=bisect_right(S.T,S.q[v])-1
            if a>b:return
            lo[v]=max(0,S.L[v]-S.T[b]);hi[v]=min(c-1,S.R[v]-S.T[a])
        for u,(a,b) in (bounds or {}).items():
            if u not in E:raise ValueError("rank bounds only for exterior labels")
            lo[u]=max(lo[u],a);hi[u]=min(hi[u],b)
        self._branch(lo,hi,True)
    def _branch(self,lo,hi,initial):
        self.branch_nodes+=1
        if self.branch_nodes>self.max_nodes:raise RuntimeError("exact typed rank-branch budget exceeded")
        S=self.base;types=self.typ;sites=self.sites
        for u in self.top:
            I=sites[types[u]];j=bisect_left(I,lo[u])
            if j==len(I) or I[j]>hi[u]:self.invalid_rank+=1;return
            lo[u]=I[j]
            for v in self.out[u]:lo[v]=max(lo[v],lo[u]+1)
        for u in reversed(self.top):
            I=sites[types[u]];j=bisect_right(I,hi[u])-1
            if j<0 or I[j]<lo[u]:self.invalid_rank+=1;return
            hi[u]=I[j]
            for v in self.pr[u]:hi[v]=min(hi[v],hi[u]-1)
        pending=[];best=None
        for u,v in self.arcs:
            if types[u]==types[v] or hi[u]<lo[v] or S.R[u]<=S.L[v] or S.q[u]<S.p[v]:continue
            pending.append((u,v));iu=sites[types[u]];iv=sites[types[v]]
            cuts=separators(iu[bisect_left(iu,lo[u]):bisect_right(iu,hi[u])],iv[bisect_left(iv,lo[v]):bisect_right(iv,hi[v])])
            key=(len(cuts),u,v)
            if best is None or key<best[0]:best=(key,cuts)
        if initial:self.initial_residual=tuple(pending)
        if best is None:
            Q=self._leaf(lo,hi)
            if Q.valid:self.leaves.append((Q,tuple(lo),tuple(hi)))
            return
        (_,u,v),cuts=best
        for a,b in cuts:
            l=lo[:];h=hi[:];l[v]=max(l[v],b);h[u]=min(h[u],a);self._branch(l,h,False)
    def _leaf(self,lo,hi):
        S=copy(self.base);S.G=[set(xs) for xs in S.G];g=S.g;c=S.c
        def arc(u,v):
            if u!=1 and v!=0 and u!=v:S.G[u].add(v)
        for typ,U in self.rows.items():
            I=self.sites[typ];d=len(I);J=[-1]+I+[c]
            for x in range(g+1):
                Tx=S.T[x]
                early=[d-1 if Tx<S.p[v] else bisect_left(I,max(lo[v],S.L[v]-Tx))-1 for v in U]
                for y in range(x,g+1):
                    Ty=S.T[y];ending=[[] for _ in range(d+1)];starts=[0]*(d+1)
                    for e,v in zip(early,U):
                        z=0 if Ty>S.q[v] else bisect_right(I,min(hi[v],S.R[v]-Ty))
                        ending[e+1].append(z);starts[z]+=1
                    cumul=0;F=[]
                    for j,count in enumerate(starts):cumul+=count;F.append(j-cumul)
                    tree=MinTree(F)
                    for a in range(-1,d):
                        j=tree.right_below(a+1)
                        if j>a:arc(S.node(J[j+1],y),S.node(J[a+1],x+1))
                        for z in ending[a+1]:tree.inc_suffix(z)
        certify_graph(S);return S
    def accepts(self,starts):
        return any(S.accepts(starts) for S,_,_ in self.leaves)
    def witness_on(self,starts,leaf):
        S,lo,hi=leaf;X=S._ranks(starts)
        if X is None or not S.accepts(starts):return None
        word=[None]*S.n
        for s,b in zip(starts,S.B):word[s:s+len(b)]=b
        phys=[i for i,v in enumerate(word) if v is None];H=[t-i for i,t in enumerate(phys)]
        for typ,U in self.rows.items():
            I=self.sites[typ];d=len(I);at=[[] for _ in range(d)]
            for v in U:
                a=max(lo[v],bisect_left(H,S.p[v]),bisect_left(phys,S.L[v]))
                b=min(hi[v],bisect_right(H,S.q[v])-1,bisect_right(phys,S.R[v])-1)
                i=bisect_left(I,a);j=bisect_right(I,b)-1
                if i>j:return None
                at[i].append((j,S.toprank[v],v))
            q=[]
            for j,k in enumerate(I):
                for e in at[j]:heappush(q,e)
                if not q or q[0][0]<j:return None
                word[phys[k]]=heappop(q)[2]
        pos={v:i for i,v in enumerate(word)}
        if len(pos)!=S.n or any(not l<=pos[v]<=r for v,(l,r) in enumerate(S.w)) or any(pos[u]>=pos[v] for u,v in S.arcs):
            raise AssertionError("classwise EDF failed the original graph")
        return tuple(word)
    def witness(self,starts):
        for leaf in self.leaves:
            if leaf[0].accepts(starts):
                pi=self.witness_on(starts,leaf);assert pi is not None;return pi
        return None
    def exact_invoice(self,O,p,q,L0):
        if not self.leaves:return None
        S=self.base;c=S.c;tp={}
        for t,U in self.rows.items():
            kinds={(O[v],p[v]) for v in U}
            if len(kinds)!=1:raise ValueError("fee varies within a type: use a bounded approximation, not an exact invoice")
            tp[t]=next(iter(kinds))
        os=[0];ps=[0];ext=0
        for t in self.seq:
            ov,pv=tp[t];ext+=os[-1]*pv;os.append(os[-1]+ov);ps.append(ps[-1]+pv)
        base=L0*sum(p)+sum(a*b for a,b in zip(O,q))+ext
        acc=0
        for b in S.B:
            for v in b:base+=acc*p[v];acc+=O[v]
        U=[]
        for b in S.B:
            po=sum(p[v] for v in b);oo=sum(O[v] for v in b)
            U.append([-po*os[x]-oo*(ps[-1]-ps[x]) for x in range(c+1)])
        res=None
        for leaf in self.leaves:
            score,starts=leaf[0].maximize(U)
            if res is None or base-score<res[0]:res=(base-score,starts,leaf)
        cost,starts,leaf=res;pi=self.witness_on(starts,leaf);assert raw_full(pi,O,p,q,L0)==cost
        return dict(cost=cost,starts=starts,word=pi)
