#!/usr/bin/env python3
"""Post-reset reconstruction of the exact CF2291A math verifier; not original raw panel data."""
from dataclasses import dataclass
from fractions import Fraction
from itertools import permutations
from collections import deque
from pathlib import Path
import argparse,hashlib,json,math,random

def milli(x):
    p,d=x.split(b'.',1) if b'.' in x else (x,b'')
    assert len(d)<=3
    return 1000*int(p)+int(d.ljust(3,b'0'))
def fix(i):return f'{i//1000}.{i%1000:03d}'
def sha(b):return hashlib.sha256(b).hexdigest()
@dataclass
class Case:
    n:int
    L:int
    B:int
    V:tuple  # (Q_milli, O, p, q)
    S:tuple
    R:tuple
    D:tuple  # index 0
    W:tuple  # index 0, inclusive
    @classmethod
    def from_bytes(cls,raw):
        a=iter(raw.split());d=lambda:int(next(a));m=lambda:milli(next(a))
        n,L,B=d(),d(),d()
        assert 1<=n<=500 and 1<=L<=200000 and 1<=B<=10**15
        V=tuple((m(),d(),d(),d())for _ in range(n))
        assert all(0<=g<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for g,o,p,q in V)
        S=tuple(tuple(m()for _ in range(n))for _ in range(n))
        R=tuple(tuple(m()for _ in range(n))for _ in range(n))
        assert all(0<=s<=100000 for v in S for s in v) and all(0<=r<=1000 for v in R for r in v)
        z=d();assert 0<=z<=5000
        D=tuple((d()-1,d()-1)for _ in range(z))
        W=tuple((d()-1,d()-1)for _ in range(n))
        assert all(0<=l<=r<n for l,r in W)
        assert len(set(D))==z and all(0<=u<n and 0<=v<n and u!=v for u,v in D)
        assert next(a,None) is None
        return cls(n,L,B,V,S,R,D,W)
    def to_bytes(self):
        data=[f'{self.n} {self.L} {self.B}']
        data+=[' '.join([fix(g),str(a),str(b),str(q)])for g,a,b,q in self.V]
        data+=[' '.join(map(fix,row))for mat in (self.S,self.R)for row in mat]
        data.append(str(len(self.D)));data.extend(f'{a+1} {b+1}'for a,b in self.D)
        data.extend(f'{l+1} {r+1}'for l,r in self.W)
        return ('\n'.join(data)+'\n').encode()
    @property
    def C0(self):return self.L*sum(v[2]for v in self.V)+sum(v[1]*v[3]for v in self.V)
    @property
    def Q(self):return sum(v[0]for v in self.V)
    def score(self,w):
        assert len(w)==self.n and set(w)==set(range(self.n))
        pos=[0]*self.n
        for i,v in enumerate(w):pos[v]=i
        geo=all(l<=pos[v]<=r for v,(l,r) in enumerate(self.W)) and all(pos[u]<pos[v]for u,v in self.D)
        L=self.L;C=0;H=self.Q;R=0;last=None
        for u in w:
            _,o,p,q=self.V[u];C+=L*p+q*o;L+=o
            if last is not None:H+=self.S[last][u];R+=self.R[last][u]
            last=u
        valid=geo and C<=self.B;norm=self.Q+100000*(self.n-1)
        S=100*(H/norm if norm else 1)*math.exp(-C/self.B-R/500000)if valid else 0
        return dict(geometric=geo,valid=valid,C=C,H=H,R=R,points=S)
def idxbits(m):
    while m:
        q=m&-m;m-=q
        yield q.bit_length()-1
