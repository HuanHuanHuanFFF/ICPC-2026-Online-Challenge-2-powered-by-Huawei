"""Sufficient universally native-B-and-true-score-safe ordering of external labels.
All S,R,Q are integers in original milliunits. Does not assume adjacent swap distance.
"""
from itertools import accumulate

class SafeSwap:
    def __init__(self,S,O,p,qfixed,L0,B,Qm,Sm,Rm):
        self.s=S;self.n=S.n;self.o=O;self.p=p;self.q=qfixed;self.L0=L0;self.B=B;self.Q=Qm;self.S=Sm;self.R=Rm
        if not S.valid or B<=0:raise ValueError("need valid projected geometry and positive budget")
        n=S.n
        if any(len(a)!=n for a in (O,p,qfixed,Sm,Rm)) or any(len(row)!=n for row in list(Sm)+list(Rm)):raise ValueError("shape")
        self.floor=Qm+sum(Sm[u][v] for w in S.B for u,v in zip(w,w[1:]))
        self.ext=set(S.Ext)
        edges=set(S.arcs)|set(zip(S.marked,S.marked[1:]))
        edges.update((u,v) for u in range(n) for v in range(n) if u!=v and S.R[u]<=S.L[v])
        G=[[] for _ in range(n)];deg=[0]*n
        for u,v in edges:G[u].append(v);deg[v]+=1
        topo=[u for u in range(n) if not deg[u]]
        for u in topo:
            for v in G[u]:
                deg[v]-=1
                if not deg[v]:topo.append(v)
        if len(topo)!=n:raise AssertionError("forced order cycle")
        self.succ=su=[0]*n;self.pred=pr=[0]*n
        for u in reversed(topo):
            for v in G[u]:su[u]|=1<<v|su[v]
        for u in topo:
            for v in G[u]:pr[v]|=1<<u|pr[u]
    def certify(self,u,v):
        if u==v or u not in self.ext or v not in self.ext:raise ValueError("only distinct exterior labels")
        s=self.s;n=self.n
        if self.succ[u]>>v&1:return {"geometry":True,"fee":True,"score":True,"forced":True}
        if self.succ[v]>>u&1:return {"geometry":False,"fee":False,"score":False,"forced_opposite":True}
        geo=s.L[u]<=s.L[v] and s.R[u]<=s.R[v] and self.pred[u]&~self.pred[v]==0 and self.succ[v]&~self.succ[u]==0
        if not geo:return {"geometry":False,"fee":False,"score":False}
        O=self.o;p=self.p;k0=O[v]*p[u]-O[u]*p[v]
        pool=[i for i in range(n) if i!=u and i!=v and not(self.pred[v]>>i&1 or self.succ[u]>>i&1)
                    and s.R[i]>s.L[v] and s.L[i]<s.R[u]] if s.R[u]>s.L[v]+1 else []
        cap=max(0,min(len(pool),s.R[u]-s.L[v]-1));cost={0:k0}
        ks=sorted((O[v]-O[u])*p[i]+(p[u]-p[v])*O[i] for i in pool)
        if cap>=1:cost[1]=k0+ks[0]
        if cap>=2:cost[2]=k0+min(list(accumulate(ks[:cap]))[1:])
        if min(cost.values())<0:return {"geometry":True,"fee":False,"score":False,"cost_gain_lower":cost}
        others=[i for i in range(n) if i!=u and i!=v]
        def bounds(f):
            # Outer predecessors and successors may be absent at endpoints (zero contribution).
            outer=max([0]+[f(i,v)-f(i,u) for i in others])+max([0]+[f(u,i)-f(v,i) for i in others])
            z={0:outer+f(v,u)-f(u,v)}
            if cap>=1:z[1]=outer+max(f(v,i)-f(u,i)+f(i,u)-f(i,v) for i in pool)
            if cap>=2:z[2]=outer+max(f(v,i)-f(u,i) for i in pool)+max(f(i,u)-f(i,v) for i in pool)
            return z
        if self.floor:
            H=self.floor
            # Combined old-minus-new directed arc value; risk enters with a minus sign.
            worst=[bounds(lambda i,j,t=t:t*self.S[i][j]-H*self.R[i][j]) for t in (0,500000)]
            gaps={z:500000*H*dc-self.B*max(w[z] for w in worst) for z,dc in cost.items()}
            score=all(x>=0 for x in gaps.values())
        else:
            gl=bounds(lambda i,j:self.S[i][j]);rl=bounds(lambda i,j:-self.R[i][j])
            gaps={z:500000*dc-self.B*rl[z] for z,dc in cost.items()}
            score=all(gl[z]<=0 and gaps[z]>=0 for z in cost)
        return dict(geometry=True,fee=True,score=score,cost_gain_lower=cost,score_certificate_margin=gaps)
