"""T78. Conditional two-piece reinsertion, with all unaffected windows retained.
All positions for task labels are 1-based. Block boundaries in the backbone are gaps 0..m.
"""
from lab import *
from bisect import bisect_left,bisect_right
from dataclasses import dataclass
from types import SimpleNamespace
@dataclass(frozen=True)
class Mass:
    C:int=0
    G:int=0
    R:int=0
    def __add__(a,b):return Mass(a.C+b.C,a.G+b.G,a.R+b.R)
    def __sub__(a,b):return Mass(a.C-b.C,a.G-b.G,a.R-b.R)
    def tilt(a,z):return math.exp(-a.C/z.B-a.R/500000)
    def raw(a,z):return a.G*a.tilt(z)
    def proxy(a,z):return a.G/z.g-a.C/z.B-a.R/500000
    def weight(a,z):return math.exp(a.proxy(z)/z.temp)
def fold(z,s):
    cost=u=h=r=0
    for i,j in zip([0]+s,s):
        cost+=u*z.p[j];u+=z.o[j];h+=z.w[i][j];r+=z.e[i][j]
    return Mass(z.base+cost,z.q+h,r)
def check(z,a):
    if len(set(a))!=z.n:return False
    pos=[0]*(z.n+1)
    for j,i in enumerate(a,1):
        if not z.l[i]<=j<=z.r[i]:return False
        pos[i]=j
    return all(pos[i]<pos[j] for i in a for j in z.suc[i])
def expand(S,X,Y,k,l):
    return S[:k]+X+S[k:l]+Y+S[l:]
def layer(z,S,X,Y):
    """Yield (reset, prefix, suffix, joint). Prefix may only be used at strictly later gaps."""
    n=z.n;m=len(S);d=len(X);f=len(Y)
    assert len(set(S+X+Y))==n and d and f
    pos=[0]*(n+1)
    for i,a in enumerate(S,1):pos[a]=i
    inx=set(X)
    if any(h in inx for y in Y for h in z.suc[y]):return
    def payload(T,prior):
        p=sum(z.p[i] for i in T);o=sum(z.o[i] for i in T)
        v=fold(z,T)-Mass(z.base,z.q)
        lo,hi=0,m
        for i,x in enumerate(T,1+prior):
            lo=max(lo,z.l[x]-i);hi=min(hi,z.r[x]-i)
            for a in z.pre[x]:
                if pos[a]:lo=max(lo,pos[a])
            for a in z.suc[x]:
                if pos[a]:hi=min(hi,pos[a]-1)
        return (p,o,v,T[0],T[-1],lo,hi)
    x=payload(X,0);y=payload(Y,d)
    # The X,Y internal order and the backbone are inherited from a legal root.
    sx=fold(z,S)+Mass(x[1]*y[0])
    o=0;p=sum(z.p[i] for i in S)
    def edge(i,j):return Mass(0,z.w[i][j],z.e[i][j])
    def window(i,add):return z.l[S[i-1]]<=i+add<=z.r[S[i-1]]
    end=min([i for i in range(1,m+1) if not window(i,0)]+[m+1])
    start=max([i for i in range(1,m+1) if not window(i,d+f)]+[0])
    for k in range(m+1):
        a=0 if not k else S[k-1];b=0 if k==m else S[k]
        if k:o+=z.o[a];p-=z.p[a]
        def at(h):
            px,ox,pay,u,v,lo,hi=h
            return pay+Mass(o*px+p*ox)+edge(a,u)+edge(v,b)-edge(a,b)
        first=at(x) if k<end and x[5]<=k<=x[6] else None
        last=sx+at(y) if k>=start and y[5]<=k<=y[6] else None
        together=None
        if first and last:
            together=first+last+edge(x[4],y[3])+edge(a,b)-edge(x[4],b)-edge(a,y[3])
        yield k>0 and not window(k,d),k,first,last,together
class Acc:
    def __init__(self,z,fn):
        self.z=z;self.fn=fn;self.c=0;self.weight=0.;self.total=0.;self.best=-math.inf
        self.act=None;self.linear=-math.inf;self.a1=None;self.joint=0.;self.hit=0
    def record(self,v,k,l):
        self.c+=1;self.weight+=v.weight(self.z);self.total+=v.raw(self.z)
        if k==l:self.joint+=v.weight(self.z);self.hit+=1
        self.keep(v,k,l)
    def keep(self,v,k,l):
        h=v.raw(self.z)
        if h>self.best:self.best=h;self.act=(k,l)
        if v.proxy(self.z)>self.linear:self.linear=v.proxy(self.z);self.a1=(k,l)
