"""T67. Independent exact-integer permutation enumeration versus rational resolvents."""
from star import shape,det_rank
from return_check import F,inverse,write
import argparse,itertools,random,collections
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def mul(a,b):return [dot(x,b) for x in a]
def scale(n,f):return [[f(i,j) for j in range(n+1)] for i in range(n+1)]
def count(n,f):return scale(n,lambda i,j:f(i,j) if min(i,j)>0 else 0)
def outer(n,a,b):return scale(n,lambda i,j:a[i]*b[j])
def mark(a,b):
    return tuple((int(i==a and i>0)-int(i==b and i>0)) for i in range(1+max(a,b)))
def matrix(n,opts):
    rows=scale(n,lambda i,j:0);w=sum(opts.values())
    for perm,s in opts.items():
        for i,j in enumerate(perm):rows[i][j]+=s
    M=[[F(int(i==j)*w-rows[i][j],w) for j in range(1,n+1)] for i in range(1,n+1)]
    G,Z=inverse(M)
    R=count(n,lambda i,j:F(1+int(i==j),2)+(G[j-1][i-1]-G[i-1][j-1])/2)
    H=count(n,lambda i,j:(G[j-1][i-1]+G[i-1][j-1]-1-int(i==j))/2)
    return Z,R,H
def inspect(n,opts):
    # Count without using the mean matrix; order indices and components are explicit.
    R=scale(n,lambda i,j:0);H=scale(n,lambda i,j:0)
    z=0;singles=[];tri=[];dis=0
    for perm,s in opts.items():
        cycles=shape(perm)
        if len(cycles)==1:
            z+=s;p=cycles[0][1:]
            for i,x in enumerate(p):
                for y in p[:i+1]:R[x][y]+=s
            singles.append((s,p))
        elif len(cycles)==2:
            dis+=1
            for i in cycles[1]:
                for j in cycles[1]:H[i][j]+=s
        elif len(cycles)==3:
            u,v=cycles[1:];labels=[0]*(n+1)
            for j in u:labels[j]=1
            for j in v:labels[j]=2
            tri.append((s,u,v,labels))
    if not z:return z,None,None,[],[],dis
    return z,count(n,lambda i,j:F(R[i][j],z)),count(n,lambda i,j:F(H[i][j],z)),singles,tri,dis
def change(p,i,j):
    a=list(p);a[i],a[j]=a[j],a[i];return tuple(a)
def scalar(a,b,p):
    r=x=0
    for i in p:x+=b[i];r+=a[i]*x
    return r
def sum0(a,u):return sum(a[i] for i in u)
def trial(n,opts,j,rng,full=True,coeff=None):
    v=range(n+1);z,R,H,one,tri,two=inspect(n,opts)
    assert z
    Z,G,B=matrix(n,opts)
    assert Z==F(z,sum(opts.values())) and G==R and B==H
    a,b=coeff if coeff else ([0]+[rng.randint(1,25) for _ in range(n)],[0]+[rng.randint(0,50) for _ in range(n)])
    mean=dot(a,mul(R,b))
    actual=sum(w*scalar(a,b,p) for w,p in one)
    assert actual==mean*z
    var=sum(w*(scalar(a,b,p)-mean)**2 for w,p in one)/z
    missing=F(sum(w*(sum0(a,u)*sum0(b,vv)-sum0(b,u)*sum0(a,vv))**2 for w,u,vv,_ in tri),z)
    bound=dot(a,mul(H,a))*dot(b,mul(H,b))-dot(a,mul(H,b))**2
    assert bound==var+missing
    pairs=connected=triples=0
    def distance(i,j):return H[i][i]+H[j][j]-2*H[i][j]
    for i,j0,t in itertools.combinations(v,3):
        triples+=1
        d=distance(i,t);e=distance(j0,t);g=distance(i,j0)
        q=R[i][j0]-R[i][t]-R[t][j0]+R[t][t]
        assert 0<=q<=1
        weight=sum(w for w,_,_,h in tri if len({h[i],h[j0],h[t]})==3)
        assert d*e-(d+e-g)**2/4-q*(1-q)==F(weight,z)
    for i,l in itertools.combinations(v,2):
        if not full and i and rng.randrange(4):continue
        pairs+=1
        t=distance(i,l)
        shifted={change(p,i,l):s for p,s in opts.items()}
        new,U,V,_,_,_=inspect(n,shifted)
        assert new==z*t
        if not t:continue
        connected+=1
        x=[R[i][k]-R[l][k] for k in v];y=[H[k][i]-H[k][l] for k in v]
        for u in v:
            for k in v:
                assert U[u][k]==R[u][k]+(x[u]*y[k]-y[u]*x[k])/t
                assert V[u][k]==H[u][k]+(x[u]*x[k]-y[u]*y[k])/t
        assert dot(a,mul(U,b))==mean+(dot(a,x)*dot(b,y)-dot(a,y)*dot(b,x))/t
    return dict(n=n,trial=j,perm=len(opts),one=len(one),two=two,three=len(tri),mass=str(Z),mean=str(mean),var=str(var),extra=str(missing),bound=str(bound),pairs=pairs,connected=connected,triples=triples)
def small():
    V=range(4);perms=list(itertools.permutations(V));a=[0,1,1,1];b=[0,1,2,4]
    rows=[]
    for i,part in enumerate([[(0,1),(2,3)],[(0,2),(1,3)]]):
        opts={p:1 for p in perms if tuple(sorted(p[:2])) in part}
        assert len(opts)==8
        for k in range(1,5):
            for I in itertools.combinations(V,k):
                for J in itertools.combinations(V,k):
                    h=sum(det_rank([[F(p[u]==v) for v in J] for u in I])[0] for p in opts)
                    assert h==(2 if k==1 else 0)
        for u in perms:
            assert sum(len(shape([p[x] for x in u]))==1 for p in opts)==2
        q=trial(3,opts,i,None,coeff=(a,b));assert F(q['var'])==[4,1][i];rows.append(q)
    return rows
def tests(number=20):
    rows=small();rng=random.Random(56782031)
    for n in range(2,9):
        for k in range(number):
            order=rng.sample(range(1,n+1),n);p=[0]*(n+1)
            for i,j in zip([0]+order,order+[0]):p[i]=j
            opts={tuple(p):1}
            m=k%10
            for t in range(m):
                i,j=rng.sample(range(n+1),2);u=rng.randint(1,9);w=rng.randint(1,9)
                upd=collections.defaultdict(int)
                for x,b in opts.items():
                    upd[x]+=u*b;upd[change(x,i,j)]+=w*b
                opts=upd
            rows.append(trial(n,opts,k+2,rng,full=n<=7 or m<8))
    print(len(rows),*(sum(r[k] for r in rows) for k in ['perm','one','two','three','pairs','connected','triples']),sum(F(x['extra'])>0 for x in rows))
    return rows
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--small',action='store_true');a=p.parse_args()
    if a.small:print(small())
    else:write('t67-check',tests())
