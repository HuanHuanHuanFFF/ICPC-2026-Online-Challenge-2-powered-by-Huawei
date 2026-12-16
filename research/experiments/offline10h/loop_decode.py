"""T41. Exact rational conditional expectation on a finite, time-homogeneous walk.

Tests use small integer weights, a common denominator per row, and an absorbing 0.
No oracle permutation is passed to the decoder. The polynomial minorant uses a
finite rational tangent for a reproducible sign check.
"""
from return_check import *
from types import SimpleNamespace
Z=(0,)*12
def begin(z):
    d=z.Q;c=z.base
    return (1,d,0,0,c,0,0,c*c,0,0,d*c,0)
def plus(a,b,k):
    return tuple(x+k*y for x,y in zip(a,b))
def advance(z,v,i,j,blocked):
    m,d,o,e,c,oo,oc,cc,do,de,dc,bad=v
    l=z.O[j];p=z.P[j];s=z.S[i][j];r=z.R[i][j]
    return (m,d+s*m,o+l*m,e+r*m,c+p*o,oo+2*l*o+l*l*m,
            oc+p*oo+l*c+l*p*o,cc+2*p*oc+p*p*oo,
            do+s*o+l*d+s*l*m,de+s*e+r*d+s*r*m,
            dc+s*c+p*do+p*s*o,bad+blocked*m)
def direct(z,path,ban):
    d=z.Q+sum(z.S[i][j] for i,j in zip(path,path[1:]))
    e=sum(z.R[i][j] for i,j in zip(path,path[1:]))
    c=z.base+sum(z.O[i]*z.P[j] for k,i in enumerate(path) for j in path[k+1:])
    o=sum(z.O[i] for i in path)
    b=sum(ban[i][t] for t,i in enumerate(path,1))
    return (1,d,o,e,c,o*o,o*c,c*c,d*o,d*e,d*c,b)
def actual(z,path):
    if len(set(path))!=z.n:return 0.
    idx={x:i for i,x in enumerate(path,1)}
    if any(not z.lo[x]<=idx[x]<=z.hi[x] for x in path) or any(idx[x]>=idx[y] for x,y in z.edges):return 0.
    v=direct(z,path,[[0]*(z.n+1)]*(z.n+1))
    if v[4]>z.B:return 0.
    return (v[1]/z.U)*math.exp(-v[4]/z.B-v[3]/500000)
def marks(z,X):
    # Replace each input precedence by one sufficient separator. Use the least
    # costly such separator under the observed complete-length positional law.
    n=z.n;a=[int(i==0) for i in range(n+1)];l=[None]
    for t in range(n):
        a=[0]+[sum(k*r[j] for k,r in zip(a,X)) for j in range(1,n+1)]
        l.append(a)
    b=[r[0] for r in X];u=[[0]*(n+1) for _ in range(n+1)]
    for t in range(n,0,-1):
        for i in range(1,n+1):u[i][t]=l[t][i]*b[i]
        b=[0]+[sum(X[i][j]*b[j] for j in range(1,n+1)) for i in range(1,n+1)]
    lo=z.lo[:];hi=z.hi[:]
    for i,j in z.edges:
        cut=min(range(1,n+1),key=lambda k:sum(u[i][k+1:])+sum(u[j][:k]))
        hi[i]=min(hi[i],cut);lo[j]=max(lo[j],cut)
    return [[int(t<lo[i] or t>hi[i]) for t in range(n+1)] for i in range(n+1)]
def fixed(z,v,T):
    n=z.n;budget=z.B;allmass=T**(n+1)
    threshold=F(n-1,n)**n
    tax=threshold/(1-threshold)
    # The tangent of the convex function max(0,1-y/k)^k lies below exp(-y).
    price=F(v[10],budget)+F(v[9],500000)
    center=F(max(0,min(4000,round(1000*price/v[1]))),1000) if v[1] else F(0)
    k=32;h=1-center/k
    assert h>0
    derivative=h**(k-1)/z.U
    constant=(h**k+center*h**(k-1))/z.U
    if v[0] and v[4]<v[0]*(budget+1):
        avg=F(v[4],v[0]);variance=F(v[7],v[0])-avg*avg
        assert variance>=0
        cut=avg-variance/(budget+1-avg)
        def over(w):return (w[7]-2*cut*w[4]+w[0]*cut*cut)/(budget+1-cut)**2
    else:
        def over(w):return F(w[0])
    def surplus(w,mass):
        signal=constant*w[1]-derivative*(F(w[10],budget)+F(w[9],500000))
        return (signal-w[11]-over(w)+tax*w[0])/allmass-tax*mass
    return surplus
