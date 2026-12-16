"""Exact T40 checks: signed inversion rank, activation, inverse, all true seam probabilities."""
from return_check import *
from itertools import product
import itertools
def shape(succ,start=0):
    n=len(succ);cycles=[];seen=set()
    for i in [start]+list(range(n)):
        if i in seen:continue
        c=[]
        while i not in seen:
            c.append(i);seen.add(i);i=succ[i]
        assert i==c[0]
        cycles.append(c)
    return cycles
def support(n,circles):
    # Each list is the local order in f=A^(-1)B, using positions of departure ports.
    labels=[];centers=[];ranges=[]
    for c in circles:
        lo=len(labels);labels+=c[1:];centers+=[c[0]]*(len(c)-1);ranges.append((lo,len(labels)))
    d=len(labels)
    U=[[F((t<=j)-(t<=c)) for j,c in zip(labels,centers)] for t in range(n+1)]
    M=[[F((centers[i]==centers[j] and j<=i)-(U[labels[i]][j]-U[centers[i]][j])) for j in range(d)] for i in range(d)]
    assert all(M[i][j]==-M[j][i] for i in range(d) for j in range(d))
    return U[1:],M,ranges
def successor(n,circles,ranges,chosen):
    f=list(range(n+1))
    for c,(l,r) in zip(circles,ranges):
        group=[c[0]]+[c[k-l+1] for k in range(l,r) if k in chosen]
        for i,j in zip(group,group[1:]+group[:1]):f[i]=j
    return [(t+1)%(n+1) for t in f]
def principal(A,a):return [[A[i][j] for j in a] for i in a]
def det_rank(A):
    n=len(A);a=[r[:] for r in A];k=0;d=F(1)
    for j in range(n):
        pos=next((i for i in range(k,n) if a[i][j]),None)
        if pos is None:continue
        if pos!=k:a[pos],a[k]=a[k],a[pos];d=-d
        d*=a[k][j]
        for i in range(k+1,n):
            if not a[i][j]:continue
            t=F(a[i][j],a[k][j])
            for h in range(j,n):a[i][h]-=a[k][h]*t
        k+=1
    return (d if k==n else 0),k
def order_diff(a):
    p={v:i for i,v in enumerate(a)}
    return [[int(p[j]<=p[i])-int(j<=i) for j in range(1,len(a))] for i in range(1,len(a))]
def minors(A,verify=False):
    n=len(A)
    def dot(row,x):return sum(a*b for a,b in zip(row,x,strict=True))
    G={(i,i-1):F(1) for i in range(n+1)}
    prev=[([],[]) for _ in range(n)]
    for i in range(n):G[i,i]=A[i][i]
    for w in range(1,n):
        cur=[]
        for i in range(n-w):
            j=i+w
            x=prev[i][0];y=prev[i+1][1]
            ai=A[i][i+1:j];aj=A[j][i+1:j]
            ar=(A[j][i]-dot(aj,x))/(A[j][j]-dot(aj,y))
            bl=(A[i][j]-dot(ai,y))/(A[i][i]-dot(ai,x))
            u=[p-ar*q for p,q in zip(x,y)]+[ar]
            v=[bl]+[q-bl*p for p,q in zip(x,y)]
            G[i,j]=G[i+1,j]*(A[i][i]-dot(A[i][i+1:j+1],u))
            assert G[i,j]>0
            if verify:
                assert G[i,j]==det_rank(principal(A,range(i,j+1)))[0]
                assert G[i,j]==G[i,j-1]*(A[j][j]-dot(A[j][i:j],v))
            cur.append((u,v))
        prev=cur
    return G
