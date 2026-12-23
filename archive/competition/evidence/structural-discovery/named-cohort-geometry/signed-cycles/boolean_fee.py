"""Integer pseudo-Boolean invoice and cut / doubled-cut certificates for native two-parent words.
All cut energies and explicit C/G_m/R_m use exact integers; no floating-point price is used.
"""
from collections import defaultdict,deque
from cycle_formula import CycleGeometry
from ordered_blocks import integer_cut
class Qubo:
 def __init__(self,n,c=0):self.n=n;self.c=c;self.h=defaultdict(int);self.J=defaultdict(int)
 def var(self,i,v):
    if v:self.h[i]+=v
 def pair(self,i,j,v):
    if not v:return
    if i==j:self.var(i,v)
    elif i<j:self.J[i,j]+=v
    else:self.J[j,i]+=v
 def val(self,x):return self.c+sum(a*x[i] for i,a in self.h.items())+sum(a*x[i]*x[j] for (i,j),a in self.J.items())
 def add(self,F,k=1):
    assert self.n==F.n;self.c+=k*F.c
    for i,v in F.h.items():self.var(i,k*v)
    for (i,j),v in F.J.items():self.pair(i,j,k*v)
    return self
 def reduce(self,fixed):
    G=Qubo(self.n,self.c)
    for i,a in self.h.items():
        if i in fixed:G.c+=a*fixed[i]
        else:G.var(i,a)
    for (i,j),a in self.J.items():
        if i in fixed and j in fixed:G.c+=a*fixed[i]*fixed[j]
        elif i in fixed:G.var(j,a*fixed[i])
        elif j in fixed:G.var(i,a*fixed[j])
        else:G.pair(i,j,a)
    return G
 def affineprod(self,i,a,h,j,b,k,v):
    self.c+=v*a*b;self.var(i,v*h*b);self.var(j,v*a*k);self.pair(i,j,v*h*k)
 def oscillator(self):return sum(abs(a) for a in self.h.values())+sum(abs(a) for a in self.J.values())
def native_cost(G,O,p,q,L0):
    F=Qubo(G.sat.n,L0*sum(p)+sum(a*b for a,b in zip(O,q)));M=G.flat;cc=0
    for v in M:F.c+=cc*p[v];cc+=O[v]
    c=G.c;O0=[O[v] for v in G.E0];p0=[p[v] for v in G.E0];dO=[O[b]-O[a] for a,b in zip(G.E0,G.E1)];dp=[p[b]-p[a] for a,b in zip(G.E0,G.E1)]
    for i in range(c):
        for j in range(i+1,c):
            F.c+=O0[i]*p0[j]
            if G.port[i] is not None:F.var(G.port[i],dO[i]*p0[j])
            if G.port[j] is not None:F.var(G.port[j],O0[i]*dp[j])
            if G.port[i] is not None and G.port[j] is not None:F.pair(G.port[i],G.port[j],dO[i]*dp[j])
    for b,word in enumerate(G.W,1):
        P=sum(p[u] for u in word);Oa=sum(O[u] for u in word)
        for i in range(c):
            z=G.P(i,b)//2;F.c+=O0[i]*P;F.var(z,Oa*p0[i]-O0[i]*P)
            if G.port[i] is not None:
                F.var(G.port[i],dO[i]*P);F.pair(G.port[i],z,Oa*dp[i]-P*dO[i])
    return F
def fixed_neighbor(G,starts,edge):
    ext=iter(zip(G.port,G.E0,G.E1));pi=[None]*G.n;used=-1
    for s,b in zip(starts,G.W):
        if used>=s or s<0 or s+len(b)>G.n:raise ValueError("invalid fixed clock")
        for j,u in enumerate(b):pi[s+j]=(None,u,u)
        used=s+len(b)-1
    slots=[v if v is not None else next(ext) for v in pi];F=Qubo(G.sat.n)
    for (i,a,b),(j,c,d) in zip(slots,slots[1:]):
        v00=edge(a,c);v10=edge(b,c);v01=edge(a,d);v11=edge(b,d)
        F.c+=v00
        if i is not None:F.var(i,v10-v00)
        if j is not None:F.var(j,v01-v00)
        if i is not None and j is not None:F.pair(i,j,v11-v10-v01+v00)
    return F

def signed_gauge(F,active):
    ad=defaultdict(list)
    for (i,j),v in F.J.items():
        if v:ad[i].append((j,int(v>0)));ad[j].append((i,int(v>0)))
    flip={};par={}
    for u in active:
        if u in flip:continue
        flip[u]=0;par[u]=None;queue=deque([u])
        while queue:
            v=queue.popleft()
            for j,b in ad[v]:
                h=flip[v]^b
                if j not in flip:flip[j]=h;par[j]=v;queue.append(j)
                elif flip[j]!=h:
                    x=v;left=[]
                    while x is not None:left.append(x);x=par[x]
                    lset=set(left);right=[];x=j
                    while x not in lset:right.append(x);x=par[x]
                    return None,tuple(left[:left.index(x)+1]+right[::-1]+[v])
    return flip,None

def negative_cut(F,active):
    # Source-side bits are one. -k xy = k x(1-y) - k x.
    ids={u:k+2 for k,u in enumerate(active)};const=F.c;u=defaultdict(int,F.h);edges=[]
    for (i,j),v in F.J.items():
        if v>0:raise ValueError("not submodular")
        if v:edges.append((ids[i],ids[j],-v));u[i]+=v
    for i,v in u.items():
        if v>0:edges.append((ids[i],1,v))
        elif v<0:edges.append((0,ids[i],-v));const+=v
    flow,S=integer_cut(len(active)+2,edges)
    return const+flow,{i:int(j in S) for i,j in ids.items()}

