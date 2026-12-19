#!/usr/bin/env python3
"""Exact minimum-density precedence atoms and certified cross-phase prefix fee."""
from collections import deque
from dataclasses import dataclass
from fractions import Fraction as F
from functools import lru_cache
from heapq import heappush,heappop
from recovered_invoice import Case, Invoice,idxbits

class Dinic:
    def __init__(self,n):
        self.g=[[] for _ in range(n)]
    def add(self,u,v,w):
        i=[v,w,None];j=[u,0,i];i[2]=j
        self.g[u].append(i);self.g[v].append(j)
    def maxflow(self,s,t,bound):
        flow=0
        while flow<bound:
            lev=[-1]*len(self.g);lev[s]=0;dq=deque([s])
            while dq:
                u=dq.popleft()
                for v,w,_ in self.g[u]:
                    if w and lev[v]<0:lev[v]=lev[u]+1;dq.append(v)
            if lev[t]<0:return flow
            it=[0]*len(self.g)
            def go(u,w):
                if u==t:return w
                while it[u]<len(self.g[u]):
                    e=self.g[u][it[u]];v,z,rev=e
                    if z and lev[v]==lev[u]+1:
                        b=go(v,min(w,z))
                        if b:e[1]-=b;rev[1]+=b;return b
                    it[u]+=1
                return 0
            while flow<bound:
                b=go(s,bound-flow)
                if not b:break
                flow+=b
        return flow
    def residual(self):
        return [[v for v,w,k in a if w]for a in self.g]

def invert(A):
    R=[[]for a in A]
    for i,L in enumerate(A):
        for j in L:R[j].append(i)
    return R

def reach(A,s):
    Q=[s];V={s}
    for i in Q:
        for j in A[i]:
            if j not in V:V.add(j);Q.append(j)
    return V

def SCC(A,I):
    # Kosaraju, iterative to keep the verifier independent of recursion depth.
    R=invert(A);seen=set();order=[]
    for i in sorted(I):
        if i in seen:continue
        stack=[(i,0)];seen.add(i)
        while stack:
            u,k=stack[-1]
            if k==len(A[u]):
                order.append(u);stack.pop();continue
            v=A[u][k];stack[-1]=(u,k+1)
            if v not in I or v in seen:continue
            seen.add(v);stack.append((v,0))
    out=[];where={}
    for i in reversed(order):
        if i in where:continue
        out.append([]);j=len(out)-1;where[i]=j;Q=[i]
        for u in Q:
            for v in R[u]:
                if v in I and v not in where:
                    where[v]=j;Q.append(v)
        out[-1]=sorted(Q)
    return out,where

@dataclass
class Closed:
    fee: int
    lo: int
    hi: int
    graph: list
    names: tuple

def min_closure(pred,I,w,must=0,out=0):
    """All min closures, represented by extreme sets and a residual network."""
    assert not ((must|out)&~I)
    if must&out:return None
    names=tuple(idxbits(I));g={j:i for i,j in enumerate(names)}
    n=len(names);s=n;t=n+1
    inf=1+sum(abs(w[j])for j in names)
    d=Dinic(n+2);offs=0
    for o,j in enumerate(names):
        assert o==g[j]
        if w[j]<0:
            d.add(s,o,-w[j]);offs+=w[j]
        if w[j]>0:d.add(o,t,w[j])
        if must>>j&1:d.add(s,o,inf)
        if out>>j&1:d.add(o,t,inf)
        for k in idxbits(pred[j]&I):d.add(o,g[k],inf)
    f=d.maxflow(s,t,inf)
    if f==inf:return None
    A=d.residual();L=reach(A,s);R=reach(invert(A),t)
    lo=sum(1<<j for i,j in enumerate(names)if i in L)
    hi=sum(1<<j for i,j in enumerate(names)if i not in R)
    assert lo&~hi==0 and (lo&must)==must and not hi&out
    return Closed(offs+f,lo,hi,A,names)