class Decoder:
    def __init__(self,z,P,T):
        self.z=z;self.P=P;self.n=n=z.n;self.T=T
        assert all(sum(r)==T and min(r)>=0 for r in P)
        self.W=[[F(y,T) for y in r[1:]] for r in P[1:]]
        self.ids=tuple(range(1,n+1));self.ban=marks(z,P)
        self.cache={}
        self.N,self.det=self.green(self.ids)
        self.initial=self.moments(())
        self.gain=fixed(z,self.initial,T)
    def green(self,v):
        if v not in self.cache:self.cache[v]=green(self.W,v)
        return self.cache[v]
    def mass(self,q,stop=False):
        if not q:return F(self.P[0][0],self.T) if stop else F(1)
        a=F(1);t=0
        for y in q:
            a*=F(self.P[t][y],self.T);t=y
        D=tuple(y for y in self.ids if y not in q)
        N,det=self.green(D)
        tail=F(self.P[t][0],self.T)
        if not stop:
            for i,u in enumerate(D):
                tail+=F(self.P[t][u],self.T)*sum(N[i][j]*F(self.P[w][0],self.T) for j,w in enumerate(D))
        return a*tail*det/self.det
    def moments(self,q,stop=False):
        if stop and not q:return Z
        states={(0,0):begin(self.z)}
        for t in self.ids:
            new={}
            for (k,i),v in states.items():
                for j in self.ids:
                    w=self.P[i][j]
                    if not w or (q and not k and j!=q[0]) or j in q[:k-1] and k:continue
                    y=advance(self.z,v,i,j,self.ban[j][t])
                    def put(r):
                        key=(r,j);new[key]=plus(new.get(key,Z),y,w)
                    if k==0 and q:put(1)
                    else:
                        put(k)
                        if k<len(q) and i==q[k-1] and j==q[k]:put(k+1)
            states=new
        v=Z
        for (k,i),x in states.items():
            if k==len(q) and (not stop or i==q[-1]):v=plus(v,x,self.P[i][0])
        return v
    def solve(self,score=True):
        def test(q):
            m=self.mass(q);p=self.moments(q)
            if score:return self.gain(p,m),m
            return F(p[0],self.T**(self.n+1))-m*F(self.n-1,self.n)**self.n,m
        q=();root,weight=test(q)
        if root<=0:return root,()
        low=root
        while len(q)<self.n:
            tail=q[-1] if q else 0
            cand=[]
            for j in self.ids:
                if j in q or not self.P[tail][j]:continue
                v,m=test(q+(j,))
                if m:cand.append((v/m,j))
            low2,y=max(cand)
            assert low2>=low>0,(q,low,low2)
            low=low2;q=q+(y,)
        assert self.P[q[-1]][0]>0
        if score:assert actual(self.z,q)+1.e-12>=float(root)>0
        return root,q
def instance(rng,n,trial):
    x=range(1,n+1)
    T=100;P=[[0]*(n+1) for _ in range(n+1)]
    base=rng.sample(list(x),n)
    edges=[]
    for i,j in zip([0]+base,base+[0]):P[i][j]=T
    if trial==0:pass
    elif trial in [1,2,3]:
        i=base[-1];j=base[0]
        d=[0,51,61,21][trial];P[i][0]-=d;P[i][j]+=d
    else:
        for i in range(n+1):
            j=P[i].index(T)
            for _ in range(2):
                w=rng.randrange((trial-3)*7+1)
                k=rng.choice([s for s in range(n+1) if s!=i])
                w=min(P[i][j]-1,w)
                P[i][k]+=w;P[i][j]-=w
    z=SimpleNamespace(n=n,Q=50000*n,O=[0]+[rng.randrange(50001) for i in x],P=[0]+[rng.randrange(1,10001) for i in x],
        base=10000000,S=[[0]*(n+1)]+[[0]+[rng.randrange(100001) for j in x] for i in x],
        R=[[0]*(n+1)]+[[0]+[rng.randrange(1001) for j in x] for i in x],
        lo=[1]*(n+1),hi=[n]*(n+1),edges=edges,B=10**15)
    z.U=z.Q+(n-1)*100000
    if trial in [1,2]:
        for i,j in zip(base,base[1:]):z.S[i][j]=100000;z.R[i][j]=0
    if trial>=3:
        for a,i in enumerate(base,1):
            z.lo[i]=rng.randrange(1,a+1);z.hi[i]=rng.randrange(a,n+1)
            for j in base[a:]:
                if rng.random()<.25:edges.append((i,j))
        if trial%2:
            z.B=direct(z,base,[[0]*(n+1)]*(n+1))[4]
    return z,P,T
def check(z,P,T):
    m=Decoder(z,P,T);raw=raw_paths(z.n,P);g=collections.defaultdict(lambda:Z)
    for path,w in raw.items():
        q=erase(path);v=direct(z,path,m.ban)
        for j in range(len(q)+1):g[q[:j]]=plus(g[q[:j]],v,w)
    assert m.initial==g[()]
    # Verify the full cell partition and every nonempty finite-length edge.
    def recurse(q):
        count=1;mass=m.mass(q);part=m.mass(q,True)
        assert m.moments(q)==g[q]
        if len(q)<z.n:
            pure=m.moments(q,True)
            assert m.gain(pure,part)<=0
            for y in m.ids:
                if y in q or not P[q[-1] if q else 0][y]:continue
                c=q+(y,);child=m.mass(c)
                if child:count+=recurse(c);part+=child
        assert mass==part and mass>0
        return count
    branches=recurse(())
    opt=max(actual(z,u) for u in permutations(m.ids))
    lower,order=m.solve()
    h0,chain=m.solve(False)
    assert opt>=float(lower)-1.e-12
    return dict(n=z.n,branches=branches,words=len(raw),h=m.initial[0]/T**(z.n+1),can=int(h0>0),lower=float(lower),positive=int(lower>0),decoded=actual(z,order) if order else 0.,opt=opt,turns=' '.join(map(str,order)))
def main():
    r=random.Random(41257521);out=[]
    for n in range(2,8):
        for trial in range(11):
            z,P,T=instance(r,n,trial)
            out.append(dict(trial=trial,**check(z,P,T)))
        print(n,len(out),sum(x['positive'] for x in out),flush=True)
    write('loop-decoder',out)
    print(len(out),sum(x['words'] for x in out),sum(x['branches'] for x in out),sum(x['can'] for x in out),sum(x['positive'] for x in out))
if __name__=='__main__':main()