def complement(F,flip):
    V=Qubo(F.n,F.c)
    for i,h in F.h.items():
        if not h:continue
        s=flip[i];V.c+=h*s;V.var(i,(1-2*s)*h)
    for (i,j),J in F.J.items():
        if not J:continue
        s=flip[i];t=flip[j];V.affineprod(i,s,1-2*s,j,t,1-2*t,J)
    return V

def double_cover(F,active):
    ix={u:i for i,u in enumerate(active)};n=len(active);V=Qubo(2*n,2*F.c)
    for i,h in F.h.items():
        if not h:continue
        k=ix[i];V.var(k,h);V.c+=h;V.var(n+k,-h)
    for (i,j),a in F.J.items():
        if not a:continue
        u=ix[i];v=ix[j]
        if a<=0:
            V.pair(u,v,a);V.affineprod(n+u,1,-1,n+v,1,-1,a)
        else:
            V.affineprod(u,0,1,n+v,1,-1,a);V.affineprod(n+u,1,-1,v,0,1,a)
    val,z=negative_cut(V,list(range(2*n)))
    # Meet with the reflected minimum. Returns (1,0)/(0,1) on persistent labels, (0,0) otherwise.
    known={}
    for u,k in ix.items():
        y,bar=z[k],z[n+k]
        if y+bar==1:known[u]=y
    return val,known

def optimise(F,G,pins=(),seeds=(),force_double=False):
    feas=G.sat.analysis(pins)
    if feas is None:return {'status':'infeasible'}
    adj,_=G.sat.graph(pins);queue=deque(list(pins)+[a for a,b in G.sat.cs if a==b]);fixed={}
    while queue:
        l=queue.popleft();u=l//2;v=l&1
        if u in fixed:
            if fixed[u]!=v:raise AssertionError("SAT conflicting unit propagation")
            continue
        fixed[u]=v;queue.extend(adj[l])
    E=F.reduce(fixed);M=E.oscillator()+1;active=[i for i in range(F.n) if i not in fixed]
    for a,b in G.sat.cs:
        if (a//2 in fixed and fixed[a//2]==a%2) or (b//2 in fixed and fixed[b//2]==b%2):continue
        if a//2 in fixed or b//2 in fixed:raise AssertionError("unit propagation omitted a mandatory literal")
        # False(positive literal)=1-x; false(negative literal)=x.
        sh,th=a%2,b%2;E.affineprod(a//2,sh,1-2*sh,b//2,th,1-2*th,M)
    flip,cycle=signed_gauge(E,active);balanced=flip is not None
    if force_double:flip=None
    def full(z):
        return [bool(fixed[i] if i in fixed else z[i]) for i in range(F.n)]
    if flip is not None:
        val,y=negative_cut(complement(E,flip),active);model=full({u:y[u]^flip[u] for u in active})
        assert G.sat.accept(model) and all(model[p//2]==bool(p&1) for p in pins) and F.val(model)==val
        return dict(status='exact-cut',lower=val,value=val,model=model,balanced=True,interaction_edges=sum(v!=0 for v in E.J.values()),active=len(active),known={},fixed=fixed)
    twice,known=double_cover(E,active);lower=(twice+1)//2;best=None;model=None
    for seed in [feas]+list(seeds):
        if seed is None or not G.sat.accept(seed) or any(seed[p//2]!=bool(p&1) for p in pins):continue
        z=list(seed)
        for i,b in known.items():z[i]=bool(b)
        assert G.sat.accept(z) and all(z[p//2]==bool(p&1) for p in pins)
        cost=F.val(z);assert lower<=cost<=F.val(seed)
        if best is None or cost<best:best=cost;model=z
    return dict(status='exact-lift' if best==lower else 'bounded-lift',lower=lower,twice_lower=twice,value=best,model=model,known=known,fixed=fixed,balanced=balanced,frustrated_cycle=cycle,
                interaction_edges=sum(v!=0 for v in E.J.values()),active=len(active))

def tangent_certificate(G,starts,O,p,q,L0,S,R,Qm,B,model,extra_fee_weight=0):
    """A single global supporting-hyperplane test; failure is not evidence of a better feasible word."""
    if Qm<0 or extra_fee_weight<0:raise ValueError("nonnegative")
    C=native_cost(G,O,p,q,L0);gg=fixed_neighbor(G,starts,S);rr=fixed_neighbor(G,starts,R);x=G.witness(model)
    if x is None or x[1]!=tuple(starts) or C.val(model)>B:return {'certified':False,'why':'invalid candidate'}
    H=Qm+gg.val(model)
    if H<=0:return {'certified':False,'why':'nonpositive log base'}
    E=Qubo(G.sat.n).add(C,500000*H+extra_fee_weight).add(rr,B*H).add(gg,-500000*B)
    z=optimise(E,G,G.all_threshold_values(starts),seeds=(model,))
    ok=z['lower']==E.val(model) and (extra_fee_weight==0 or C.val(model)==B)
    return dict(certified=ok,Hm=H,energy=E.val(model),lower=z['lower'],status=z['status'],best_energy=z['value'],candidate=(C.val(model),gg.val(model),rr.val(model)),model=z['model'])