def atomize(result):
    """Residual SCCs of largest minimum-density zero cut, prerequisite first."""
    A=result.graph;J=result.hi
    ix={i for i,j in enumerate(result.names)if J>>j&1}
    grp,where=SCC(A,ix)
    names=[tuple(result.names[i] for i in L)for L in grp]
    preds=[set()for _ in grp];suc=[[]for _ in grp]
    for i in ix:
        a=where[i]
        for j in A[i]:
            if j not in ix:continue
            b=where[j]
            if a!=b and b not in preds[a]:
                preds[a].add(b);suc[b].append(a)
    Q=[];k=[len(p)for p in preds]
    for i,t in enumerate(k):
        if not t:heappush(Q,(min(names[i]),i))
    out=[]
    while Q:
        _,i=heappop(Q);out.append(sum(1<<j for j in names[i]))
        for j in suc[i]:
            k[j]-=1
            if not k[j]:heappush(Q,(min(names[j]),j))
    assert len(out)==len(grp) and sum(out)==J
    return out

class Ledger:
    def __init__(self,c,*,via='secant'):
        self.c=c;self.n=c.n;self.all=(1<<self.n)-1
        self.I=I=Invoice(c)
        self.pred=I.pred;self.suc=I.suc
        self.l=I.l;self.r=I.r
        self.p=tuple(x[2]for x in c.V);self.o=tuple(x[1]for x in c.V)
        self.tiers=[];self.atoms=[];self.calls=0
        R=self.all
        if via=='iterative':
            while R:
                current=F(self.sO(R),self.sP(R))
                while True:
                    s=self.cut(R,current)
                    if not s.fee:break
                    k=F(self.sO(s.hi),self.sP(s.hi))
                    assert k<current
                    current=k
                self.record(current,s)
                R ^= s.hi
        else:
            assert via=='secant'
            todo=[R]
            while todo:
                a=todo.pop();r=F(self.sO(a),self.sP(a))
                s=self.cut(a,r)
                if not s.fee:
                    assert s.hi==a
                    self.record(r,s)
                else:
                    assert s.hi and s.hi!=a
                    todo.extend((a^s.hi,s.hi))
            assert self.calls==2*len(self.tiers)-1
        R=self.all;self.splits=[];self.group={}
        for i,(q,a) in enumerate(self.atoms):
            for k in idxbits(a):self.group[k]=i
            B=R^a
            if B:
                self.splits.append((q,a,B))
            R=B
        floor=c.C0;assigned=0
        for q,a in self.atoms:
            R=self.all^assigned^a
            floor+=self.sO(a)*self.sP(R)
            for u in idxbits(a):
                for v in idxbits(a&((1<<u)-1)):
                    if self.pred[u]>>v&1:floor+=self.o[v]*self.p[u]
                    elif self.pred[v]>>u&1:floor+=self.o[u]*self.p[v]
                    else:floor+=min(self.o[u]*self.p[v],self.o[v]*self.p[u])
            assigned|=a
        self.floor=floor
        assert I.Cf<=self.floor

    def coeff(self,r):
        return tuple(r.denominator*a-r.numerator*b for a,b in zip(self.o,self.p))
    def cut(self,U,r):
        z=min_closure(self.pred,U,self.coeff(r))
        assert z is not None and z.hi
        self.calls+=1
        return z
    def record(self,r,s):
        assert not self.tiers or self.tiers[-1][0]<r
        a=atomize(s)
        self.tiers.append((r,s.hi,a))
        self.atoms.extend((r,x)for x in a)

    @lru_cache(None)
    def sO(self,m):return sum(self.o[j] for j in idxbits(m))
    @lru_cache(None)
    def sP(self,m):return sum(self.p[j] for j in idxbits(m))

    def debt(self,q,x):
        return self.sO(x)-q*self.sP(x)
    def truefee(self,order):
        s=0;y=self.c.C0
        for v in order:y+=s*self.p[v];s+=self.o[v]
        return y

    def exact(self,w):
        prefix=0;t=F(0)
        for v in w:
            for q,A,B in self.splits:
                S=B if (A>>v&1) else A if (B>>v&1) else 0
                if S:
                    debt=self.debt(q,S&prefix)
                    assert debt>=0
                    t+=self.p[v]*debt
            prefix|=1<<v
        placed=tuple(sorted(w,key=lambda v:self.group[v]))
        x=self.truefee(placed)
        assert t.denominator==1 and self.truefee(w)==x+t and x>=self.floor
        return int(t),placed

    def atom_geometry(self,w):
        k={};j=-1;q0=F(-1)
        for v in w:
            i=self.group[v];q=self.atoms[i][0]
            if q<q0:return False
            if i in k and j!=i:return False
            k[i]=1;j=i;q0=q
        return True

    def ideals(self,S):
        """Tiny exhaustive oracle only; use min_closure on full precedence sizes."""
        assert S.bit_count()<=20
        z=S
        out=[]
        pred=self.pred
        while True:
            if all(pred[j]&S&~z==0 for j in idxbits(z)):
                out.append(z)
            if not z:break
            z=(z-1)&S
        return out

    def verify_atoms(self):
        R=self.all
        for q,M,atoms in self.tiers:
            ideals=self.ideals(R)
            qq=min(F(self.sO(i),self.sP(i))for i in ideals if i)
            z=[i for i in ideals if self.debt(q,i)==0]
            assert qq==q and all(i&~M==0 for i in z)
            assert M in z and any(z)
            E={}
            for v in idxbits(M):
                k=tuple(i>>v&1 for i in z)
                E[k]=E.get(k,0)|(1<<v)
            assert sorted(E.values())==sorted(atoms)
            cur=0
            for a in atoms:
                assert self.debt(q,a)==0
                assert all(self.pred[v]&R&~(cur|a)==0 for v in idxbits(a))
                for t in self.ideals(a):
                    if t and t!=a:assert self.debt(q,t)>0
                cur|=a
            assert cur==M
            R ^= M

    @lru_cache(None)
    def slot_state(self,v,k):
        must=self.pred[v];out=self.suc[v]
        for u in range(self.n):
            if u==v:continue
            if self.r[u]<k:must|=1<<u
            if self.l[u]>=k:out|=1<<u
        if must&out:return None
        possible=self.all^out^(1<<v)
        if must.bit_count()>k or possible.bit_count()<k:return None
        return must,out,possible

    def fast_cut_floors(self):
        """No ideal enumerations: structural floor and two bipartite cut-price lifts."""
        n=self.n;ch=[[[None]*n for i in range(n)] for j in range(2)]
        query=[0,0]
        @lru_cache(None)
        def cut0(q,S,M,N):
            query[0]+=1
            d=min_closure(self.pred,S,self.coeff(q),M,N)
            return None if d is None else F(d.fee,q.denominator)
        @lru_cache(None)
        def cut1(q,S,M,N,l,h):
            query[1]+=1
            d=proper_face(self.pred,self.suc,S,self.coeff(q),M,N,l,h)
            return None if d is None else F(d,q.denominator)
        for v in range(n):
            for k in range(self.l[v],self.r[v]+1):
                state=self.slot_state(v,k)
                if state is None:continue
                mu,fo,allow=state;val0=F(0);val1=F(0)
                for q,A,B in self.splits:
                    S=B if A>>v&1 else A if B>>v&1 else 0
                    if not S:continue
                    w0=cut0(q,S,mu&S,fo&S)
                    if w0 is None:
                        val0=val1=None;break
                    val0+=self.p[v]*w0
                    if val1 is None:continue
                    lo=max(0,k-(allow&~S).bit_count())
                    hi=min(S.bit_count(),k-(mu&~S).bit_count())
                    w1=cut1(q,S,mu&S,fo&S,lo,hi)
                    if w1 is None:val1=None
                    else:val1+=self.p[v]*w1
                ch[0][v][k]=val0;ch[1][v][k]=val1
        z=[assign_hungarian(a)for a in ch]
        assert z[0]<=z[1]
        return (self.I.Cf,self.floor,self.floor+z[0], self.floor+z[1]),query

    def floors(self,*,audit=False):
        """Exhaustive tiny counterpart ideals, followed by assignment on actual slots."""
        cache={}
        n=self.n;charts=[[[None]*n for i in range(n)]for j in range(5)]
        for q,A,B in self.splits:
            for S in (A,B):
                if (q,S) not in cache:
                    cache[q,S]=[(i,i.bit_count(),self.debt(q,i))for i in self.ideals(S)]
                    assert min(t for i,j,t in cache[q,S])==0
        for v in range(n):
            for k in range(self.l[v],self.r[v]+1):
                state=self.slot_state(v,k)
                if state is None:continue
                mu,fo,allow=state
                costs=[F(0)]*5
                for q,A,B in self.splits:
                    S=B if A>>v&1 else A if B>>v&1 else 0
                    if not S:continue
                    must=mu&S;out=fo&S
                    z={}
                    for m,d,f in cache[q,S]:
                        if m&must!=must or m&out:continue
                        if d not in z or f<z[d]:z[d]=f
                    if not z:
                        costs=[None]*5
                        break
                    # k slots preceding v; outside of S the prefix itself is absent.
                    lo=max(0,k-(allow&~S).bit_count())
                    hi=min(S.bit_count(),k-(mu&~S).bit_count())
                    a=[f for d,f in z.items()if lo<=d<=hi]
                    costs[0]+=self.p[v]*min(z.values())
                    if not a:
                        costs[1:]=[None]*4
                        continue
                    if costs[1] is not None:
                        d0=min(z);d1=max(z)
                        assert len(z)==d1-d0+1
                        pat=min(f for d,f in z.items()if (lo<=d0 or d>d0)and(hi>=d1 or d<d1))
                        cv=cardinal_convex(z,lo,hi)
                        if audit:
                            w=tuple(q.denominator*a-q.numerator*b for a,b in zip(self.o,self.p))
                            ans=proper_face(self.pred,self.suc,S,w,must,out,lo,hi)
                            assert ans is not None and F(ans,q.denominator)==pat
                        costs[1]+=self.p[v]*cv
                        costs[2]+=self.p[v]*pat
                        costs[3]+=self.p[v]*max(cv,pat)
                        costs[4]+=self.p[v]*min(a)
                for s in range(5):charts[s][v][k]=costs[s]
        add=[assign_hungarian(d) for d in charts]
        if audit:assert add==[assign(d)for d in charts]
        assert add[0]<=min(add[1],add[2])<=max(add[1],add[2])<=add[3]<=add[4]
        return (self.I.Cf,self.floor,*(self.floor+a for a in add)),charts

