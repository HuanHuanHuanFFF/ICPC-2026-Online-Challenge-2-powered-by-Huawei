"""Ordered blocks of named members, arbitrary internal topological orders or finite local languages.
The raw exterior task arrangement and whole native adjacency blocks are reconstructed, never anonymous output.
"""
from heapq import heappush,heappop
from ordered_blocks import OrderedBlocks,reachable
from projected_fee import possible_ranks,raw_full

def inner_fee(seq,O,p):
    pref=0;val=0
    for v in seq:val+=pref*p[v];pref+=O[v]
    return val

class LocalGroups:
    def __init__(self,windows,arcs,groups,languages=None):
        self.w=tuple(windows);self.e=tuple(arcs);self.B=tuple(tuple(b) for b in groups)
        n=self.n=len(windows);g=self.g=len(self.B);self.valid=False
        if languages is None:languages=[None]*g
        if len(languages)!=g:raise ValueError("one language per group")
        if any(not b for b in self.B):raise ValueError("empty group")
        flat=[v for b in self.B for v in b]
        if any(not 0<=v<n for v in flat) or len(set(flat))!=len(flat):raise ValueError("members")
        base=OrderedBlocks(windows,arcs,[])
        if not base.valid:return
        self.L=base.L;self.R=base.R;self.top=base.toprank
        owner=self.owner={v:b for b,group in enumerate(self.B) for v in group};ew=[]
        internal=[[] for b in self.B]
        for u,v in arcs:
            a=owner.get(u,-1);b=owner.get(v,-1)
            if a==b and a>=0:internal[a].append((u,v));continue
            # Replace incoming/outgoing ends of a group by purely formal placeholders.
            x=self.B[a][-1] if a>=0 else u;y=self.B[b][0] if b>=0 else v
            ew.append((x,y))
        ew.extend((flat[i],flat[i+1]) for i in range(len(flat)-1))
        w2=[(0,n-1) if v in owner else (self.L[v],self.R[v]) for v in range(n)]
        self.S=S=OrderedBlocks(w2,ew,self.B)
        if not S.valid:return
        self.local=[];self.predmask=[]
        for b,(members,spec) in enumerate(zip(self.B,languages)):
            idx={v:i for i,v in enumerate(members)};k=len(members);pres=[0]*k
            for u,v in internal[b]:pres[idx[v]]|=1<<idx[u]
            self.predmask.append(pres)
            if spec is None:
                # Feasible unrestricted whole-calendar matching already exists for this subset.
                a=max(l-i for i,l in enumerate(sorted(self.L[v] for v in members)))
                z=min(r-i for i,r in enumerate(sorted(self.R[v] for v in members)))
                record={'bounds':(max(0,a),min(n-k,z)),'words':None}
                possible={s for s in range(n-k+1) if a<=s<=z}
            else:
                cases=[]
                for tau in dict.fromkeys(tuple(t) for t in spec):
                    if len(tau)!=k or set(tau)!=set(members):raise ValueError("not a genuine full permutation of one member group")
                    pos={v:i for i,v in enumerate(tau)}
                    if any(pos[u]>=pos[v] for u,v in internal[b]):continue
                    a=max([0]+[self.L[v]-i for i,v in enumerate(tau)]);z=min([n-k]+[self.R[v]-i for i,v in enumerate(tau)])
                    if a<=z:cases.append((a,z,tau))
                record={'bounds':None,'words':cases};possible={s for a,z,tau in cases for s in range(a,z+1)}
            self.local.append(record)
            for x in range(S.c+1):
                if S.T[b]+x not in possible:
                    i=S.node(x,b+1);j=S.node(x-1,b+1)
                    if i!=1 and j!=0 and i!=j:S.G[i].add(j)
        S.forced=reachable(S.G,0);S.valid=1 not in S.forced
        if not S.valid:return
        rg=[[] for _ in S.G]
        for u,ds in enumerate(S.G):
            for v in ds:rg[v].append(u)
        S.forbidden=reachable(rg,1);self.valid=True
    def accepts(self,starts):return self.valid and self.S.accepts(starts)
    def local_word(self,b,s,O=None,p=None):
        info=self.local[b];members=self.B[b];k=len(members)
        if (O is None)!=(p is None):raise ValueError("both fee arrays required")
        if info['words'] is not None:
            words=[t for l,r,t in info['words'] if l<=s<=r]
            if not words:return None
            return min(words,key=(lambda t:inner_fee(t,O,p)) if O is not None else lambda t:t)
        if not(info['bounds'][0]<=s<=info['bounds'][1]):return None
        if O is None:
            by=[[] for _ in range(k)]
            for v in members:
                a=max(0,self.L[v]-s);z=min(k-1,self.R[v]-s)
                if a>z:return None
                by[a].append((z,self.top[v],v))
            q=[];z=[]
            for i in range(k):
                for e in by[i]:heappush(q,e)
                if not q or q[0][0]<i:return None
                z.append(heappop(q)[2])
            return tuple(z)
        N=1<<k;dp=[None]*N;parent=[None]*N;pref=[0]*N;dp[0]=0
        for mask in range(N):
            if mask:
                bit=mask&-mask;pref[mask]=pref[mask^bit]+O[members[bit.bit_length()-1]]
            if dp[mask] is None:continue
            t=s+mask.bit_count()
            for j,v in enumerate(members):
                bit=1<<j
                if mask&bit or self.predmask[b][j]&~mask or not self.L[v]<=t<=self.R[v]:continue
                nxt=mask|bit;cost=dp[mask]+pref[mask]*p[v]
                if dp[nxt] is None or cost<dp[nxt]:dp[nxt]=cost;parent[nxt]=(mask,v)
        if dp[-1] is None:raise AssertionError("local Hall bounds vs native subset DP contradiction")
        seq=[];m=N-1
        while m:m,v=parent[m];seq.append(v)
        return tuple(reversed(seq))
    def witness(self,starts,O=None,p=None):
        if not self.accepts(starts):return None
        perm=list(self.S.witness(starts))
        for b,s in enumerate(starts):
            t=self.local_word(b,s,O,p);assert t is not None;perm[s:s+len(t)]=t
        pos={v:i for i,v in enumerate(perm)}
        assert all(l<=pos[v]<=r for v,(l,r) in enumerate(self.w)) and all(pos[u]<pos[v] for u,v in self.e)
        return tuple(perm)
    def homogeneous_fee(self,O,p,q,L0):
        if not self.valid:return None
        S=self.S;ext=S.Ext;c=len(ext)
        typ={(O[v],p[v]) for v in ext}
        if len(typ)>1:raise ValueError("exterior must have one (O,p) type for this exact formula")
        o0,p0=next(iter(typ),(0,0));base=L0*sum(p)+sum(a*b for a,b in zip(O,q))+c*(c-1)//2*o0*p0
        marg=possible_ranks(S);U=[];seenO=0
        for j,group in enumerate(self.B):
            so=sum(O[v] for v in group);sp=sum(p[v] for v in group);base+=seenO*sp;seenO+=so
            col=[0]*(c+1)
            for x in marg[j]:
                s=x+S.T[j];w=self.local_word(j,s,O,p)
                col[x]=-inner_fee(w,O,p)-x*o0*sp-so*(c-x)*p0
            U.append(col)
        v,x=S.maximize(U);actual=self.witness(x,O,p);cost=raw_full(actual,O,p,q,L0);assert base-v==cost
        return dict(cost=cost,starts=x,word=actual)
