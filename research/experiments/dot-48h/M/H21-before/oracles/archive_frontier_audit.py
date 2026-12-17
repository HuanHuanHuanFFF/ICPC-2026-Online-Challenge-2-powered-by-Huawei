#!/usr/bin/env python3
"""M T278,279. Written only, UNRUN. Standard Python >=3.10, keep asserts.
python3 -B archive_frontier_audit.py --n 8 --case eight
python3 -B archive_frontier_audit.py --n 500 --case edge
One manufactured graph per call. Enumerate all structural halves at each
specified cut; compute the actual old prefix sets, integer fees, a local
cover, incompatible witnesses and resulting spurious whole word.
"""
from argparse import ArgumentParser
from itertools import permutations,product,combinations
from functools import lru_cache


def verify(n,edge):
    t = n-8
    if edge:
        W,P = 'abzgxyef','abgyxzef'
        rows = [(1,8),(2,26),(5,50),(3000,9000),
                (1,23),(5,180),(2,66),(1,38)]
        win = dict(a=(1,2),g=(3,4),x=(3,6+t),f=(7+t,8+t))
        radius,unit,left = n-3,10,3
        fixed = (1,3)
        obligations = [
            [('baz','gxefy'),('zab','gxyfe'),('abz','gexyf')],
            [('bazgx','efy'),('zabgx','yfe'),('azxgb','yef')]]
        mid = 'azbgxeyf'
    else:
        W,P = 'baczxyef','abcyxzef'
        rows = [(1,1),(2501,4501),(1,5),(4,8),
                (2,14),(31,251),(4,32),(9,73)]
        win = dict(x=(4,6+t),f=(7+t,8+t))
        radius,unit,left = n-4,4,4
        fixed = (1,9)
        obligations = [
            [('bcaz','xefy'),('azbc','xyfe'),('bacz','exyf'),
             ('abcz','exfy'),('abzc','yxfe')],
            [('bcazx','efy'),('azbcx','yfe'),('bazxc','yef')]]
        mid = 'bazcxeyf'
    data = dict(zip(W,rows,strict=True))
    fillers = tuple(range(t))
    data.update({d:fixed for d in fillers})
    ids = {x:1<<i for i,x in enumerate(data)}
    def expanded(w):
        return tuple(w[:4])+fillers+tuple(w[4:])
    def structural(w):
        loc = {x:i for i,x in enumerate(expanded(w),1)}
        assert len(loc)==n and loc.keys()==data.keys()
        assert all(loc[i]==5+i for i in fillers)
        return all(l<=loc[x]<=u for x,(l,u) in win.items())
    @lru_cache(None)
    def fee(w):
        z,ans = 1,0
        for x in expanded(w):
            p,o = data[x]
            ans += z*p+o
            z += o
        return ans
    def layers(w):
        seq = [0]
        for x in expanded(w):
            seq.append(seq[-1]|ids[x])
        return seq
    old = set(layers(P))
    def run(L):
        b=g=0
        for s in L:
            g=0 if s in old else g+1
            b=max(b,g)
        return b
    base = fee(W)
    cap = base-unit
    assert structural(P) and structural(W)
    assert 0<fee(P)<=cap<=10**15
    assert fee(P)-base==(-105000+780+130*t if edge else -1120)

    def le(a,b):
        return a[0]<=b[0] and a[1]<=b[1]
    def price(w):
        # Avoid fractions even when the unit is 10 and there are half units.
        return 6*unit+fee(w)-base
    def table(j):
        k = 5 if j else left
        cut = k+t if j else k
        H = {''.join(h) for h in permutations(W[:k])
             if structural(''.join(h)+W[k:])}
        Q = {''.join(q) for q in permutations(W[k:])
             if structural(W[:k]+''.join(q))}
        pts = [(1,7),(3,4),(2,5 if j else 6)]
        if not (edge or j):
            pts += [(1,5),(3,-13)]
        pts = [(x,y*unit) for x,y in pts]
        good = {}
        for h,q in product(H,Q):
            w = h+q
            assert structural(w)
            L = layers(w)
            assert L[cut] not in old
            i0 = max(i for i in range(cut) if L[i] in old)
            i1 = min(i for i in range(cut+1,n+1) if L[i] in old)
            a = (left-i0,price(h+W[k:]))
            b = (4-(i1-(5+t)),11*unit-price(W[:k]+q))
            legal = run(L)<=radius and fee(w)<=cap
            assert run(L)==i1-i0-1
            assert fee(w)-cap==a[1]-b[1]
            assert legal==le(a,b)
            assert legal==any(le(a,p) and le(p,b) for p in pts)
            good[h,q] = legal

        def compatible(i,j):
            return good[i[0],j[1]] and good[j[0],i[1]]
        E = obligations[j]
        central = mid[:k],mid[k:]
        assert good[central] and all(good[p] for p in E)
        assert all(not compatible(u,v) for u,v in combinations(E,2))
        assert [i for i,p in enumerate(E) if compatible(p,central)]==[2]
        assert not good[W[:k],W[k:]]
        if j:
            assert len(Q)==4
        print(dict(cut=cut,rows=len(H),columns=len(Q),
                   accepted=sum(good.values()),cover=len(pts)))
        return good
    A,D = table(0),table(1)
    middle = W[left:5]
    assert W==obligations[0][2][0]+middle+obligations[1][2][1]
    for (h,q),v in A.items():
        if q.startswith(middle):
            assert D[h+middle,q[len(middle):]]==v
    assert run(layers(W))==radius-2
    print(dict(n=n,r=radius,archive_cost=fee(P),B=cap,
               spurious_cost=base,joined=7 if edge else 9))


if __name__=='__main__':
    cli = ArgumentParser()
    cli.add_argument('--n',type=int,default=8)
    cli.add_argument('--case',choices=('eight','edge'),required=True)
    a=cli.parse_args()
    assert 8<=a.n<=500
    verify(a.n,a.case=='edge')