def proper_face(pred,suc,S,w,must,out,lo,hi):
    """Scale-free cut: keep the physical 'empty/full forbidden' facts only."""
    M=must;N=out
    for v in idxbits(must):M|=pred[v]&S
    for v in idxbits(out):N|=suc[v]&S
    if M&N:return None
    P=S&~(M|N);dc=M.bit_count();cnt=P.bit_count()
    empty_allowed=lo<=dc;full_allowed=hi>=dc+cnt
    if hi<dc or lo>dc+cnt or lo>hi:return None
    c0=sum(w[v]for v in idxbits(M))
    if not P:return c0
    D=min_closure(pred,P,w)
    assert D is not None
    # A min cut can already obey the needed nonempty/proper status.
    okay=lambda I:(empty_allowed or I!=0) and (full_allowed or I!=P)
    if okay(D.lo) or okay(D.hi):return c0+D.fee
    vals=[]
    # Any nonempty ideal includes a minimal task, any proper one excludes a maximal task.
    for u in (0,)if empty_allowed else [1<<v for v in idxbits(P)if not(pred[v]&P)]:
        for v in (0,)if full_allowed else [1<<v for v in idxbits(P)if not(suc[v]&P)]:
            z=min_closure(pred,P,w,u,v)
            if z is not None:vals.append(z.fee)
    return c0+min(vals)if vals else None

