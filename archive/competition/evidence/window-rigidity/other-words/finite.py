"""Direct finite falsification tests for the two fixed move rules and interval ledger."""
from collections import Counter
from decimal import Decimal,localcontext
from itertools import combinations,permutations
from pathlib import Path
from types import SimpleNamespace
import json

from orbits import blocks,terminal_maps,single,script
from word_values import local_words,reaches


def physical(g,w):
    # Compute the fee by suffix prices rather than cumulative output.
    h,c,r=0,g.L*sum(g.p),0
    tail=0
    for x in reversed(w):
        c+=g.O[x]*(tail+g.q[x])
        tail+=g.p[x]
    for i in range(1,len(w)):
        h+=g.G[w[i-1]][w[i]]
        r+=g.R[w[i-1]][w[i]]
    return g.Q+h,c,r


def fixture(n):
    ids=range(n+1)
    def table(m):
        return [[(x*57777+y*82771+x*y*53)%m if x!=y and x*y else 0 for y in ids] for x in ids]
    return SimpleNamespace(L=999,Q=543210,G=table(100000),R=table(1000),
                           O=[v*7999%50001 for v in ids],p=[v*1337 for v in ids],q=[10000-3*v for v in ids])


def test(n):
    a=tuple(range(1,n+1))
    counts=Counter()
    g=fixture(n)
    for b in permutations(a):
        _,groups,who,_=blocks(a,b)
        pred=[(x,y) for x,y in combinations(a,2) if b.index(x)<b.index(y)]
        def okay(w):
            return (all(min(x-1,b.index(x))<=i<=max(x-1,b.index(x)) for i,x in enumerate(w)) and
                    all(w.index(x)<w.index(y) for x,y in pred))
        counts['pairs']+=1
        for o in (0,1):
            initial,goal=(a,b) if o==0 else (b,a)
            reached=set()
            for group in groups:
                t=terminal_maps(a,b,group,o)
                for x,y in single(t):
                    reached.add((group[x],group[y]))
                for mirror in (0,1):
                    w=list(initial)
                    for x,y in script(t,mirror):
                        i,j=group[x],group[y]
                        w[i],w[j]=w[j],w[i]
                        assert okay(w)
                        counts['script_states']+=1
                    assert all(w[j]==goal[j] for j in group)
            direct=set()
            for i,j in combinations(range(n),2):
                w=list(initial)
                w[i],w[j]=w[j],w[i]
                if okay(w):
                    direct.add((i,j))
            assert direct==reached
            counts['valid_singles']+=len(direct)
        if n>=7:
            continue
        corners=[[y if u>=0 and mask>>u&1 else x for x,y,u in zip(a,b,who)]
                 for mask in range(1<<len(groups))]
        amounts=[physical(g,w) for w in corners]
        for c,group in enumerate(groups):
            if len(group)<3:
                continue
            records=local_words(g,a,b,groups,c,amounts)
            for key,(dh,dc,dr,*_) in records.items():
                for m,base in enumerate(corners):
                    if m>>c&1:
                        continue
                    z=base.copy()
                    others=a[:]
                    inside=list(others)
                    for i in group:
                        z[i]=inside[i]=(key>>(9*i))&511
                    assert okay(z)
                    h,cost,r=physical(g,z)
                    H,C,R=amounts[m]
                    assert cost-C==dc
                    for matrix,expected in [(g.G,h-H-dh),(g.R,r-R-dr)]:
                        corr=0
                        for i in range(n-1):
                            corr+=sum(sign*matrix[w[i]][w[i+1]]
                                      for sign,w in [(1,z),(-1,inside),(-1,base),(1,a)])
                        assert corr==expected
                    with localcontext() as ctx:
                        ctx.prec=50
                        B=10**13
                        def score(x,y,d):
                            return Decimal(x)*(-Decimal(y)/B-Decimal(d)/500000).exp()
                        assert reaches((h,cost,r),amounts[m],B)==(score(h,cost,r)>=score(*amounts[m]))
                    counts['mixed_checks']+=1
    return dict(n=n,**counts)


if __name__=='__main__':
    data=[test(n) for n in range(1,8)]
    print(data)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf8')==json.dumps(data,indent=2)+'\n'