class Invoice:
    def __init__(self,c):
        self.c=c;n=c.n;self.n=n;self.o=[x[1]for x in c.V];self.p=[x[2]for x in c.V]
        self.rho=[Fraction(a,b)for a,b in zip(self.o,self.p)]
        self.delta=[[max(0,self.o[i]*self.p[j]-self.o[j]*self.p[i]) for j in range(n)]for i in range(n)]
        self.l,self.r,self.suc,self.pred=self.geom()
        self.allow=[0]*n;self.allow_in=[0]*n
        for i in range(n):
            for j in range(n):
                if i==j or self.prec(j,i) or (self.suc[i]&self.pred[j]):continue
                if max(self.l[i],self.l[j]-1)>min(self.r[i],self.r[j]-1):continue
                self.allow[i]|=1<<j;self.allow_in[j]|=1<<i
        self.Cs=c.C0+sum(min(self.o[i]*self.p[j],self.o[j]*self.p[i])for i in range(n)for j in range(i))
        self.Cf=self.Cs+sum(self.delta[i][j]for i in range(n)for j in idxbits(self.suc[i]))
        self.de=[[w if not self.prec(i,j) else 0 for j,w in enumerate(row)]for i,row in enumerate(self.delta)]
    def geom(self):
        n=self.n;c=self.c;l=[a for a,b in c.W];r=[b for a,b in c.W]
        A=[[]for _ in range(n)];I=[0]*n
        for u,v in c.D:A[u].append(v);I[v]+=1
        Q=deque(u for u in range(n)if I[u]==0);T=[]
        while Q:
            u=Q.popleft();T.append(u)
            for v in A[u]:
                l[v]=max(l[v],l[u]+1);I[v]-=1
                if I[v]==0:Q.append(v)
        assert len(T)==n
        for u in T[::-1]:
            for v in A[u]:r[u]=min(r[u],r[v]-1)
        assert all(a<=b for a,b in zip(l,r))
        S=[sum(1<<v for v in range(n) if r[u]<l[v])for u in range(n)]
        for u,v in c.D:S[u]|=1<<v
        for v in range(n):
            for u in range(n):
                if S[u]>>v&1:S[u]|=S[v]
        assert not any(S[u]>>u&1 for u in range(n))
        P=[0]*n
        for u in range(n):
            for v in idxbits(S[u]):P[v]|=1<<u
        return l,r,S,P
    def prec(self,u,v):return bool(self.suc[u]>>v&1)
    def active(self):
        n=self.n
        low=[sum(1<<k for k in range(n)if self.rho[k]<self.rho[j])for j in range(n)]
        high=[sum(1<<k for k in range(n)if self.rho[k]>self.rho[j])for j in range(n)]
        lo=[(self.pred[j]|(low[j]&~self.suc[j]))&~(1<<j) for j in range(n)]
        hi=[(self.suc[i]|(high[i]&~self.pred[i]))&~(1<<i) for i in range(n)]
        d={}
        for i in range(n):
            for j in range(n):
                v=self.de[i][j]
                if v==0 or self.prec(j,i):continue
                age=bool(self.allow[i]>>j&1)
                a=(bool(self.allow_in[i]&lo[j]), bool(self.allow[i]&lo[j]) or age,
                   bool(self.allow_in[j]&hi[i]) or age,bool(self.allow[j]&hi[i]))
                k=sum(a)
                if k:d[i,j]=tuple((12//k)*v if q else 0 for q in a)
        return d
    def quotes(self,mode=False):
        n=self.n
        dec=self.active()if mode else None
        zij=lambda i,j: dec.get((i,j),(0,0,0,0))if mode else (self.de[i][j],)*4
        value={}
        for i in range(n):
            for j in idxbits(self.allow[i]):
                A=zij(i,j);w=A[1]+A[2]
                for z in range(n):
                    if z in (i,j):continue
                    sides=[]
                    if not(self.prec(i,z)or self.prec(j,z)):sides.append(zij(z,i)[3]+zij(z,j)[2])
                    if not(self.prec(z,i)or self.prec(z,j)):sides.append(zij(i,z)[1]+zij(j,z)[0])
                    assert sides
                    w+=min(sides)
                value[i,j]=w
        return value,12 if mode else 4
    def exact_token(self,w):
        a=[(self.o[u],self.p[v])for u,v in zip(w,w[1:])]
        def native(z):return self.c.C0+sum(h*p for i,(h,q)in enumerate(z)for o,p in z[i:])
        b=sorted(a,key=lambda q:Fraction(*q))
        return native(a),native(b)
    def pair_lower(self,w):
        E=list(zip(w,w[1:]));D=self.de
        return self.Cf+sum(D[i][j]for i,j in E)+sum(min(D[u][z],D[y][v])for i,(u,v) in enumerate(E)for y,z in E[i+1:])
    def band_lower(self,w):
        # All exact raw rational ratio/weight cells. The original fast implementation used a fixed quantile grid.
        e=list(zip(w,w[1:]));rs=sorted(set(self.rho));p=self.p;b=Fraction(self.Cf)
        for top,bot in zip(rs[1:],rs):
            H={i for i,a in enumerate(self.rho)if a>=top};L={i for i,a in enumerate(self.rho)if a<=bot}
            d=[(i,j)for i,j in e if i in H and j in L]
            u=[(j,i)for i,j in e if j in H and i in L]
            a0=sorted({0,*[p[i]for i in H]});b0=sorted({0,*[p[i]for i in L]})
            for ai,aj in zip(a0,a0[1:]):
                for bi,bj in zip(b0,b0[1:]):
                    cost=lambda z:sum(p[i]>=aj and p[j]>=bj for i,j in z)
                    h=cost(d);l=cost(u);m=cost((i,j)for i in H for j in L if self.prec(i,j))
                    t=max(0,h*(h+1)//2-m,l*(l-1)//2-m)
                    b+=(top-bot)*(aj-ai)*(bj-bi)*t
        return b
def inp_misorder():
    n=4;V=tuple((100000,a,b,1)for a,b in [(1,19),(3,10),(4,3),(18,1)])
    S=tuple((0,)*n for i in range(n))
    return Case(n,1,808,V,S,S,(),((0,3),)*n)
def audit():
    rng=random.Random(882947001);total=legal=hard=raised=0
    for it in range(27):
        n=3+it%4;a=list(range(n));rng.shuffle(a);pos={v:i for i,v in enumerate(a)}
        V=tuple((rng.randrange(10001),rng.randrange(20),rng.randrange(1,18),rng.randrange(1,9))for _ in a)
        S=tuple(tuple(rng.randrange(100001)for _ in a)for _ in a);R=tuple(tuple(rng.randrange(1001)for _ in a)for _ in a)
        D=tuple((u,v)for u in a for v in a if pos[u]<pos[v]and rng.randrange(6)==0)
        W=tuple((0,n-1)if it%4<2 else (rng.randrange(pos[v]+1),rng.randrange(pos[v],n)) for v in range(n))
        c=Case(n,1,10**12,V,S,R,D,W);B=c.score(a)['C']+[0,1,100,10000][it%4]
        c=Case(n,1,B,V,S,R,D,W);assert c==Case.from_bytes(c.to_bytes())
        g=Invoice(c);U,s=g.quotes();A,t=g.quotes(True)
        for edge,v in U.items():assert A[edge]*s>=v*t
        raised+=sum(A[e]*s>v*t for e,v in U.items())
        for w in permutations(range(n)):
            total+=1;p=c.score(w)
            if not p['geometric']:continue
            legal+=1;hard+=p['valid'];E=list(zip(w,w[1:]))
            first,lo=g.exact_token(w);assert first==p['C']>=max(lo,g.pair_lower(w))
            assert p['C']>=g.band_lower(w)
            assert s*g.Cf+sum(U[e]for e in E)<=s*p['C']
            assert t*g.Cf+sum(A[e]for e in E)<=t*p['C']
    c=inp_misorder();g=Invoice(c);U,s=g.quotes();w0=(2,0,3,1);w1=(3,2,1,0)
    def f(w):return Fraction(g.Cf)+Fraction(sum(U[e]for e in zip(w,w[1:])),s)
    a,b=c.score(w0),c.score(w1)
    assert f(w0)==Fraction(1015,4) and f(w1)==153 and a['C']==370 and b['C']==808 and a['points']>b['points']
    return dict(recovered_small_only=True,new_independent_input_count=27,literal_words=total,geo=legal,hard=hard,active_strict_edges=raised,
          native4_fixture_sha=sha(c.to_bytes()),native4_ledger=[a,b],native4_quotes=[str(f(w0)),str(f(w1))])
def main():
    a=argparse.ArgumentParser();a.add_argument('--emit-misorder',type=Path);v=a.parse_args()
    if v.emit_misorder:v.emit_misorder.write_bytes(inp_misorder().to_bytes())
    print(json.dumps(audit(),indent=2))
if __name__=='__main__':main()