class Cell:
    """The envelope stores line parameters indirectly for small memory."""
    def __init__(self,z,keys):
        self.z=z;self.keys=keys;self.lines={};self.c=0;self.a=self.b=self.w=0.;self.linear=None
    def line(self,t,g):
        return (g+t[0].G)*t[0].tilt(self.z)
    def add(self,x):
        self.c+=1;w=x[0]
        self.a+=w.tilt(self.z);self.b+=w.raw(self.z);self.w+=w.weight(self.z)
        if not self.linear or w.proxy(self.z)>self.linear[0].proxy(self.z):self.linear=x
        if not self.keys:return
        l=0;r=len(self.keys)-1;i=1
        while True:
            if i not in self.lines:self.lines[i]=x;return
            y=self.lines[i];m=(l+r)//2
            def higher(h):return self.line(x,self.keys[h])>self.line(y,self.keys[h])
            if higher(m):
                self.lines[i]=x;x,y=y,x
            if l==r:return
            if higher(l):i=2*i;r=m
            elif higher(r):i=2*i+1;l=m+1
            else:return
    def report(self,out,b,j,full):
        if not self.c:return
        out.c+=self.c;out.total+=b.tilt(self.z)*(self.a*b.G+self.b)
        out.weight+=self.w*b.weight(self.z)
        v,k=self.linear;out.keep(v+b,k,j)
        if not full:return
        l=0;r=len(self.keys)-1;i=1
        while i in self.lines:
            v,k=self.lines[i];out.keep(v+b,k,j)
            if l==r:break
            m=(l+r)//2
            if b.G<=self.keys[m]:i=2*i;r=m
            else:i=2*i+1;l=m+1
def query(z,S,X,Y,hard=True,full=True):
    out=Acc(z,query)
    def split():
        block=[]
        for item in layer(z,S,X,Y):
            if item[0] and block:yield block;block=[]
            block.append(item)
        if block:yield block
    for block in split():
        keys=sorted({y.G for _,k,x,y,xy in block if y}) if full else []
        fee=sorted({x.C for _,k,x,y,xy in block if x}) if hard else [0]
        tree=[Cell(z,keys) for _ in range(len(fee)+1)]
        for _,k,x,y,together in block:
            if together and (not hard or together.C<=z.B):out.record(together,k,k)
            if y:
                i=bisect_right(fee,z.B-y.C) if hard else 1
                while i:
                    tree[i].report(out,y,k,full);i-=i&-i
            if x:
                i=bisect_left(fee,x.C)+1 if hard else 1
                while i<=len(fee):tree[i].add((x,k));i+=i&-i
    return out
def oracle(z,S,X,Y,hard=True):
    a=Acc(z,oracle)
    for k in range(len(S)+1):
        for l in range(k,len(S)+1):
            u=expand(S,X,Y,k,l)
            if not check(z,u):continue
            v=fold(z,u)
            if not hard or v.C<=z.B:a.record(v,k,l)
    return a
def exam(g,n,t):
    A=list(range(1,n+1));g.shuffle(A)
    o=[0]+[g.randrange(0,50001) for _ in A];p=[0]+[g.randrange(1,10001) for _ in A]
    l=[0]*(n+1);r=l.copy();pre=[[]for _ in l];suc=[[]for _ in l]
    for i,a in enumerate(A,1):
        l[a]=g.randint(1,i) if t&1 else 1;r[a]=g.randint(i,n) if t&1 else n
        for b in A[i:]:
            if t&2 and g.random()<2/n:suc[a].append(b);pre[b].append(a)
    def matrix(m):
        return [[g.randint(0,m) if i*j and i!=j else 0 for i in range(n+1)] for j in range(n+1)]
    z=SimpleNamespace(n=n,q=g.randint(0,100000*n),p=p,o=o,base=3*sum(p)+7*sum(o),w=matrix(100000),e=matrix(1000),pre=pre,suc=suc,l=l,r=r)
    old=fold(z,A);z.B=max(1,old.C+g.choice([0,0,old.C//3]));z.g=max(100000,old.G);z.temp=.11
    return z,A
def audit():
    g=random.Random(286417)
    records=[]
    for n in [2,3,4,5,7,10,16,24,39]:
        for t in range(24):
            z,a=exam(g,n,t)
            row=dict(n=n,t=t,queries=0,eligible=0,admitted=0,joined=0,clipped=0,changed=0,different=0,err=0.)
            for it in range(9):
                i,j=sorted(g.sample(range(n),2));d=1;f=1
                if it>3:d=g.randint(1,j-i);f=g.randint(1,n-j)
                S=a[:i]+a[i+d:j]+a[j+f:];X=a[i:i+d];Y=a[j:j+f]
                for x,y in [(X,Y),(Y,X)]:
                    u=0
                    for hard in [False,True]:
                        h=oracle(z,S,x,y,hard);p=query(z,S,x,y,hard);b=query(z,S,x,y,hard,False)
                        assert (h.c,h.hit)==(p.c,p.hit)==(b.c,b.hit)
                        for k in ['weight','joint','total','linear','best']:
                            for q in [p,b] if k!='best' else [p]:
                                v=getattr(q,k);w=getattr(h,k);err=0 if v==w else abs(v-w)/max(1.,abs(w))
                                row['err']=max(err,row['err'])
                                assert err<1.e-11,(n,t,i,j,d,f,hard,k,v,w)
                        for k in ['act','a1']:
                            if getattr(p,k):assert check(z,expand(S,x,y,*getattr(p,k)))
                        row['queries']+=1
                        if not hard:u=h.c;row['eligible']+=u;unconstrained=h.best
                        else:
                            row['admitted']+=h.c;row['joined']+=h.hit
                            row['clipped']+=h.c!=u;row['changed']+=h.best!=unconstrained
                            if h.c:row['different']+=abs(h.best-fold(z,expand(S,x,y,*p.a1)).raw(z))>1.e-8
            records.append(row)
    write(HERE/'evidence/t78-exact.csv',records)
    print({k:sum(x[k] for x in records) for k in list(records[0])[2:-1]},max(x['err'] for x in records))
if __name__=='__main__':audit()
