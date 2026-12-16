"""Small independent checks for T39 and T41. No symbolic package is required."""
from fractions import Fraction as F
from itertools import permutations
from pathlib import Path
import random,math,collections,csv,argparse
DEST=Path(__file__).resolve().parent/'evidence'
def write(label,rows):
    with (DEST/(label+'.csv')).open('w',newline='') as f:
        v=csv.DictWriter(f,list(rows[0]),lineterminator='\n');v.writeheader();v.writerows(rows)
def multiply(x,y):
    t=list(zip(*y))
    return [[sum(a*b for a,b in zip(row,col)) for col in t] for row in x]
def transpose(x):return [list(r) for r in zip(*x)]
def ident(n):return [[F(i==j) for j in range(n)] for i in range(n)]
def inverse(w):
    n=len(w);a=[r[:]+j for r,j in zip(w,ident(n))];d=F(1)
    for k in range(n):
        j=next(i for i in range(k,n) if a[i][k])
        if j!=k:d=-d;a[j],a[k]=a[k],a[j]
        p=a[k][k];d*=p
        a[k]=[x/p for x in a[k]]
        for i in range(n):
            if k!=i and a[i][k]:
                z=a[i][k];a[i]=[x-z*y for x,y in zip(a[i],a[k])]
    return [r[n:] for r in a],d
def trace(x):return sum(v[i] for i,v in enumerate(x))
def diff(x,y):
    return [[a-b for a,b in zip(q,r)] for q,r in zip(x,y)]
def green(W,c):
    s=[i-1 for i in c]
    return inverse(diff(ident(len(s)),[[W[i][j] for j in s] for i in s]))
def terminal(n,root,X):
    # Integer numerator of forward probabilities, including the killing at 0.
    u=[0]*(n+1);u[0]=1;history=[];p0=[]
    for k in range(n+1):
        r=[sum(u[i]*X[i][j] for i in range(n+1)) for j in range(n+1)]
        if k:p0.append(r[0])
        r[0]=0;u=r;history.append(u)
    return p0,history
def erase(word):
    seq=[]
    for x in word:
        if x in seq:seq=seq[:seq.index(x)]
        seq.append(x)
    return tuple(seq)
def raw_paths(n,A):
    q=[(i,h) for i,h in enumerate(A[0]) if h and i]
    orders=collections.defaultdict(int)
    def add(v,t):
        if len(v)==n:
            y=t*A[v[-1]][0]
            if y:orders[v]+=y
            return
        for x,w in enumerate(A[v[-1]]):
            if x and w:add(v+(x,),t*w)
    for x,h in q:add((x,),h)
    return orders
def meter(n,A,T,bistochastic):
    W=[[F(y,T) for y in r[1:]] for r in A[1:]]
    ids=tuple(range(1,n+1));N,det=green(W,ids)
    raw=raw_paths(n,A);vects,hist=terminal(n,ids,A)
    assert sum(raw.values())==vects[-1]
    h=F(vects[-1],T**(n+1))
    simple=sum(F(w,T**(n+1)) for u,w in raw.items() if len(set(u))==n)
    table=collections.Counter()
    for k,w in raw.items():table[erase(k)]+=w
    dets={}
    def det0(a):
        if a not in dets:dets[a]=green(W,a)[1]
        return dets[a]
    ratio=F(0)
    for word,z in table.items():
        prob=F(A[word[-1]][0],T)
        for i,y in enumerate(word):
            x=word[i-1] if i else 0;prob*=F(A[x][y],T)
        prob*=det0(tuple(x for x in ids if x not in word))/det
        assert prob>0
        s=F(z,T**(n+1))/prob
        if len(word)==n:assert s==det
        else:
            r=len(word);assert s<=F(r,r+1)**(r+1)
            ratio=max(ratio,s)
    threshold=F(n-1,n)**n
    assert h-simple<=(1-simple/det)*threshold
    prior=F(0)
    t=W
    for k in range(1,n):
        prior+=trace(t)/k*F(vects[n-1-k],T**(n+1-k));t=multiply(t,W)
    assert h-simple<=prior
    if bistochastic:
        m=[0]+[max(range(1,n+1),key=lambda x:r[x]) for r in hist[:n]]
        assert all(sum(F(r[i],T**(j+1)) for j,r in enumerate(hist[:n]))<=1 for i in ids)
        if h>F(1,2):
            assert len(set(m))==n+1
            pp=[F(A[u][v],T) for u,v in zip(m,m[1:]+[0])]
            assert min(pp)>=h and math.prod(2*q-1 for q in pp)>=2*h-1
            assert math.prod(pp)**2>=2*h-1 and h-math.prod(pp)<=2*(1-h)**2
        # Occupation covariance and its Gram factor are independent constructions.
        V=[[N[i][j]+N[j][i]-1-(i==j) for j in range(n)] for i in range(n)]
        Q=diff(ident(n),W)
        rect=[[F(v,T) for v in row] for row in A[1:]]
        assert multiply(multiply(Q,V),transpose(Q))==diff(ident(n),multiply(rect,transpose(rect)))
        assert (trace(V)==0)==(h==1)
        g=random.Random(13138+n)
        for _ in range(3):
            P=[g.randint(1,10000) for i in ids];O=[g.randint(0,50000) for i in ids]
            H=[[min(O[i]*P[j],O[j]*P[i]) for j in range(n)] for i in range(n)]
            smith=sum(H[i][j] for i in range(n) for j in range(i))
            actual=sum(O[i]*P[j]*(N[i][j]-(i==j)) for i in range(n) for j in range(n))
            excess=sum(max(0,O[i]*P[j]-O[j]*P[i])*N[i][j] for i in range(n) for j in range(n))
            assert actual==smith+trace(multiply(H,V))/2+excess and actual>=smith
    return dict(words=len(raw),classes=len(table),h=float(h),simple=float(simple),det=float(det),max_short=float(ratio),trace_penalty=float(prior))
def make(rng,n,t,doubly):
    T=[1,10,40,100,7,5,9,17][t%8]
    A=[[0]*(n+1) for i in range(n+1)]
    chain=[0]+rng.sample(range(1,n+1),n)
    p=[0]*(n+1)
    for i,j in zip(chain,chain[1:]+[0]):p[i]=j
    basis=[p]+[rng.sample(range(n+1),n+1) if doubly else [rng.randrange(n+1) for i in p] for _ in range(3)]
    for k in range(T):
        m=0 if k==0 or t%8<=3 and k+1<T else rng.randrange(4)
        for i,j in enumerate(basis[m]):A[i][j]+=1
    return A,T
def run(quick=False):
    rows=[];rng=random.Random(954747)
    for n in range(1,6 if quick else 9):
        for t in range(6 if quick else 20):
            for b in [True,False]:
                A,T=make(rng,n,t,b)
                d=meter(n,A,T,b)
                rows.append(dict(n=n,trial=t,bistochastic=int(b),**d))
        print(n,len(rows),sum(q['words'] for q in rows),flush=True)
    # Sharpness of the one-extra-tick bound, over integer path weights.
    for r in range(1,500):
        p=F(r,r+1)**(r+1)
        assert r*F(1,r+1)*F(r,r+1)**r==p and p<F(r+1,r+2)**(r+2)
    print('verified',len(rows),sum(x['words'] for x in rows),sum(x['classes'] for x in rows))
    if not quick:write('return-small',rows)
if __name__=='__main__':
    q=argparse.ArgumentParser();q.add_argument('--quick',action='store_true');run(q.parse_args().quick)
