"""Original all-pairs fee lower certificate for a fixed set of ordered labelled motifs.
Optionally includes nonnegative prices for violations of true nested before-block identity sets.
"""
from ordered_blocks import OrderedBlocks

def strongly_connected(G):
    n=len(G);RG=[[] for _ in G]
    for u,vs in enumerate(G):
        for v in vs:RG[v].append(u)
    seen=set();order=[]
    for x in range(n):
        if x in seen:continue
        seen.add(x);stack=[(x,iter(G[x]))]
        while stack:
            u,it=stack[-1]
            for v in it:
                if v not in seen:seen.add(v);stack.append((v,iter(G[v])));break
            else:order.append(u);stack.pop()
    lab=[-1]*n
    for u in reversed(order):
        if lab[u]>=0:continue
        Q=[u];lab[u]=u
        while Q:
            v=Q.pop()
            for z in RG[v]:
                if lab[z]<0:lab[z]=u;Q.append(z)
    return lab

def possible_ranks(S):
    if not S.valid:return None
    comp=strongly_connected(S.G)
    return [tuple(i for i in range(S.c+1)
                  if (v:=S.node(i-1,b)) not in S.forced and
                     (u:=S.node(i,b)) not in S.forbidden and comp[u]!=comp[v])
            for b in range(1,S.g+1)]

def raw_full(word,O,p,fixed,L0):
    pref=L0;ans=0
    for i in word:
        ans+=pref*p[i]+O[i]*fixed[i];pref+=O[i]
    return ans

class FeeGate:
    def __init__(self,S,O,p,fixed,L0):
        if not S.valid:raise ValueError("empty projected geometry")
        n=S.n
        if not(len(O)==len(p)==len(fixed)==n):raise ValueError("fee dimensions")
        self.S=S;self.O=tuple(O);self.p=tuple(p);self.fixed=tuple(fixed);self.L0=L0;self.dom=possible_ranks(S)
        # Augment native order with ordered marks, compute transitive forced pairs.
        G=[set() for _ in range(n)];ind=[0]*n
        for u,v in list(S.arcs)+list(zip(S.marked,S.marked[1:])):
            if v not in G[u]:G[u].add(v);ind[v]+=1
        topo=[i for i in range(n) if not ind[i]]
        for u in topo:
            for v in G[u]:
                ind[v]-=1
                if not ind[v]:topo.append(v)
        assert len(topo)==n
        reach=[0]*n
        for u in reversed(topo):
            for v in G[u]:reach[u]|=(1<<v)|reach[v]
        base=L0*sum(p)+sum(o*q for o,q in zip(O,fixed));so=0
        for v in S.marked:base+=so*p[v];so+=O[v]
        self.known_ext=True
        for z,u in enumerate(S.Ext):
            for v in S.Ext[z+1:]:
                uv=O[u]*p[v];vu=O[v]*p[u]
                if reach[u]>>v&1 or S.R[u]<=S.L[v]:base+=uv
                elif reach[v]>>u&1 or S.R[v]<=S.L[u]:base+=vu
                else:base+=min(uv,vu);self.known_ext&=uv==vu
        self.base=base
    def solve(self,alpha=None):
        S=self.S;O=self.O;p=self.p;g=S.g;c=S.c;ext=S.Ext
        if alpha is None:alpha=[[0]*max(0,g-1) for _ in ext]
        if len(alpha)!=c or any(len(row)!=max(g-1,0) or any(v<0 for v in row) for row in alpha):raise ValueError("nonnegative prices required")
        cost=[];sum_p=sum(p[v] for v in ext);all_exact=self.known_ext and not any(any(row) for row in alpha)
        for b,word in enumerate(S.B):
            T0,T1=S.T[b:b+2];k=len(word);P=sum(p[v] for v in word);Out=sum(O[v] for v in word);col=[0]*(c+1)
            delta=[O[v]*P-Out*p[v]+(alpha[i][b] if b+1<g else 0)-(alpha[i][b-1] if b>0 else 0) for i,v in enumerate(ext)]
            for x in self.dom[b]:
                s=x+T0;before=[];maybe=[]
                for i,v in enumerate(ext):
                    f=S.q[v]<T1 or S.R[v]<s+k
                    a=S.p[v]>T0 or S.L[v]>=s
                    assert not(f and a)
                    if f:before.append(delta[i])
                    elif not a:maybe.append(delta[i])
                take=x-len(before);assert 0<=take<=len(maybe)
                maybe.sort();col[x]=Out*sum_p+sum(before)+sum(maybe[:take])
                if 0<take<len(maybe) and maybe[0]!=maybe[-1]:all_exact=False
            cost.append(col)
        neg,U=S.maximize([[-v for v in col] for col in cost])
        witness=S.witness(U);LB=self.base-neg;actual=raw_full(witness,O,p,self.fixed,self.L0)
        assert LB<=actual
        return {"lower":LB,"individual_minima":self.base+sum(min(col[i] for i in self.dom[b]) for b,col in enumerate(cost)),
                "start_at_relaxation_min":U,"raw_witness_cost":actual,"primal_equals_lower":actual==LB,
                "structural_exact_at_every_arrangement":bool(all_exact)}
