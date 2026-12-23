"""Positive counting by the actual winner, price row and returned row."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from math import comb
from json import loads,dumps
from menu import HERE,UNIT,menus


def choose(n,k):
    return comb(n,k) if 0<=k<=n else 0


def curve(n,series):
    # series[(q,w)] = number, sum of downward rounded score differences.
    count,value=[0]*(n+1),[0]*(n+1)
    for (q,w),(c,v) in series.items():
        t=1
        for r in range(w+1):
            count[q+r]+=c*t
            value[q+r]+=v*t
            t=t*(w-r)//(r+1)
    return count,value


def certificate(n,series,count,value):
    if not series:
        assert not any(count) and not any(value)
        return None
    h=n-max(q+w for q,w in series)
    first=min(q for q,w in series)
    assert [i for i,z in enumerate(count) if z]==list(range(first,n-h+1))
    assert count[n-h]==1
    # Complete monotonicity on the whole domain: check by integer forward differences.
    for a in (count,value):
        # Common scale n!/(h!) is unnecessary. Factorials clear both denominators.
        f=[1]
        for j in range(1,n+1):
            f.append(f[-1]*j)
        samples=[a[k]*f[k-3]*f[n-k-h] for k in range(3,n-h+1)]
        while samples:
            assert min(samples)>=0
            samples=[x-y for x,y in zip(samples,samples[1:])]
    return h


def truth(g,chosen):
    a=min(chosen)
    i=max(chosen,key=lambda x:(g.h[x],-x))
    j=max(chosen,key=lambda x:(g.h[x]*g.b-g.h[i]*g.d[x],-x))
    return a,i,j


def analyze(g,known):
    n=g.n
    earlier=defaultdict(lambda:[0,0])
    by_a=Counter()
    slots=Counter()
    witness=None
    sha=sha256()
    for a,i,j,free in g.buckets():
        q=2+(a!=i)
        w=free.bit_count()
        slots[q]+=1
        earlier[q,w][0]+=1
        earlier[q,w][1]+=g.l[a]-g.l[j]
        by_a[a]+=1
        sha.update(f'{a} {i} {j} {free:x}\n'.encode())
        if witness is None and a<j<i and (g.h[a]-g.h[j])*g.b>=g.h[a]*(g.d[a]-g.d[j]):
            forced=tuple(sorted((a,i,j)))
            assert truth(g,forced)==(a,i,j)
            assert all(x==z for x,y,z in (truth(g,pair) for pair in combinations(forced,2)))
            witness=dict(true=a,setter=i,chosen=j,
                         rows=[dict(sha=g.ids[t],rank=t+1,h=g.h[t],penalty=str(F(g.d[t],g.b)),
                                    score=str(g.rows[t]['score'])) for t in (a,i,j)])
    count,value=curve(n,earlier)
    h=certificate(n,earlier,count,value)
    assert h==min(by_a,default=None)
    assert not count[n] and h!=0
    for key,(total,miss,a,b) in known['fixed_size'].items():
        k=int(key)
        assert total==comb(n,k) and miss==count[k]
        lower=F(value[k]-miss,UNIT*total)
        upper=F(value[k]+miss,UNIT*total)
        assert lower>=F(a)-F(1,10**28) and upper<=F(b)+F(1,10**28)
    if n<=12:
        for k in range(1,n+1):
            failures=amount=0
            for chosen in combinations(range(n),k):
                a,i,j=truth(g,chosen)
                if a!=j:
                    failures+=1
                    amount+=g.l[a]-g.l[j]
            assert (failures,amount)==(count[k],value[k])
    def margins(y):
        # sign of y[k+1]/C(n,k+1)-y[k]/C(n,k) without floating arithmetic.
        return [y[k+1]*(k+1)-y[k]*(n-k) for k in range(n)]
    def peaks(z):
        state=0
        found=[]
        for k,v in enumerate(z):
            if v:
                if v<0<state:
                    found.append(k)
                state=v
        return found
    denom=[comb(n,k) for k in range(n+1)]
    best=max(range(1,n+1),key=lambda k:F(count[k],denom[k]))
    drop=sorted(by_a)
    return dict(n=n,kind=g.kind,zero=g.zero,bucket_sha=sha.hexdigest(),cylinders=slots,safe=h,
                vulnerable=len(by_a),first_ranks=[x+1 for x in drop[:10]],peak=best if by_a else None,
                peak_p=float(F(count[best],denom[best])),peaks=peaks(margins(count)),
                loss_peaks=peaks(margins(value)),witness=witness,
                series=[[q,w,c,v] for (q,w),(c,v) in sorted(earlier.items())])


def run():
    prior=loads((HERE.parent/'subtables.json').read_bytes())['proofs']
    out={}
    for g in menus():
        out[g.name]=analyze(g,prior[g.name])
    return out


if __name__=='__main__':
    print(dumps(run(),separators=(',',':')))
