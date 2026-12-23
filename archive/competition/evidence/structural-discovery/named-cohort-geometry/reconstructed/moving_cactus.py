"""Variable physical starts for ordered labelled words in a noncrossing typed exterior.
Exact min original heterogeneous fee and, for finite slack/frontiers, exact native score.
No fixed complete exterior label order; no enumeration of all clock tuples.
"""
from bisect import bisect_left,bisect_right
from collections import defaultdict
from type_cactus import no_alternation,cmp_score,prune

def weak_budget_frontier(mp,B):
    """Exact nondominated (fee, -income, 500000*fee+B*risk_m); absolute fee baseline cancels."""
    if len(mp)<=1:return mp
    rank={v:i+1 for i,v in enumerate(sorted({g for d,g in mp},reverse=True))}
    f=[None]*(len(rank)+1);out={}
    for key in sorted(mp,key=lambda k:(k[0],-k[1])):
        d,g=key;r,trace=mp[key];val=500000*d+B*r;i=rank[g];k=i;dom=False
        while k:
            if f[k] is not None and f[k]<=val:dom=True;break
            k-=k&-k
        if dom:continue
        out[key]=(r,trace)
        while i<len(f):
            if f[i] is None or f[i]>val:f[i]=val
            i+=i&-i
    return out

class MovingNoncross:
 def __init__(self,w,edges,words,types,sequence,O,p,q,L0,S,R,rank_bounds=None,
              max_states=50000,max_rules=2500000,languages=None):
    self.w=tuple(w);self.e=tuple(edges);self.B=tuple(tuple(z) for z in words);self.typ=dict(types);self.seq=tuple(sequence)
    self.O=O;self.p=p;self.q=q;self.L0=L0;self.S=S;self.R=R;self.valid=False
    self.n=n=len(w);g=self.g=len(self.B);c=self.c=len(sequence)
    M=self.M=tuple(v for b in self.B for v in b);K=len(M);E=set(types)
    if any(not b for b in self.B) or len(set(M))!=K or any(x in E for x in M) or E|set(M)!=set(range(n)) or n!=c+K:raise ValueError("invalid labelled events or rank count")
    if any(not(0<=a<=b<n) for a,b in w) or any(not(0<=u<n and 0<=v<n) for u,v in edges):raise ValueError("original graph or dates")
    if not no_alternation(sequence):raise ValueError("a crossing type requires another representation")
    if any(len(a)!=n for a in (O,p,q)):raise ValueError("fee dimensions")
    self.T=T=[0];mark={};mid={}
    for j,b in enumerate(self.B):
        for v in b:mark[v]=j;mid[v]=len(mid)
        T.append(T[-1]+len(b))
    self.rank_bounds=dict(rank_bounds or {});self.rules=[];self.minc=[];self.rankatoms={};self.stages=[];self.nrules=0;self.max_rules=max_rules
    self.slot=occ=defaultdict(list);self.memb=members=defaultdict(list)
    for i,t in enumerate(sequence):occ[t].append(i)
    for v,t in types.items():members[t].append(v)
    if set(occ)!=set(members) or any(len(a)!=len(members[t]) for t,a in occ.items()):return
    self.tierlo=hlo=[0]*n;self.tierhi=hhi=[g]*n;lo=[0]*n;hi=[c-1]*n;pr=[[] for _ in range(n)]
    for v,(l,r) in (rank_bounds or {}).items():
        if v not in E:raise ValueError("rank bounds only on exteriors")
        lo[v]=max(lo[v],l);hi[v]=min(hi[v],r)
    for u,v in edges:
        a=mark.get(u);b=mark.get(v)
        if a is not None and b is not None:
            if mid[u]>=mid[v]:return
        elif a is not None:hlo[v]=max(hlo[v],a+1)
        elif b is not None:hhi[u]=min(hhi[u],b)
        elif types[u]==types[v]:pr[v].append(u)
        else:
            I=occ[types[u]];J=occ[types[v]];i=bisect_left(I,J[-1])-1;j=bisect_right(J,I[0])
            if i<0 or j>=len(J):return
            assert I[i]<J[j];hi[u]=min(hi[u],I[i]);lo[v]=max(lo[v],J[j])
    # Marker gap prefix-infeasibility counts and per-rank mark-tier envelope, based on true raw windows.
    bounds=[]
    for j,block in enumerate(self.B):
        l=max([0]+[w[v][0]-T[j]-a for a,v in enumerate(block)])
        r=min([c]+[w[v][1]-T[j]-a for a,v in enumerate(block)])
        if l>r:return
        bounds.append((l,r))
    self.bad=[]
    for i in range(c+1):
        ab=[0]
        for a,b in bounds:ab.append(ab[-1]+int(not a<=i<=b))
        self.bad.append(ab)
    self.tiers=[tuple(h for h in range(g+1) if all(l<=i for l,r in bounds[:h]) and all(i<r for l,r in bounds[h:])) for i in range(c)]
    self.pg=[0];self.rr=[0]
    for a,b in zip(M,M[1:]):self.pg.append(self.pg[-1]+S(a,b));self.rr.append(self.rr[-1]+R(a,b))
    self.preO=[0];self.preP=[0]
    for b in self.B:self.preO.append(self.preO[-1]+sum(O[u] for u in b));self.preP.append(self.preP[-1]+sum(p[u] for u in b))
    base=L0*sum(p)+sum(x*y for x,y in zip(O,q));acc=0
    for u in M:base+=acc*p[u];acc+=O[u]
    names=list(occ);sumO={t:sum(O[u] for u in members[t]) for t in names};sumP={t:sum(p[u] for u in members[t]) for t in names}
    cofO={t:[0]*len(occ[t]) for t in names};cofP={t:[0]*len(occ[t]) for t in names}
    for h,s in enumerate(names):
        for t in names[:h]:
            a,b=(s,t) if occ[s][0]<occ[t][0] else (t,s)
            if occ[a][-1]<occ[b][0]:base+=sumO[a]*sumP[b];continue
            j=bisect_left(occ[a],occ[b][0]);assert occ[b][-1]<occ[a][j]
            for m in range(j):cofO[a][m]+=sumP[b]
            for m in range(j,len(occ[a])):cofP[a][m]+=sumO[b]
    language=dict(languages or {})
    if any(t not in members for t in language):raise ValueError("unknown local type in language")
    self.fixed_fee=base;self.variants=attempts={}
    def flexible(i,v):
        if i<lo[v] or i>hi[v]:return ()
        return tuple(h for h in self.tiers[i] if hlo[v]<=h<=hhi[v] and w[v][0]<=i+T[h]<=w[v][1])
    slots=self.slottiers={}
    for t,A in members.items():
        I=occ[t]
        for v in A:
            for i in I:slots[i,v]=flexible(i,v)
        opts=[];used=set();cur=[]
        def rec(j,cum,cost):
            if j==len(I):
                opts.append((tuple(cur),cost))
                if len(opts)>max_states:raise RuntimeError("exact per-type assignment limit")
                return
            for v in A:
                if v in used or not slots[I[j],v] or any(x not in used for x in pr[v]):continue
                used.add(v);cur.append(v);rec(j+1,cum+O[v],cost+cum*p[v]+cofO[t][j]*O[v]+cofP[t][j]*p[v]);cur.pop();used.remove(v)
        spec=language.get(t)
        if spec is None:rec(0,0,0)
        else:
            for z in dict.fromkeys(tuple(wd) for wd in spec):
                if len(z)!=len(A) or set(z)!=set(A):raise ValueError("not a whole finite local type word")
                where={u:j for j,u in enumerate(z)}
                if any(not slots[I[j],v] or any(where[a]>=j for a in pr[v]) for j,v in enumerate(z)):continue
                acc=0;cost=0
                for j,v in enumerate(z):cost+=acc*p[v]+cofO[t][j]*O[v]+cofP[t][j]*p[v];acc+=O[v]
                opts.append((z,cost))
                if len(opts)>max_states:raise RuntimeError("exact explicit local language limit")
        if not opts:return
        attempts[t]=opts
    if not sequence:
        gap=self._gap(0,0,g,None,None)
        if gap is not None:self.root=self._new([(base,*gap,(),None)]);self.valid=True
        return
    built={}
    def forest(l,r):
        if l==r:return None
        out=None;i=l
        while i<r:
            t=sequence[i];sr=occ[t][-1]+1
            if i!=occ[t][0] or sr>r:raise AssertionError("non-crossing nesting parse")
            part=typ(t);out=part if out is None else self._cat(out,part);i=sr
        return out
    def typ(t):
        if t in built:return built[t]
        I=occ[t];nested=[forest(a+1,b) for a,b in zip(I,I[1:])];alts=defaultdict(list)
        for advance,cost in attempts[t]:
            box=self._atom(I[0],advance[0])
            for j,sub in enumerate(nested,1):
                if sub is not None:box=self._cat(box,sub)
                box=self._cat(box,self._atom(I[j],advance[j]))
            for key,node in box[2].items():alts[key].append((cost,0,0,(node,),None))
        ans=(I[0],I[-1]+1,{key:self._new(rs) for key,rs in alts.items()});built[t]=ans;return ans
    whole=forest(0,c);roots=[]
    for (u,v,h,k),node in whole[2].items():
        left=self._gap(0,0,h,None,u);right=self._gap(c,k,g,v,None)
        if left is not None and right is not None:roots.append((base,left[0]+right[0],left[1]+right[1],(node,),None))
    if roots:self.root=self._new(roots);self.valid=True
 def _new(self,rs):
    if not rs:raise ValueError("empty hypernode")
    self.nrules+=len(rs)
    if self.nrules>self.max_rules:raise RuntimeError("exact moving rank hyperedge limit")
    k=len(self.rules);self.minc.append(min(c+sum(self.minc[h] for h in kids) for c,g,r,kids,_ in rs));self.rules.append(rs);return k
 def _gap(self,i,h,k,u,v):
    if h>k or self.bad[i][h]!=self.bad[i][k]:return None
    if h==k:return (self.S(u,v),self.R(u,v)) if u is not None and v is not None else (0,0)
    a=self.T[h];z=self.T[k]-1;m=self.M
    g=self.pg[z]-self.pg[a];r=self.rr[z]-self.rr[a]
    if u is not None:g+=self.S(u,m[a]);r+=self.R(u,m[a])
    if v is not None:g+=self.S(m[z],v);r+=self.R(m[z],v)
    return g,r
 def _atom(self,i,v):
    key=(i,v)
    if key in self.rankatoms:return self.rankatoms[key]
    A={}
    for h in self.slottiers[i,v]:
        # Every exterior/marked real pair contributes once at the exterior atom.
        cost=self.preO[h]*self.p[v]+(self.preP[-1]-self.preP[h])*self.O[v]
        A[v,v,h,h]=self._new([(cost,0,0,(),(i,v,h))])
    ans=(i,i+1,A);self.rankatoms[key]=ans;return ans
 def _cat(self,L,R):
    i=L[1]
    if i!=R[0]:raise ValueError("nonadjacent physical rank spans")
    vals=defaultdict(list)
    for (u,v,a,h),p in L[2].items():
        for (w,z,k,b),q in R[2].items():
            ga=self._gap(i,h,k,v,w)
            if ga is not None:vals[u,z,a,b].append((0,ga[0],ga[1],(p,q),None))
    return (L[0],R[1],{s:self._new(rs) for s,rs in vals.items()})
 @property
 def floor(self):return self.minc[self.root] if self.valid else None
 def original(self,pi):
    if len(pi)!=self.n or set(pi)!=set(range(self.n)):raise ValueError("not native permutation")
    where={v:i for i,v in enumerate(pi)}
    if any(not l<=where[u]<=r for u,(l,r) in enumerate(self.w)) or any(where[u]>=where[v] for u,v in self.e):raise ValueError("original window or DAG")
    z=[where[b[0]] for b in self.B]
    if any(a+len(bl)>b for a,b,bl in zip(z,z[1:],self.B)) or any(tuple(pi[s:s+len(b)])!=b for s,b in zip(z,self.B)):raise ValueError("named blocks")
    ext=[u for u in pi if u in self.typ]
    if tuple(self.typ[u] for u in ext)!=self.seq or any(not a<=ext.index(u)<=b for u,(a,b) in self.rank_bounds.items()):raise ValueError("type word/rank bound")
    c=0;pref=self.L0
    for v in pi:c+=pref*self.p[v]+self.O[v]*self.q[v];pref+=self.O[v]
    return (c,sum(self.S(a,b) for a,b in zip(pi,pi[1:])),sum(self.R(a,b) for a,b in zip(pi,pi[1:]))),tuple(z)
 def _unroll(self,atoms):
    if len(atoms)!=self.c:raise AssertionError("each exterior rank exactly once")
    ans=[];stage=0
    for i in range(self.c):
        u,h=atoms[i]
        if stage>h:raise AssertionError("invalid marked stages")
        while stage<h:ans.extend(self.B[stage]);stage+=1
        ans.append(u)
    while stage<self.g:ans.extend(self.B[stage]);stage+=1
    return tuple(ans)
 def minimum_witness(self):
    if not self.valid:return None
    work=[self.root];dest={}
    while work:
        v=work.pop();_,_,_,kids,at=next(row for row in self.rules[v] if row[0]+sum(self.minc[t] for t in row[3])==self.minc[v])
        work.extend(kids)
        if at is not None:
            i,u,h=at
            if i in dest:raise AssertionError("duplicate exterior")
            dest[i]=(u,h)
    pi=self._unroll(dest);assert self.original(pi)[0][0]==self.floor;return pi
 def solve(self,B,Qm,Bnorm=None,frontier_style='by_fee'):
    if frontier_style not in ('by_fee','score_pareto'):raise ValueError("unknown dominance style")
    if not self.valid or B<self.floor:return None
    if B<=0 or Qm<0:raise ValueError("native budget/quality")
    Bnorm=B if Bnorm is None else Bnorm;D=B-self.floor;N=len(self.rules)
    out=[D+1]*N;out[self.root]=0
    for v in range(N-1,-1,-1):
        if out[v]>D:continue
        for c,_,_,kids,_ in self.rules[v]:
            d=out[v]+c+sum(self.minc[t] for t in kids)-self.minc[v]
            for t in kids:
                if d<out[t]:out[t]=d
    profiles=[None]*N;active=arcs=peak=entries=0
    for v,rs in enumerate(self.rules):
        if out[v]>D:continue
        active+=1;lim=D-out[v];vals={}
        for row,(c,g,r,kids,atom) in enumerate(rs):
            regret=c+sum(self.minc[t] for t in kids)-self.minc[v]
            if regret>lim:continue
            assert regret>=0;arcs+=1
            if not kids:
                key=(regret,g);old=vals.get(key)
                if old is None or r<old[0]:vals[key]=(r,(atom,()))
                continue
            if len(kids)==1:
                for (d,a),(b,tr) in profiles[kids[0]].items():
                    key=(regret+d,g+a);new=r+b
                    if key[0]<=lim and (key not in vals or new<vals[key][0]):vals[key]=(new,(None,(tr,)))
            else:
                t1,t2=kids
                for (d,a),(b,tr) in profiles[t1].items():
                    for (d2,a2),(b2,tr2) in profiles[t2].items():
                        key=(regret+d+d2,g+a+a2);new=r+b+b2
                        if key[0]<=lim and (key not in vals or new<vals[key][0]):vals[key]=(new,(None,(tr,tr2)))
        profiles[v]=prune(vals) if frontier_style=='by_fee' else weak_budget_frontier(vals,Bnorm);peak=max(peak,len(profiles[v]));entries+=len(profiles[v])
    root=profiles[self.root];best=None
    for (d,g),(r,trace) in root.items():
        tri=(self.floor+d,g,r)
        if best is None or cmp_score(tri,best[0],Qm,Bnorm)>0:best=(tri,trace)
    if best is None:raise AssertionError("minimum-fee derivation disappeared")
    work=[best[1]];dest={}
    while work:
        at,ch=work.pop();work.extend(ch)
        if at is not None:
            i,u,h=at
            if i in dest:raise AssertionError("duplicate exterior")
            dest[i]=(u,h)
    pi=self._unroll(dest);actual,z=self.original(pi);assert actual==best[0]
    return dict(triple=actual,starts=z,word=pi,floor=self.floor,root_frontier=[(self.floor+d,g,r) for (d,g),(r,_) in root.items()],
         paid_nodes=active,paid_rules=arcs,total_nodes=N,total_rules=self.nrules,peak_labels=peak,total_labels=entries)