def cardinal_convex(z,lo,hi):
    hull=[]
    def cross(x,y,z):return (y[0]-x[0])*(z[1]-x[1])-(z[0]-x[0])*(y[1]-x[1])
    for d,f in sorted(z.items()):
        a=(d,f)
        while len(hull)>=2 and cross(hull[-2],hull[-1],a)<=0:hull.pop()
        hull.append(a)
    zz=[f for d,f in hull if lo<=d<=hi]
    for a,b in zip(hull,hull[1:]):
        for d in (lo,hi):
            if a[0]<d<b[0]:zz.append(a[1]+(b[1]-a[1])*F(d-a[0],b[0]-a[0]))
    assert zz
    return min(zz)

def assign(chart):
    n=len(chart);dp={0:F(0)}
    for k in range(n):
        nxt={}
        for s,z in dp.items():
            for v in range(n):
                a=chart[v][k]
                if s>>v&1 or a is None:continue
                j=s|(1<<v);f=z+a
                if j not in nxt or f<nxt[j]:nxt[j]=f
        dp=nxt
    z=dp.get((1<<n)-1)
    if z is None:raise ValueError('no slot assignment under geometric conditions')
    return z

def assign_hungarian(A):
    """Exact Hungarian, with independent primal/dual equality checks."""
    n=len(A);u=[F(0)]*(n+1);v=[F(0)]*(n+1);p=[0]*(n+1);way=[0]*(n+1)
    for i in range(1,n+1):
        p[0]=i;j0=0;m=[None]*(n+1);used=[False]*(n+1)
        while True:
            used[j0]=True;i0=p[j0];delta=None;j1=-1
            for j in range(1,n+1):
                if used[j]:continue
                a=A[i0-1][j-1]
                if a is not None:
                    t=a-u[i0]-v[j]
                    if m[j] is None or t<m[j]:m[j]=t;way[j]=j0
                if m[j] is not None and (delta is None or m[j]<delta):delta=m[j];j1=j
            if delta is None:raise ValueError('no necessary slot assignment')
            for j in range(n+1):
                if used[j]:u[p[j]]+=delta;v[j]-=delta
                elif m[j] is not None:m[j]-=delta
            j0=j1
            if not p[j0]:break
        while j0:
            j1=way[j0];p[j0]=p[j1];j0=j1
    assert sorted(p[1:])==list(range(1,n+1))
    ans=sum(A[p[i]-1][i-1]for i in range(1,n+1))
    assert ans==sum(u[1:])+sum(v[1:])==-v[0]
    assert all(a is None or a>=u[i]+v[j]for i,L in enumerate(A,1)for j,a in enumerate(L,1))
    return ans

def cost_exact(c):
    """Independent within-subset recurrence; return exact original minimum fee/word."""
    n=c.n;F=[None]*(1<<n);F[0]=(c.C0,())
    P=[0]*n
    for u,v in c.D:P[v]|=1<<u
    O=[0]*(1<<n)
    for s in range(1,len(F)):
        r=s&-s;j=r.bit_length()-1
        O[s]=O[s^r]+c.V[j][1]
    for S,r in enumerate(F):
        if r is None:continue
        k=S.bit_count()
        for u in idxbits((len(F)-1)^S):
            a,b=c.W[u]
            if not a<=k<=b or P[u]&~S:continue
            j=S|(1<<u);d=r[0]+O[S]*c.V[u][2]
            if F[j] is None or d<F[j][0]:F[j]=(d,r[1]+(u,))
    return F[-1]
