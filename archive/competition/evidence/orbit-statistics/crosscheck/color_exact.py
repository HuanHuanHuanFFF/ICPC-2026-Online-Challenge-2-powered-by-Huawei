"""Exact full-color counts, by independent cyclic orders and by mixed minors."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from functools import lru_cache
from itertools import permutations, product
from json import loads,dumps
from math import comb, prod, factorial
from pathlib import Path

HERE=Path(__file__).resolve().parent


def determinant(a):
    # Fraction-free elimination on integer matrices.
    n,scale,sign=len(a),1,1
    if not n:
        return 1
    for i in range(n-1):
        pivot=next((r for r in range(i,n) if a[r][i]),None)
        if pivot is None:
            return 0
        if pivot!=i:
            sign=-sign
            a[pivot],a[i]=a[i],a[pivot]
        for r in range(i+1,n):
            for j in range(i+1,n):
                a[r][j]=(a[r][j]*a[i][i]-a[r][i]*a[i][j])//scale
        scale=a[i][i]
    return sign*a[-1][-1]


@lru_cache(maxsize=None)
def weights(m):
    # Polynomial expectation on the grid 0..m-1, E[t^r]=1/binom(m-1,r).
    result=[]
    for x in range(m):
        f=[1]
        den=1
        for y in range(m):
            if x!=y:
                f=[a-y*b for a,b in zip([0]+f,f+[0])]
                den*=x-y
        result.append(sum(F(a,den*comb(m-1,r)) for r,a in enumerate(f)))
    assert sum(result)==1
    return result


def mixed(w,p):
    n=len(w)
    inv={y:x for x,y in enumerate(p)}
    m=Counter(w)
    grid=[weights(m[i]) for i in range(len(m))]
    value=F(0)
    for t in product(*(range(len(row)) for row in grid)):
        mult=prod(row[x] for row,x in zip(grid,t))
        if not mult:
            continue
        mat=[[m[w[j]]*((i==j)+t[w[j]]*(inv[i]==j))
              -(1+t[w[j]])*(w[inv[i]]==w[j]) for j in range(n-1)] for i in range(n-1)]
        value+=mult*determinant(mat)
    return value/prod(m[x] for x in w[:-1])


def constrained(w,p,arcs):
    # Probability of all requested local arcs AND one physical cycle.
    local=dict(arcs)
    physical={x:p[y] for x,y in local.items()}
    assert len(local)==len(set(local.values()))==len(arcs)
    assert all(w[x]==w[y] for x,y in arcs)
    tail=[x for x in range(len(w)) if x not in local]
    index={x:i for i,x in enumerate(tail)}
    prev={y:x for x,y in arcs}
    f,g={},{}
    for x in tail:
        y=x
        while y in prev:
            y=prev[y]
        f[x]=y
    active=set()
    for x in f.values():
        y=p[x]
        while y in physical:
            active.add(y)
            y=physical[y]
        g[x]=y
    if len(active)<len(arcs):
        return F(0)
    reduced=tuple(w[x] for x in tail)
    q=tuple(index[g[f[x]]] for x in tail)
    weight=prod(F(factorial(reduced.count(i)-1),factorial(w.count(i)-1)) for i in set(w))
    return weight*mixed(reduced,q)


def jump_mass(w,p):
    total=F(0)
    for i,x in enumerate(w):
        if x==w[p[i]] and w.count(x)>3:
            total+=constrained(w,p,((i,p[i]),))
            for u,y in enumerate(w):
                if x==y and u!=i and u!=p[i]:
                    total+=constrained(w,p,((p[i],u),(u,i)))
    return total


def direct(w,p,axes=False):
    n=len(w)
    groups=[[i for i,x in enumerate(w) if x==c] for c in range(max(w)+1)]
    all_n=ok=short=jumps=0
    single=Counter()
    for tail in product(*(permutations(g[1:]) for g in groups)):
        cycles=[(g[0],)+a for g,a in zip(groups,tail)]
        sigma=[0]*n
        for orbit in cycles:
            for i,j in zip(orbit,orbit[1:]+orbit[:1]):
                sigma[i]=j
        q=[p[y] for y in sigma]
        all_n+=1
        v,r=q[0],1
        while v:
            v=q[v]
            r+=1
        if r<n:
            continue
        ok+=1
        if axes:
            jumps+=sum(int(q[x]==p[p[x]])+int(q[q[x]]==p[x]) for x in range(n)
                       if len(groups[w[x]])>3)
            for h in product(*(range(len(g)%2==0,len(g),1+(len(g)%2==0)) for g in groups)):
                mid=[0]*n
                for orbit,t in zip(cycles,h):
                    for i,x in enumerate(orbit):
                        mid[x]=p[orbit[(t-i)%len(orbit)]]
                one=sum(i==x for i,x in enumerate(mid))
                two=sum(x>i and mid[x]==i for i,x in enumerate(mid))
                short+=one+two
                single[one,two]+=1
    return F(ok,all_n),F(short,single.total()) if single else None,all_n,F(jumps,all_n)


def fixed_words(n,limit):
    def canonical(seq):
        new={}
        return tuple(new.setdefault(c,len(new)) for c in seq)
    def grow(w,k):
        if len(w)==n:
            if (n-k)%2 or min(Counter(w).values())<2:
                return
            if all(w<=canonical(w[i:]+w[:i]) for i in range(1,n)):
                yield w
            return
        for x in range(min(k+1,limit)):
            yield from grow(w+(x,),max(x+1,k))
    yield from grow((0,),1)


def triple_key(w):
    counts=Counter(zip(w,w[1:]+w[:1],w[2:]+w[:2]))
    return min(tuple(sorted((p[i],p[j],p[k],v) for (i,j,k),v in counts.items()))
               for p in permutations(range(max(w)+1)))


def physical_colors():
    orders=loads((HERE.parent/'orders.json').read_bytes())['pairs']
    observed=loads((HERE.parent/'colors.json').read_bytes())
    idx={k:i for i,k in enumerate(observed['columns'])}
    panels=defaultdict(Counter)
    for row,run in zip(orders,observed['runs'],strict=True):
        tag='REC' if row['panel']=='REC' else row['member']
        labels=[g for g,m in enumerate(row['lengths']) for i in range(m)]
        m=row['lengths']
        edges=Counter(zip(labels,(labels[t] for t in row['p'])))
        trace1=sum(F(edges[j,j],v) for j,v in enumerate(m))
        trace2=sum(F(e*edges[j,i],m[i]*m[j]) for (i,j),e in edges.items())/2
        jumps=sum(F(2*edges[j,j],v) for j,v in enumerate(m) if v>=4)
        for k,ref in [('one',trace1),('two',trace2),('short',trace1+trace2),('jumps',jumps)]:
            panels[tag][k+'_leading']+=float(ref)
            estimate=run['moments'][idx[k]][0]/run['accepted']
            panels[tag][k+'_color']+=estimate
            panels[tag][k+'_abs']+=abs(float(ref)-estimate)
        panels[tag]['rows']+=1
    return panels


def report():
    groups=defaultdict(list)
    tests=Counter()
    summary=[]
    for n in range(3,10):
        p=list(range(1,n))+[0]
        rows=0
        for w in fixed_words(n,n//2):
            v,s,a,mass=direct(w,p,True)
            assert mixed(w,p)==v
            if n<=8:
                assert jump_mass(w,p)==mass
                tests['forced_jump_checks']+=1
            rows+=1
            tests['cyclic_trials']+=a
            tests['color_words']+=1
            tests['feasible']+=bool(v)
            groups[triple_key(w)].append(dict(w=''.join(map(str,w)),p=str(v),short=str(s)))
            summary.append((w,v,s))
        tests['words_n'+str(n)]=rows
    for p in ((0,2,1,4,3),(1,0,3,2,4),(0,1,3,4,2),(1,2,3,4,0)):
        for w in ((0,1,0,1,1),(0,1,1,1,1),(0,1,2,1,2)):
            assert mixed(w,p)==direct(w,p)[0]
            tests['extra_base']+=1
    bad=[v for v in groups.values() if len({x['p'] for x in v})>1]
    eligible=[v for v in groups.values() if len({x['short'] for x in v if x['p']!='0'})>1]
    return dict(tests=tests, count_different_probability=len(bad), count_different_short=len(eligible),
                first_probability=bad[:1],first_short=eligible[:1],estimate=physical_colors(),
                details=[[''.join(map(str,w)),str(p),str(s)] for w,p,s in summary])


if __name__=='__main__':
    print(dumps(report(),separators=(',',':')))
