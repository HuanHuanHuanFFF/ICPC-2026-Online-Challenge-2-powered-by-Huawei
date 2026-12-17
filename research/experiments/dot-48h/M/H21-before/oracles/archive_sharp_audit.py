#!/usr/bin/env python3
"""M T277. UNRUN standalone Python 3.10+. Keep asserts.
python3 -B archive_sharp_audit.py --s 0
python3 -B archive_sharp_audit.py --s 491
One generated example only. Direct whole-word evaluator, no external files,
other solver, benchmark, or assumed shifted price table.
"""
from argparse import ArgumentParser
from itertools import combinations,permutations,product


def solve(s):
    W,P = 'abcdzxyef','bacdyxzef'
    n,r = 9+s,4+s
    G = tuple(range(s))
    data = dict(zip(W,[(1,40001),(1,1),(1,99),(1,103),(4,400),
                       (2,214),(4,456),(1,111),(1,115)],strict=True))
    data.update({x:(1,111) for x in G})
    mask = {x:(1<<i) for i,x in enumerate(data)}
    win = {x:(1,n) for x in data}
    win.update(c=(1,4),f=(8+s,9+s),x=(5,7+s))
    win.update({x:(6+x,6+x) for x in G})
    arcs = list(product('ab','cd'))

    def expanded(w):
        return tuple(w[:5])+G+tuple(w[5:])
    def structural(w):
        pos = {x:i for i,x in enumerate(expanded(w),1)}
        assert len(pos)==n and pos.keys()==data.keys()
        return (all(win[x][0]<=i<=win[x][1] for x,i in pos.items())
                and all(pos[u]<pos[v] for u,v in arcs))
    def layers(w):
        out = [0]
        for x in expanded(w):
            out.append(out[-1]|mask[x])
        return out
    def fee(w):
        ans,z = 0,1
        for x in expanded(w):
            p,o = data[x]
            ans += z*p+o
            z += o
        return ans
    base = fee(W)
    B = base-4
    old = set(layers(P))
    assert 0<B<=10**15 and structural(P) and structural(W)
    assert fee(P)-base==-40000+336+56*s
    assert fee(P)<=B
    def run(w):
        g = best = 0
        for I in layers(w):
            g = 0 if I in old else g+1
            best = max(best,g)
        return best
    def le(p,q):
        return p[0]<=q[0] and p[1]<=q[1]
    def price(w):
        c,j = divmod(fee(w)-base,4)
        assert not j
        return c+6
    def verify(k):
        assert k in (5,6)
        ids = {''.join(p) for p in permutations(W[:k])
               if structural(''.join(p)+W[k:])}
        ends = {''.join(q) for q in permutations(W[k:])
                if structural(W[:k]+''.join(q))}
        pts = [(1,7),(3,4)]
        pts += [(2,6),(1,5),(3,-10)] if k==5 else [(2,5)]
        Gk = {}
        for h,q in product(ids,ends):
            w = h+q
            assert structural(w)
            L = layers(w)
            cut = k if k==5 else k+s
            assert L[cut] not in old
            l = max(i for i in range(cut) if L[i] in old)
            t = min(i for i in range(cut+1,n+1) if L[i] in old)
            left = (5-l,price(h+W[k:]))
            right = (4-(t-(6+s)),11-price(W[:k]+q))
            valid = run(w)<=r and fee(w)<=B
            assert run(w)==t-l-1
            assert fee(w)-B==4*(left[1]-right[1])
            assert valid==le(left,right)
            assert valid==any(le(left,p) and le(p,right) for p in pts)
            Gk[h,q] = valid
        def mix(a,b):
            return Gk[a[0],b[1]] and Gk[b[0],a[1]]
        if k==5:
            E = [('abdcz','xefy'),('abzcd','xyfe'),('abcdz','exyf'),
                 ('bacdz','exfy'),('bazcd','yxfe')]
            central = ('abczd','xeyf')
        else:
            E = [('abdczx','efy'),('abzcdx','yfe'),('abczxd','yef')]
            central = ('abczdx','eyf')
            assert len(ends)==4
        assert all(Gk[p] for p in E) and Gk[central]
        assert all(not mix(i,j) for i,j in combinations(E,2))
        assert [i for i,p in enumerate(E) if mix(central,p)]==[2]
        print(dict(cut=cut,past=len(ids),future=len(ends),
                   incidence=len(Gk),accepted=sum(Gk.values()),
                   local=len(E)))
        return Gk
    I,J = verify(5),verify(6)
    for (h,q),ok in I.items():
        if q[0]=='x':
            assert J[h+'x',q[1:]]==ok
    assert I['abczd','xeyf'] and J['abczdx','eyf']
    assert not I['abcdz','xyef'] and not J['abcdzx','yef']
    assert run(W)==2+s and fee(W)==B+4
    print(dict(n=n,r=r,budget=B,archive_fee=fee(P),
               joint_minimum=9,false_join_excess=fee(W)-B))


if __name__=='__main__':
    p = ArgumentParser()
    p.add_argument('--s',type=int,default=0)
    a = p.parse_args()
    assert 0<=a.s<=491
    solve(a.s)
