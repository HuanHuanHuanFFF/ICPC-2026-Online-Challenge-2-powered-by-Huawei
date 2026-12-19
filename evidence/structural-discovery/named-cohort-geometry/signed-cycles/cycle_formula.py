"""Native two-parent moving-word geometry as 2-CNF. No noncrossing hypothesis.
Every model directly emits the original labelled permutation. 0-based ranks.
"""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from two_parent import donor_cycles
from bisect import bisect_left,bisect_right
from collections import deque

class TwoSat:
 def __init__(self,n):self.n=n;self.cs=set()
 def add(self,a,b=None):
    if b is None:b=a
    if a==(b^1):return
    self.cs.add((min(a,b),max(a,b)))
 def arrow(self,a,b):self.add(a^1,b)
 def graph(self,pins=()):
    m=2*self.n;g=[[] for _ in range(m)];r=[[] for _ in range(m)]
    for a,b in list(self.cs)+[(x,x) for x in pins]:
        for i,j in ((a^1,b),(b^1,a)):g[i].append(j);r[j].append(i)
    return g,r
 def analysis(self,pins=(),reach=False):
    g,rev=self.graph(pins);n=len(g);seen=bytearray(n);finish=[]
    for root in range(n):
        if seen[root]:continue
        seen[root]=1;todo=[(root,0)]
        while todo:
            u,ix=todo[-1]
            if ix==len(g[u]):finish.append(u);todo.pop();continue
            v=g[u][ix];todo[-1]=(u,ix+1)
            if not seen[v]:seen[v]=1;todo.append((v,0))
    comp=[-1]*n;num=0
    for u in reversed(finish):
        if comp[u]>=0:continue
        stack=[u];comp[u]=num
        while stack:
            v=stack.pop()
            for x in rev[v]:
                if comp[x]<0:comp[x]=num;stack.append(x)
        num+=1
    if any(comp[i]==comp[i^1] for i in range(0,n,2)):return None
    shape=[comp[2*i]<comp[2*i+1] for i in range(self.n)]
    assert self.accept(shape) and all(shape[u//2]==bool(u&1) for u in pins)
    if not reach:return shape
    adj=[set() for _ in range(num)]
    for u,row in enumerate(g):
        for v in row:
            a,b=comp[u],comp[v]
            if a!=b:assert a<b;adj[a].add(b)
    R=[1<<i for i in range(num)]
    for a in reversed(range(num)):
        for b in adj[a]:R[a]|=R[b]
    return shape,comp,R
 def accept(self,model):
    return len(model)==self.n and all(model[a//2]==bool(a&1) or model[b//2]==bool(b&1) for a,b in self.cs)

class CycleGeometry:
 def __init__(self,w,e,words,A,B):
    self.w=tuple(w);self.e=tuple(e);self.W=tuple(tuple(x) for x in words);self.A=tuple(A);self.B=tuple(B);self.n=len(w);self.g=len(words)
    self.seq,self.types,self.langs=donor_cycles(A,B,words);self.c=len(self.seq)
    self.flat=M=tuple(u for b in self.W for u in b);marks={v:i for i,b in enumerate(self.W) for v in b};pmark={v:i for i,v in enumerate(M)}
    self.E0=tuple(v for v in A if v not in marks);self.E1=tuple(v for v in B if v not in marks)
    self.T=[0]
    for b in self.W:self.T.append(self.T[-1]+len(b))
    self.cv={t:i+1 for i,t in enumerate(t for t,s in self.langs.items() if len(s)==2)};self.k=len(self.cv)
    self.sat=F=TwoSat(1+self.k+self.c*self.g);F.add(1)
    self.port=[];self.place={v:[] for v in self.E0}
    for i,(t,u,v) in enumerate(zip(self.seq,self.E0,self.E1)):
        if u==v:self.place[u].append((i,1));self.port.append(None)
        else:
            q=self.cv[t];self.place[u].append((i,2*q));self.place[v].append((i,2*q+1));self.port.append(q)
    for i in range(self.c):
        for b in range(1,self.g+1):
            F.arrow(self.P(i,b),self.P(i+1,b))
            if b<self.g:F.arrow(self.P(i,b+1),self.P(i,b))
    for b,seq in enumerate(self.W):
        a=max([0]+[w[v][0]-j-self.T[b] for j,v in enumerate(seq)])
        z=min([self.c]+[w[v][1]-j-self.T[b] for j,v in enumerate(seq)])
        if a>z:F.add(0);continue
        F.add(self.P(a-1,b+1)^1);F.add(self.P(z,b+1))
    lo=[0]*self.n;hi=[self.g]*self.n
    for u,v in e:
        if u in marks and v in marks:
            if pmark[u]>=pmark[v]:F.add(0)
        elif u in marks:lo[v]=max(lo[v],marks[u]+1)
        elif v in marks:hi[u]=min(hi[u],marks[v])
        else:
            for i,lu in self.place[u]:
                for j,lv in self.place[v]:
                    if i>=j:F.add(lu^1,lv^1)
    for v in self.E0:
        for i,cond in self.place[v]:
            l=max(lo[v],bisect_left(self.T,w[v][0]-i));r=min(hi[v],bisect_right(self.T,w[v][1]-i)-1)
            if l>r:F.add(cond^1);continue
            F.arrow(cond,self.P(i,l));F.arrow(cond,self.P(i,r+1)^1)
    self._cached=None
 def P(self,i,b):
    if b<=0:return 1
    if b>self.g:return 0
    if i<0:return 0
    if i>=self.c:return 1
    return 2*(1+self.k+i*self.g+b-1)+1
 def clock_pins(self,b,s):
    x=s-self.T[b]
    if x<0 or x>self.c:return (0,)
    return self.P(x,b+1),self.P(x-1,b+1)^1
 def all_pins(self,starts):
    return [v for b,s in enumerate(starts) for v in self.clock_pins(b,s)]
 def all_threshold_values(self,starts):
    X=[s-self.T[b] for b,s in enumerate(starts)]
    if len(X)!=self.g or any(x<0 or x>self.c for x in X) or any(x>y for x,y in zip(X,X[1:])):return [0]
    return [self.P(i,b+1)^(0 if x<=i else 1) for i in range(self.c) for b,x in enumerate(X)]
 def witness(self,model):
    if not self.sat.accept(model):return None
    ext=[self.E1[i] if v is not None and model[v] else self.E0[i] for i,v in enumerate(self.port)]
    X=[next((i for i in range(self.c) if model[self.P(i,b)//2]),self.c) for b in range(1,self.g+1)]
    pi=[];j=0
    for i in range(self.c+1):
        while j<self.g and X[j]==i:pi.extend(self.W[j]);j+=1
        if i<self.c:pi.append(ext[i])
    pos={v:i for i,v in enumerate(pi)}
    if len(pos)!=self.n or any(not l<=pos[v]<=r for v,(l,r) in enumerate(self.w)) or any(pos[u]>=pos[v] for u,v in self.e):raise AssertionError("2-SAT certificate violates native data")
    return tuple(pi),tuple(x+self.T[j] for j,x in enumerate(X))
 def decode(self,pi):
    if len(pi)!=self.n or set(pi)!=set(range(self.n)):return None
    pos={v:i for i,v in enumerate(pi)};ext=[v for v in pi if v in self.types]
    X=[pos[seq[0]]-self.T[j] for j,seq in enumerate(self.W)]
    if any(tuple(pi[pos[seq[0]]:pos[seq[0]]+len(seq)])!=seq for seq in self.W):return None
    if any(a>b for a,b in zip(X,X[1:])):return None
    model=[False]*self.sat.n;model[0]=True;setbits={}
    for i,(a,b,u,v) in enumerate(zip(self.E0,self.E1,ext,self.port)):
        if u not in (a,b):return None
        if v is not None:
            bit=u==b
            if v in setbits and setbits[v]!=bit:return None
            model[v]=bit;setbits[v]=bit
    for i in range(self.c):
        for j,x in enumerate(X):model[self.P(i,j+1)//2]=x<=i
    return model if self.sat.accept(model) and self.witness(model)[0]==tuple(pi) else None
 def pin_core(self,grouped):
    if self._cached is None:self._cached=self.sat.analysis(reach=True)
    if self._cached is None:return ()
    _,C,R=self._cached
    pins=[(k,v) for k,ls in enumerate(grouped) for v in ls]
    for i,a in pins:
        for j,b in pins:
            if (R[C[a]]>>C[b^1])&1:return (i,) if i==j else tuple(sorted((i,j)))
    return None