def expected(n,circles,w,verify=False):
    U,M,spans=support(n,circles);d=len(w)
    N=[r[:] for r in M]
    for i,x in enumerate(w):N[i][i]+=1/x
    K,z=inverse(N);z*=math.prod(w)
    H=[[K[i][j]/w[j] for j in range(d)] for i in range(d)]
    S=[[(K[i][j]-K[j][i])/2 for j in range(d)] for i in range(d)]
    delta=multiply(multiply(U,S),transpose(U)) if d else [[F(0)]*n for _ in range(n)]
    out=[[F(0)]*(n+1) for _ in range(n+1)]
    for c,(l,r) in zip(circles,spans):
        k=r-l;G=minors(principal(H,range(l,r)),verify)
        def gap(i,j):return G[i-1,j-1]
        u=c+[c[0]]
        for i in range(k+1):
            if i:out[u[i]][(u[i]+1)%(n+1)]+=gap(i,i)
            for j in range(i+1,k+2):
                hit=gap(i+1,j-1)
                if i:hit-=gap(i,j-1)
                if j<=k:hit-=gap(i+1,j)
                if i and j<=k:hit+=gap(i,j)
                out[u[i]][(u[j]+1)%(n+1)]+=hit
    assert all(sum(x)==1 and min(x)>=0 for x in out+transpose(out))
    return z,delta,out
def area(n,route,fn,P,O):
    V=list(zip(itertools.accumulate(P,initial=0),itertools.accumulate(O,initial=0)))
    def wedge(x,y):return x[0]*y[1]-x[1]*y[0]
    G=H=dx=dy=0
    for i in route:
        j=(fn[i]-1)%(n+1)
        x,y=V[i],V[j];e=y[0]-x[0],y[1]-x[1]
        G+=wedge(x,y);H+=wedge((dx,dy),e);dx+=e[0];dy+=e[1]
    def fee(a):
        cur=pay=0
        for i in a:
            if i:pay+=cur*P[i-1];cur+=O[i-1]
        return pay
    assert dx==dy==0 and G-H==2*(fee(route)-fee(range(n+1)))
def one_case(n,f,rng):
    circles=shape(f,rng.randrange(n+1))
    U,M,ranges=support(n,circles);k=len(M)
    w=[F(rng.randint(1,12),rng.randint(1,9)) for _ in M]
    P=[rng.randint(1,10000) for _ in range(n)];O=[rng.randint(0,50000) for _ in range(n)]
    delta=[[F(0)]*n for _ in range(n)];mass=F(0);count=0
    edges=[[F(0)]*(n+1) for _ in range(n+1)]
    for mask in range(1<<k):
        S=[i for i in range(k) if mask>>i&1]
        nxt=successor(n,circles,ranges,S);parts=shape(nxt);A=principal(M,S)
        det,rank=det_rank(A)
        assert det==int(len(parts)==1) and len(S)-rank==len(parts)-1
        if not det:continue
        count+=1;route=parts[0];Omega=order_diff(route)
        assert det_rank(Omega)[1]==len(S)
        area(n,route,nxt,P,O)
        if S:
            picked=[[r[i] for i in S] for r in U]
            assert multiply(multiply(picked,inverse(A)[0]),transpose(picked))==Omega
        t=math.prod(w[j] for j in S);mass+=t
        for i,j in enumerate(nxt):edges[i][j]+=t
        for i,row in enumerate(Omega):
            for j,v in enumerate(row):delta[i][j]+=v*t
    z,mat,marg=expected(n,circles,w,True)
    assert z==mass and [[v/z for v in a] for a in edges]==marg and [[v/z for v in a] for a in delta]==mat
    return dict(n=n,k=k,switches=1<<k,single=count,nontrivial=sum(len(v)>1 for v in circles))
if __name__=='__main__':
    rng=random.Random(962591);rows=[]
    for n in range(1,11):
        for t in range(28 if n<=5 else 13 if n<=8 else 7):
            f=list(range(n+1))
            if t==1:f=f[1:]+f[:1]
            if t>1:rng.shuffle(f)
            rows.append(dict(trial=t,**one_case(n,f,rng)))
        print(n,len(rows),sum(x['switches'] for x in rows),sum(x['single'] for x in rows),flush=True)
    write('star-small',rows)
