"""Strict rearrangement/convex-gap bound for ordered real motifs.
Zero outside geometry assumptions for validity. True exactness requires a feasible attaining witness.
"""
from ordered_blocks import integer_cut
from projected_fee import raw_full

def run_form(mask):
    g=len(mask)-1
    def chain(xs):return xs and xs[-1]-xs[0]+1==len(xs)
    inside=[i for i,x in enumerate(mask) if x];outside=[i for i,x in enumerate(mask) if not x]
    if chain(inside):return inside[0],inside[-1]+1,False
    if chain(outside):return outside[0],outside[-1]+1,True
    return None

class TariffCut:
    def __init__(self,gate,ratio_num,ratio_den=1,role_refine=True):
        if ratio_den<=0 or ratio_num<0:raise ValueError("nonnegative rational direction")
        S=self.S=gate.S;self.gate=gate;c=S.c;g=S.g;self.num=ratio_num;self.den=ratio_den;self.refine=role_refine
        O=gate.O;p=gate.p;ext=S.Ext;P=[sum(p[v] for v in b) for b in S.B];BO=[sum(O[v] for v in b) for b in S.B]
        gam=self.gamma=[ratio_num*sum(P)]
        for a,b in zip(P,BO):gam.append(gam[-1]+ratio_den*b-ratio_num*a)
        self.constant=ratio_den*gate.base+max(gam)*sum(p[v] for v in ext)
        eps=[ratio_den*O[v]-ratio_num*p[v] for v in ext];self.unary=[[0]*(c+1) for _ in S.B]
        for b in range(g):
            T0,T1=S.T[b:b+2]
            for x in gate.dom[b]:
                s=x+T0;keep=[];free=[]
                for i,v in enumerate(ext):
                    before=role_refine and (S.q[v]<T1 or S.R[v]<s+len(S.B[b]))
                    after=role_refine and (S.p[v]>T0 or S.L[v]>=s)
                    if before:keep.append(eps[i])
                    elif not after:free.append(eps[i])
                pick=x-len(keep);assert 0<=pick<=len(free)
                self.unary[b][x]=P[b]*(sum(keep)+sum(sorted(free)[:pick]))
        vals=sorted(set(gam));self.segments=[];self.supported=True
        early,late=S.extrema()
        for z,z2 in zip(vals,vals[1:]):
            inside=[x<=z for x in gam];forma=run_form(inside)
            if forma is None:self.supported=False;return
            a,b,wrap=forma;D=z2-z
            weights=[]
            for v in ext:
                if role_refine:
                    eligible=False
                    for t,yes in enumerate(inside):
                        if not yes or not S.p[v]<=S.T[t]<=S.q[v]:continue
                        phys_lo=0 if t==0 else early[t-1]+len(S.B[t-1])
                        phys_hi=S.n-1 if t==g else late[t]-1
                        if max(S.L[v],phys_lo)<=min(S.R[v],phys_hi):eligible=True;break
                    if not eligible:continue
                weights.append(p[v])
            weights.sort(reverse=True);W=[0]
            for i in range(c):W.append(W[-1]+(weights[i] if i<len(weights) else 0))
            f=[-D*W[c-d if wrap else d] for d in range(c+1)]
            self.segments.append((a,b,f))
    def direct(self,starts):
        if not self.supported:raise ValueError("noncircular tariff sublevel")
        S=self.S;X=S._ranks(starts);allX=[0]+X+[S.c]
        return self.constant+sum(uc[x] for uc,x in zip(self.unary,X))+sum(f[allX[b]-allX[a]] for a,b,f in self.segments)
    def solve(self):
        if not self.supported:return None
        S=self.S;c=S.c;g=S.g;U=[x[:] for x in self.unary];constant=self.constant;arcs={}
        def priced(u,v,z):
            if z and u!=1 and v!=0 and u!=v:arcs[u,v]=arcs.get((u,v),0)+z
        def handle_linear(block,value):
            nonlocal constant
            if block==0:return
            if block==g+1:constant+=c*value;return
            U[block-1]=[h+x*value for x,h in enumerate(U[block-1])]
        def bit(i,block):
            if block==0:return 0
            if block==g+1:return 1 if i<c else 0
            return S.node(i,block)
        for a,b,f in self.segments:
            constant+=f[0]
            if not c:continue
            slope=f[1]-f[0];handle_linear(a,-slope);handle_linear(b,slope)
            for k in range(1,c):
                jump=f[k+1]+f[k-1]-2*f[k];assert jump>=0
                if jump:
                    for i in range(c-k):priced(bit(i,a),bit(i+k,b),jump)
        for b,Ucol in enumerate(U,1):
            constant+=Ucol[c]
            for i in range(c):
                d=Ucol[i]-Ucol[i+1]
                if d>=0:priced(S.node(i,b),1,d)
                else:constant+=d;priced(0,S.node(i,b),-d)
        # A feasible cut never pays more than the sum of all finite capacities.
        INF=1+sum(arcs.values());arcs0=[(u,v,cost) for (u,v),cost in arcs.items()]
        graph=arcs0+[(u,v,INF) for u,ds in enumerate(S.G) for v in ds]
        cut,V=integer_cut(len(S.G),graph);starts=S.from_closed(V);bound=constant+cut
        assert self.direct(starts)==bound and S.accepts(starts)
        raw=raw_full(S.witness(starts),self.gate.O,self.gate.p,self.gate.fixed,self.gate.L0)
        assert bound<=self.den*raw
        X=[0]+S._ranks(starts)+[c];ranked=sorted(S.Ext,key=lambda i:-self.gate.p[i]);gaps=[[] for _ in range(g+1)];j=0
        for t in sorted(range(g+1),key=lambda t:self.gamma[t]):
            k=X[t+1]-X[t];gaps[t]=ranked[j:j+k];j+=k
        word=[]
        for t in range(g+1):
            word.extend(gaps[t]);
            if t<g:word.extend(S.B[t])
        pos={v:t for t,v in enumerate(word)}
        ok=all(a<=pos[i]<=b for i,(a,b) in enumerate(S.w)) and all(pos[i]<pos[j] for i,j in S.arcs)
        witness_cost=raw_full(word,self.gate.O,self.gate.p,self.gate.fixed,self.gate.L0) if ok else None
        if ok:assert bound<=self.den*witness_cost
        return dict(min_scaled=bound,denominator=self.den,lower_ceil=(bound+self.den-1)//self.den,starts=starts,
                    finite_cut_arcs=len(arcs),budget_checked_edf_cost=raw,sorted_identity_witness_cost=witness_cost,
                    certified_exact=bound==self.den*raw or (ok and bound==self.den*witness_cost))
