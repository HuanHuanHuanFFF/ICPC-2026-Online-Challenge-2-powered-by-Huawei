"""T68. Rational forced-head formula and exhaustive integer single-chord accounting."""
from dispersion import *
def merged(opts,a,b):
    ans=collections.defaultdict(int)
    for p,w in opts.items():
        c=shape(p)
        if len(c)!=2 or (a in c[0])==(b in c[0]):continue
        t=p.index(b);r=change(p,a,t)
        assert r[a]==b and len(shape(r))==1
        ans[r]+=w
    return ans
def matrix_test(n,rep,opts,rng):
    z,r,h,one,tri,_=inspect(n,opts)
    v=range(n+1);ok=skip=positive=0
    p=[0]+[rng.randint(1,10) for _ in range(n)]
    o=[0]+[rng.randint(0,25) for _ in range(n)]
    for i,j in itertools.permutations(v,2):
        q=merged(opts,i,j);t=h[i][i]+h[j][j]-2*h[i][j]
        assert sum(q.values())==z*t
        if not t:skip+=1;continue
        ok+=1
        x=[r[j][k]-r[i][k]-int(j==k and j!=0)+int(not j and k!=0) for k in v]
        y=[h[k][j]-h[k][i] for k in v]
        r1=scale(n,lambda u,w:r[u][w]+(x[u]*y[w]-y[u]*x[w])/t)
        h1=scale(n,lambda u,w:h[u][w]+(x[u]*x[w]-y[u]*y[w])/t)
        z1,R,H,l,tri2,_=inspect(n,q)
        assert z1==z*t and R==r1 and len(tri2)==0
        mu=dot(p,mul(r1,o))
        assert sum(a*scalar(p,o,b) for a,b in l)==z1*mu
        var=sum(a*(scalar(p,o,b)-mu)**2 for a,b in l)/z1
        ub=dot(p,mul(h1,p))*dot(o,mul(h1,o))-dot(p,mul(h1,o))**2
        assert var<=ub
        positive+=var>0
        # Retain the inserted virtual task. The truncated two-component kernel
        # generally differs from H for the supported single paths alone.
        ext={}
        for f,w in opts.items():
            y=list(f)+[j];y[f.index(j)]=n+1;y[i],y[n+1]=y[n+1],y[i]
            ext[tuple(y)]=w
        t0,g,b0,*_=inspect(n+1,ext)
        assert t0==z1 and all(g[u][w]==r1[u][w] and b0[u][w]==h1[u][w] for u in v for w in v)
    return dict(n=n,rep=rep,perms=len(opts),ok=ok,no_arc=skip,var=positive)
def det(a,b):return a[0]*b[1]-a[1]*b[0]
def sub(a,b):return a[0]-b[0],a[1]-b[1]
def chord_test(n,rep,rng):
    N=n+1;v=range(N)
    p=[0]+[rng.randint(1,10000) for _ in range(n)]
    o=[0]+[rng.randint(0,50000) for _ in range(n)]
    W=scale(n,lambda i,j:rng.randint(-500000,500000))
    V=[(sum(p[:i+1]),sum(o[:i+1])) for i in v]
    A=tuple([*range(1,N),0])
    old=scalar(p,o,range(1,N))
    def edge(a,b):return W[a][b]+W[b][a]-W[a][a]-W[b][b]
    def coords(a,b):return (int(a<z<=b) for z in v)
    data=[scale(n,lambda i,j:0) for _ in range(5)]
    phi=[[0,0] for _ in v];hist=[];tested=three=four=0
    for a,b in itertools.combinations(v,2):
        weight=(1 if rep==0 else rng.randint(0,5))
        U=sub(V[b],V[a])
        h=list(coords(a,b));B=change(A,a,b)
        hist.append((a,b,weight,h,B,U))
        coeff=1,edge(a,b),U[0]**2,U[0]*U[1],U[1]**2
        for i in range(a+1,b+1):
            phi[i][0]+=weight*U[0];phi[i][1]+=weight*U[1]
            for j in range(a+1,b+1):
                for d,u in zip(data,coeff):d[i][j]+=weight*u
    for i,j in itertools.permutations(v,2):
        t=(j-1)%N;Q=sub(V[t],V[i]);r,d,a0,b0,c0=(u[i][i]+u[j][j]-2*u[i][j] for u in data)
        val=d+r*edge(i,t) if t!=i else 0
        cost=det(Q,sub(phi[j],phi[i]))
        sq=Q[1]**2*a0-2*Q[0]*Q[1]*b0+Q[0]**2*c0
        g=u=w=z=0;words=collections.Counter()
        for a,b,k,h,B,U in hist:
            if h[i]==h[j]:continue
            x=B.index(j);candidate=change(B,i,x)
            y=shape(candidate)
            assert len(y)==1 and candidate[i]==j
            c=scalar(p,o,y[0][1:])-old
            assert c==(h[j]-h[i])*det(Q,U)
            inc=sum(W[l][(candidate[l]-1)%N]-W[l][l] for l in v)
            if t!=i:
                if i in (a,b):
                    l=a+b-i;val+=k*(W[t][l]-W[t][i]-W[i][l]+W[i][i])
                if t in (a,b):
                    l=a+b-t;val+=k*(W[l][i]-W[t][i]-W[l][t]+W[t][t])
            g+=k*inc;u+=k*c;w+=k*c*c;z+=k;words[candidate]+=1;tested+=1
        assert (r,val,cost,sq)==(z,g,u,w)
        if t!=i:
            count=collections.Counter((sum(x!=y for x,y in zip(A,c)),cnt) for c,cnt in words.items())
            dist=(t-i)%N
            assert set(count)<={(3,2),(4,1)}
            assert count[3,2]==N-dist-1 and count[4,1]==(N-dist-1)*(dist-1)
            if rep==0:assert r==(N-dist-1)*(1+dist)
            three+=count[3,2];four+=count[4,1]
        else:assert set(words)=={A}
    return dict(n=n,rep=rep,arcs=N*n,checked=tested,triples=three,quads=four)
def verify(smoke=False):
    rng=random.Random(1833311);st=[];ch=[]
    for n in range(2,5 if smoke else 9):
        for j in range(1 if smoke else 10):
            base=tuple([*range(1,n+1),0]);opts={base:1}
            for _ in range(5 if smoke else j):
                x,y=rng.sample(range(n+1),2)
                a=rng.randint(1,6);b=rng.randint(1,6)
                m=collections.defaultdict(int)
                for p,s in opts.items():m[p]+=s*a;m[change(p,x,y)]+=s*b
                opts=m
            st.append(matrix_test(n,j,opts,rng))
    for n in range(2,7 if smoke else 21):
        for j in range(1 if smoke else 4):
            ch.append(chord_test(n,j,rng))
    print(len(st),*(sum(x[k] for x in st) for k in ['perms','ok','no_arc','var']))
    print(len(ch),*(sum(x[k] for x in ch) for k in ['arcs','checked','triples','quads']))
    if not smoke:write('t68-network',st);write('t68-chords',ch)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--smoke',action='store_true')
    verify(a.parse_args().smoke)
