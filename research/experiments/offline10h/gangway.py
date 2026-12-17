"""T96. Independent exhaustive upper-set sweep for A-revival R1440. Exact rationals."""
from fractions import Fraction as Q
from functools import lru_cache
from lab import *
def subsets(mask):
    a=mask
    while a:
        yield a;a=(a-1)&mask
    yield 0
def probe(o,p,arc,l,r,budget,seed):
    n=len(p);U=(1<<n)-1
    def members(s):return [j for j in range(n) if s>>j&1]
    pred=[0]*n;succ=[0]*n
    for i,j in arc:pred[j]|=1<<i
    for j in range(n):
        for i in members(pred[j]):pred[j]|=pred[i]
        for i in members(pred[j]):succ[i]|=1<<j
    def valid(q):
        seen=0
        for i,v in enumerate(q):
            if pred[v]&~seen or not l[v]<=i<=r[v]:return False
            seen|=1<<v
        return seen==U
    @lru_cache(None)
    def upper(mask):return tuple(w for w in subsets(mask) if all(succ[i]&mask&~w==0 for i in members(w)))
    def cost(q):
        total=d=0
        for j in q:d+=total*p[j];total+=o[j]
        return d
    @lru_cache(None)
    def density(w):
        jobs=members(w)
        return Q(sum(o[i] for i in jobs),sum(p[i] for i in jobs))
    def value(a,b):
        return sum((a[i] for i in members(b)),Q(0))
    @lru_cache(None)
    def static(h,I):
        k=I.bit_count()
        unsafe=pred[h]
        for u in members(I&~pred[h]):
            e=max(l[u],pred[u].bit_count())
            other=(I|1<<h)&~(pred[u]|succ[u]|1<<u)
            if r[u]<k or any(l[j]>e for j in members(other)):unsafe|=1<<u
        A=unsafe
        for u in members(unsafe):A|=pred[u]
        assert A&~I==0
        B=I&~A;assert B in upper(I)
        a={}
        for u in members(B):
            t=max(density(w|1<<h) for w in upper(A) if not (w&pred[u]))
            a[u]=o[u]-p[u]*t
        return A,B,a,max(value(a,w) for w in upper(B))
    def sweep(cur):
        q=list(cur);g=Q(0);g1=Q(0);times=0;sequence=[];I=0
        for k,h in enumerate(cur):
            assert q[k]==h and I==sum(1<<x for x in q[:k])
            A,B,a,credit=static(h,I);I|=1<<h
            sequence.append(credit*p[h]);g+=credit*p[h]
            z={};mask=1<<h;theta=density(mask)
            for j in reversed(q[:k]):
                if A>>j&1:
                    mask|=1<<j;theta=max(theta,density(mask))
                else:
                    z[j]=o[j]-theta*p[j];assert z[j]>=a[j]
            y,chosen=max((value(z,w),-w) for w in upper(B))
            pick=-chosen;g1+=y*p[h]
            assert y>=credit
            if not pick:continue
            old=cost(q)
            s=[i for i in q[:k] if pick>>i&1]
            q=[i for i in q[:k] if not (pick>>i&1)]+[h]+s+q[k+1:]
            assert valid(q) and old-cost(q)>=y*p[h];times+=1
        assert cost(cur)-cost(q)>=g1>=g
        if not arc and all(v==0 for v in l) and all(v==n-1 for v in r):assert cost(cur)-cost(q)==g
        return cost(q),g,g1,times,sequence
    legal=[q for q in itertools.permutations(range(n)) if valid(q)]
    opt=min(map(cost,legal));short=sorted(legal,key=cost)
    if len(legal)>budget:
        k=min(4,budget//3)
        keep=short[:k]+short[-k:]+random.Random(seed).sample(short[k:-k],budget-2*k)
    else:keep=legal
    result=dict(n=n,seed=seed,arcs=len(arc),windows=sum(x>0 or y<n-1 for x,y in zip(l,r)),legal=len(legal),tested=len(keep),
        optimum=opt,zero=0,flat_bad=0,bad_gap=0,active=0,paid=0,static_gain=0.,dynamic=0.,actual=0,slack=0)
    for q in keep:
        price,g,g1,k,s=sweep(q);base=cost(q)
        assert opt<=price<=base-g
        result['active']+=k;result['paid']+=price<base
        result['zero']+=g==0
        result['flat_bad']+=g==0 and base>opt
        if g==0 and base>opt:result['bad_gap']=max(result['bad_gap'],base-opt)
        result['actual']+=base-price;result['slack']+=base-opt
        result['static_gain']+=float(g);result['dynamic']+=float(g1)
    return result,sweep(tuple(range(n)))
def main():
    data=[]
    # Relabelled a,b,c,d, two chains a<c and b<d.
    row,ex=probe([10,9,0,0],[1]*4,[(0,2),(1,3)],[0]*4,[3]*4,100,0)
    assert ex[-1]==[0,1,4,1] and ex[0]<=42 and row['optimum']==37
    print('example',ex,flush=True);data.append(row)
    # Tight strict example: every nonempty one-anchor upper set is negative.
    row,ex=probe([4,9,0,1],[1]*4,[(1,2),(1,3)],[0]*4,[3]*4,100,-1)
    assert ex[:4]==(30,0,0,0) and row['optimum']==28
    print('strict obstruction',ex,flush=True);data.append(row)
    row,ex=probe([2,0,1,0],[1]*4,[(0,1),(0,3)],[0]*4,[3]*4,100,-2)
    assert ex[1]==0 and ex[2]>0 and row['optimum']==6
    print('static obstruction',ex,flush=True);data.append(row)
    for n in range(2,9):
        for trial in range(24):
            seed=632719+n*3093+trial*137;g=random.Random(seed)
            I=range(n);o=[g.randint(0,30) for _ in I];p=[g.randint(1,11) for _ in I]
            arc=[(i,j) for i in I for j in range(i+1,n) if g.random()<.135*(trial%4)]
            l=[0]*n;r=[n-1]*n
            if trial%3:
                for i in I:
                    l[i]=g.randint(0,i) if trial%3==1 else 0;r[i]=g.randint(i,n-1)
            row,q=probe(o,p,arc,l,r,240 if n>6 else 1000,seed);data.append(row)
    write(HERE/'evidence/t96-r1440.csv',data)
    print('all',len(data),*[sum(x[k] for x in data) for k in ['legal','tested','active','paid','zero','flat_bad','static_gain','dynamic','actual','slack']])
if __name__=='__main__':main()
