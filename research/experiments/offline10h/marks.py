"""T75. Exact small-boundary probability polytope and stochastic elimination."""
from dispersion import *
from return_check import multiply,transpose,ident,diff
from functools import lru_cache
def det(q):return F(det_rank(q)[0])
def sign(s):return (-1)**sum(s[i]>s[j] for i in range(len(s)) for j in range(i+1,len(s)))
def cofactor(B):
    m=len(B)
    return [[(-1)**(i+j)*det([[B[u][v] for v in range(m) if v!=j] for u in range(m) if u!=i]) for j in range(m)] for i in range(m)]
def expectation(pi,m):
    total=sum(pi.values());assert total
    return [[F(sum(v for y,v in pi.items() if y[i]==j),total) for j in range(m)] for i in range(m)]
@lru_cache(None)
def perms(m):return list(itertools.permutations(range(m)))
def part(s):
    other=[(0,1,2,3),(1,0,3,2),(2,3,0,1),(3,2,1,0)]
    return min(tuple(s[k] for k in h) for h in other)
def parameters(B):
    n=len(B);c=cofactor(B);d=det(B)
    a={s:sum(B[i][j]+sign(s)*c[i][j] for i,j in enumerate(s))/2 for s in perms(n)}
    if n==3:return {s:v/3 for s,v in a.items()}
    groups=collections.defaultdict(list);w={e:(1+e*d)/2 for e in [-1,1]}
    for s in a:groups[part(s)].append(s)
    lb={h:max(F(0),w[sign(h)]-min(a[y] for y in seq)) for h,seq in groups.items()}
    left={e:w[e]-sum(v for h,v in lb.items() if sign(h)==e) for e in w}
    return a,groups,lb,left,w
def alternatives(B):
    n=len(B)
    if n==3:
        p=parameters(B)
        if min(p.values())>=0:yield p
        return
    a,groups,lb,left,w=parameters(B)
    if min(left.values())<0:return
    for x in groups:
        if sign(x)!=1:continue
        for y in groups:
            if sign(y)!=-1:continue
            high=lb.copy();high[x]+=left[1];high[y]+=left[-1]
            z={s:(v-w[sign(s)]+high[part(s)])/4 for s,v in a.items()}
            yield z
@lru_cache(None)
def tests0(n):
    rows=[]
    for k in range(1,n+1):
        subsets=list(itertools.combinations(range(n),k))
        for idx in subsets:
            for col in subsets:
                weight=[]
                for s in perms(n):
                    y=tuple(s[i] for i in idx)
                    if tuple(sorted(y))==col:weight.append((s,sign(y)))
                rows.append((idx,col,weight))
    return rows
def check(B,distros):
    n=len(B);d=num=0
    for p in distros:assert sum(p.values())==1 and min(p.values())>=0
    for I,J,parts in tests0(n):
        target=det([[B[i][j] for j in J] for i in I])
        for p in distros:
            assert sum(q*p.get(s,0) for s,q in parts)==target,(n,I,J,target,sum(q*p.get(s,0) for s,q in parts))
            d+=1
        num+=1
    return d
def project(opts,keep):
    out=collections.defaultdict(int);n=len(next(iter(opts)))-1
    for p,x in opts.items():
        if any(not set(keep).intersection(c) for c in shape(p)):continue
        ans=[]
        for i in keep:
            j=p[i]
            while j not in keep:j=p[j]
            ans.append(keep.index(j))
        out[tuple(ans)]+=x
    return out
def eliminate(opts,keep):
    n=len(next(iter(opts)))-1
    z,R,H,*_=inspect(n,opts)
    G=scale(n,lambda i,j:R[j][i]+H[i][j])
    b=keep[0];s=keep[1:]
    minor=[[G[i][j]-G[i][b]-G[b][j]+G[b][b] for j in s] for i in s]
    U,factor=inverse(minor)
    a=diff(ident(len(s)),U)
    ans=[[1-sum(t)]+t for t in a]
    first=[1-sum(t) for t in zip(*ans)]
    return [first]+ans,z*factor
def test(seed=906211,reps=10):
    rng=random.Random(seed);table=[];no=[]
    for n in range(3,10):
        for rep in range(reps):
            opts={tuple(list(range(1,n+1))+[0]):1}
            for step in range(3+rep%8):
                i,j=rng.sample(range(n+1),2);a=rng.randint(1,8);b=rng.randint(1,8);temp=collections.defaultdict(int)
                for s,r in opts.items():
                    temp[s]+=a*r;temp[change(s,i,j)]+=b*r
                opts=temp
            for k in [3,4]:
                keep=rng.sample(range(n+1),k)
                dist=project(opts,keep);B,weight=eliminate(opts,keep)
                assert weight==sum(dist.values()) and B==expectation(dist,k)
                p={s:F(w,weight) for s,w in dist.items()};a=list(alternatives(B));assert a
                h=check(B,[p]+a)
                for s in perms(k):
                    assert min(z[s] for z in a)<=p.get(s,0)<=max(z[s] for z in a)
                free=F(0) if k==3 else parameters(B)[3][-1]
                table.append(dict(n=n,k=k,trial=rep,base=keep[0],distinct=len(opts),boundary=len(p),checks=h,odd=str(free),wide=int(free>0)))
    # Arbitrary bistochastic matrices outside the feasible family.
    for n in [3,4]:
        for s in perms(n):
            p={tuple(range(n)):1,s:1}
            B=expectation(p,n);a=list(alternatives(B));q=check(B,a)
            no.append(dict(n=n,perm=''.join(map(str,s)),possible=int(bool(a)),checks=q))
        assert any(not x['possible'] and x['n']==n for x in no)
    print(len(table),sum(x['checks'] for x in table),sum(x['wide'] for x in table),len(no),sum(1-x['possible'] for x in no))
    return table,no
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--smoke',action='store_true')
    p=a.parse_args();data,bad=test(reps=1 if p.smoke else 10)
    if not p.smoke:write('t75-boundary',data);write('t75-infeasible',bad)
