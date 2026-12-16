"""Integer audit of the block lower bound, its marginals and gap Shapley shares."""
from fractions import Fraction as F
from math import factorial
import random,itertools,collections

def det(x,y): return x[0]*y[1]-y[0]*x[1]
def combine(items):
    return tuple(sum(v) for v in zip(*items))
def ranges(n,s):
    i=0
    for j in range(1,n):
        if not s>>(j-1)&1:yield i,j;i=j
    yield i,n
def inv(w):
    return sum(max(0,det(x,y)) for x,y in itertools.combinations(w,2))
def gini(w):
    return sum(abs(det(x,y)) for x,y in itertools.combinations(w,2))
def hin(x,w): return sum(abs(det(x,y)) for y in w)
def density_part(w,s):
    blocks=list(ranges(len(w),s))
    comp=[combine(w[l:r]) for l,r in blocks]
    inside=sum(det(x,y) for l,r in blocks for x,y in itertools.combinations(w[l:r],2))
    value2=inside+gini(w)-gini(comp)
    assert value2>=0 and not value2%2
    return value2//2
def merge(a,b,c):
    # c contains all remaining blocks, with or without a,b themselves.
    ab=combine([a,b])
    q=hin(a,c)+hin(b,c)-hin(ab,c)
    assert q>=0 and not q%2
    return max(0,det(a,b))+q//2
def gap_closed(w,flow):
    n=len(w);out=[F(0) for _ in range(n-1)]
    for i,j,f in flow:
        for b in range(i+1,j):
            for e in range(i,j):
                out[e]+=f*w[b][1]*(F(1,b-i if e<b else j-b)-F(1,j-i))
    return out
def gap_fast(w,flow):
    # No fractions lost. a[i][t] sums m_k/|k-i| between i (excluded) and t (included).
    n=len(w)
    m=[x[1] for x in w]
    a=[[F(0) for _ in range(n)] for _ in range(n)]
    f=[[0]*n for _ in range(n)]
    pref=list(itertools.accumulate(m,initial=0))
    for i in range(n):
        for sign in (-1,1):
            for t in range(i+sign,n if sign==1 else -1,sign):
                a[i][t]=a[i][t-sign]+F(m[t],abs(t-i))
    coef=[F(0)]*n
    for i,j,z in flow:
        f[i][j]+=z
        b=z*(a[i][j-1]+a[j][i+1]-F(pref[j]-pref[i+1],j-i))
        coef[i]+=b;coef[j]-=b
    out=list(itertools.accumulate(coef))[:-1]
    for i in range(n):
        s=0
        for e in range(n-2,i-1,-1):
            s+=f[i][e+1]
            out[e]-=s*a[i][e]
    for j in range(n):
        s=0
        for e in range(j):
            s+=f[e][j]
            out[e]-=s*a[j][e+1]
    return out
def gap(w,flow,s):
    z=0
    for i,j,f in flow:
        for k in range(i+1,j):
            L=(1<<k)-(1<<i);R=(1<<j)-(1<<k)
            if s&L==L or s&R==R:z+=w[k][1]*f
    return z
def energy(w,v):
    d=collections.defaultdict(int)
    for sign,xs in ((1,w),(-1,v)):
        for a,b in xs:d[F(a,b)]+=b*sign
    total=0;prev=F(0);sq=F(0)
    for x,z in sorted(d.items()):sq+=(x-prev)*total**2;total+=z;prev=x
    assert total==0 and sq>=0
    return sq
def audit(n,rng,c):
    o=[rng.randrange(10) for _ in range(n)]
    p=[rng.randrange(1,11) for _ in range(n)]
    tau=rng.choice([1,2,5,7])
    original=[(x,x+tau*y) for x,y in zip(o,p)]
    flow=[(i,j,rng.randrange(1,9)) for i in range(n) for j in range(i+1,n) if rng.random()<.31]
    z=o.copy()
    for i,j,f in flow:z[i]-=f;z[j]+=f
    w=[(a,m) for a,(_,m) in zip(z,original)]
    total=1<<(n-1);end=total-1
    gaps=[gap(w,flow,s) for s in range(total)]
    densities=[density_part(w,s) for s in range(total)]
    lb=[a+b for a,b in zip(densities,gaps)]
    assert lb[0]==0 and densities[end]==inv(w)
    base=tau*sum(o[i]*p[j] for i,j in itertools.combinations(range(n),2))-lb[-1]
    assert base==sum(w[i][0]*(w[j][1])-o[i]*o[j]-max(0,det(w[i],w[j]))
                     for i,j in itertools.combinations(range(n),2))+sum(f*w[j][1] for i,j,f in flow)
    best=[10**18]*total
    weak=[10**18]*total
    for perm in itertools.permutations(range(n)):
        c['permutations']+=1
        pos=[0]*n
        for k,i in enumerate(perm):pos[i]=k
        mask=sum(1<<i for i in range(n-1) if pos[i]+1==pos[i+1])
        v=inv([w[i] for i in perm])
        weak[mask]=min(weak[mask],v)
        if any(pos[i]>pos[j] for i,j,f in flow):continue
        dc=tau*sum(o[i]*p[j] for i,j in itertools.combinations(perm,2))-base
        assert v+sum(f*sum(w[k][1] for k in perm[pos[i]+1:pos[j]]) for i,j,f in flow)==dc
        best[mask]=min(best[mask],dc)
        c['structural']+=1
    for i in range(n-1):
        for s in range(total):
            if not s>>i&1:
                best[s]=min(best[s],best[s|1<<i]);weak[s]=min(weak[s],weak[s|1<<i])
    assert densities==weak
    shares=[0]*(n-1)
    for s in range(total):
        c['subsets']+=1
        assert lb[s]<=best[s]
        c['tight']+=lb[s]==best[s]
        cells=list(ranges(n,s));v=[combine(w[l:r]) for l,r in cells]
        assert gini(w)-gini(v)==sum(hin(x,w) for x in w)-sum(hin(x,w) for x in v)+energy(w,v)
        for k,(l,r) in enumerate(cells[:-1]):
            i=r-1;t=s|1<<i
            assert lb[t]>=lb[s] and gaps[t]>=gaps[s]
            assert densities[t]-densities[s]==merge(v[k],v[k+1],v)
            c['marginals']+=1
            shares[i]+=factorial(s.bit_count())*factorial(n-2-s.bit_count())*(gaps[t]-gaps[s])
    phi=gap_closed(w,flow)
    assert gap_fast(w,flow)==phi and [x*factorial(n-1) for x in phi]==shares
    assert sum(phi)==gaps[-1] and min(phi,default=0)>=0
    c['cases']+=1;c['with_zero_output']+=0 in o
def counterexamples():
    found={}
    for o in itertools.product(range(5),repeat=4):
        w=[(v,v+1) for v in o]
        i=density_part(w,1);j=density_part(w,4);b=density_part(w,5)
        if i and j and i+j!=b:
            found.setdefault('over' if i+j>b else 'under',(o,i,j,b))
        if len(found)==2:break
    assert len(found)==2
    return found
if __name__=='__main__':
    rng=random.Random(718197)
    c=collections.Counter()
    for n,count in [(1,6),(2,16),(3,40),(4,80),(5,100),(6,80),(7,32),(8,4)]:
        for _ in range(count):audit(n,rng,c)
    print(dict(c));print(counterexamples())
