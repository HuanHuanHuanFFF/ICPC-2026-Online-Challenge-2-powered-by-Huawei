"""Without-replacement comparisons: provenance, multiplicities, physical clusters."""

from collections import Counter,defaultdict
from fractions import Fraction as F
from functools import lru_cache
from math import comb,prod
from json import loads,dumps
import gzip

from basis import choose,curve
from clusters import Geometry
from menu import menus,HERE,K,UNIT,FILTER


def restricted(g,geo):
    n=g.n
    keep={'all':range(n),
          'restricted':[i for i,r in enumerate(g.roles) if r&FILTER],
          'unique_record':[i for i,x in enumerate(g.frequency) if x==1],
          'only_one_role':[i for i,x in enumerate(g.roles) if len(x)==1],
          'star5':geo.stars}
    for label,L in geo.blocks.items():
        keep[label+'_best']=[min(x) for x in L]
        keep[label+'_sha']=[min(x,key=g.ids.__getitem__) for x in L]
    for role in sorted(set.union(*g.roles)):
        keep['role_'+role]=[i for i,R in enumerate(g.roles) if role in R]
    top=(n+9)//10
    keep['true_top10']=range(top)
    keep['true_top_half']=range((n+1)//2)
    keep['true_bottom_half']=range((n+1)//2,n)
    keep['without_top10']=range(top,n)
    keep['without_champion']=range(1,n)
    order=sorted(range(n),key=lambda x:(-g.h[x],x))
    keep['gain_top_half']=order[:(n+1)//2]
    keep['gain_bottom_half']=order[(n+1)//2:]
    return {t:sum(1<<j for j in v) for t,v in keep.items()}


def stats(series,n):
    out={}
    for k in K+('full',):
        t=n if k=='full' else k
        if t>n or n==0:
            continue
        lost=amount=0
        for (q,w),(a,b) in series.items():
            z=choose(w,t-q)
            lost+=z*a
            amount+=z*b
        assert 0<=lost<=comb(n,t)
        out[str(k)]=[comb(n,t),lost,amount]
    return dict(n=n,counts=out)


def repeats(g,buckets,by_freq):
    n=sum(g.frequency)
    poly=defaultdict(lambda:[0,0])
    for positions,free,gap in buckets:
        w=sum(num*(mask&free).bit_count() for num,mask in by_freq.items())
        factors=tuple(sorted(g.frequency[i] for i in positions))
        key=(w,factors)
        poly[key][0]+=1
        poly[key][1]+=gap
    # (1+z)^w times a product of ((1+z)^m - 1) over the required rows.
    series=defaultdict(lambda:[0,0])
    for (w,factors),(c,x) in poly.items():
        terms={w:1}
        for f in factors:
            work=Counter()
            for s,m in terms.items():
                work[s+f]+=m
                work[s]-=m
            terms=work
        for m,v in terms.items():
            series[0,m][0]+=v*c
            series[0,m][1]+=v*x
    return stats(series,n)


def shuffled(g,base):
    """Randomly assign the same multiplicity list to word identities, then sample labels."""
    freq=Counter(g.frequency)
    n=sum(g.frequency)
    s=freq[1]
    kmax=max(K)
    ways={(0,0):1}
    for mult in sorted(freq):
        if mult==1:
            continue
        coeffs=[(b,comb(mult,b)) for b in range(1,min(mult,kmax)+1)]
        for _ in range(freq[mult]):
            new=defaultdict(int,ways)
            for (k,d),x in ways.items():
                for b,c in coeffs:
                    if k+b>kmax:
                        break
                    new[k+b,d+1]+=c*x
            ways=new
    hits,amounts=curve(g.n,base)
    result={}
    for k in K:
        if k>n:
            continue
        distinct=Counter()
        for (t,d),x in ways.items():
            if t<=k and k-t<=s:
                distinct[d+k-t]+=x*comb(s,k-t)
        assert sum(distinct.values())==comb(n,k)
        dbar=sum(F(d*x,comb(n,k)) for d,x in distinct.items())
        prob=sum(F(hits[d]*x,comb(n,k)*comb(g.n,d)) for d,x in distinct.items())
        loss=sum(F(amounts[d]*x,comb(n,k)*comb(g.n,d)*UNIT) for d,x in distinct.items())
        result[str(k)]=[str(prob),str(loss),str(dbar)]
    return result


@lru_cache(maxsize=65536)
def kernel(parts):
    p=[1]
    for size,d in parts:
        p=[size*a+d*b for a,b in zip(p+[0],[0]+p)]
    return p


def distinct(g,blocks,buckets):
    """Choose k distinct components uniformly, then one uniform word per chosen component."""
    singles=sum(1<<x[0] for x in blocks if len(x)==1)
    many=[(len(s),sum(1<<x for x in s)) for s in blocks if len(s)>1]
    group={x:j for j,s in enumerate(blocks) for x in s}
    M=prod(m for m,_ in many)
    partial=defaultdict(lambda:[0,0])
    for required,free,gap in buckets:
        q=len(required)
        if len({group[x] for x in required})<q:
            continue
        fixed=sum(1<<x for x in required)
        full=(singles&free).bit_count()
        mix=[]
        mult=1
        for m,mask in many:
            if fixed&mask:
                continue
            d=(free&mask).bit_count()
            if d==m:
                full+=1
            if d in (0,m):
                mult*=m
            else:
                mix.append((m,d))
        record=partial[q,full,tuple(sorted(mix))]
        record[0]+=mult
        record[1]+=mult*gap
    series=defaultdict(lambda:[0,0])
    for (q,w,part),(c,x) in partial.items():
        for j,v in enumerate(kernel(part)):
            series[q+j,w][0]+=v*c
            series[q+j,w][1]+=v*x
    n=len(blocks)
    out={}
    for t in K+('full',):
        k=n if t=='full' else t
        if k>n:
            continue
        count=amount=0
        for (q,w),(v,x) in series.items():
            z=choose(w,k-q)
            count+=z*v
            amount+=z*x
        assert 0<=count<=M*comb(n,k)
        out[str(t)]=[M*comb(n,k),count,amount]
    return dict(n=n,counts=out)


def table(g):
    geo=Geometry(g)
    masks=restricted(g,geo)
    by_freq=defaultdict(int)
    for i,v in enumerate(g.frequency):
        by_freq[v]|=1<<i
    triples=[((a,j) if a==i else (a,i,j),free,g.l[a]-g.l[j]) for a,i,j,free in g.buckets()]
    packed=[(sum(1<<x for x in force),len(force),free,gap) for force,free,gap in triples]
    result={}
    seen={}
    for key,mask in masks.items():
        if mask not in seen:
            series=defaultdict(lambda:[0,0])
            for fixed,q,free,gap in packed:
                if fixed&mask==fixed:
                    x=series[q,(free&mask).bit_count()]
                    x[0]+=1
                    x[1]+=gap
            if key=='all':
                base=series
            seen[mask]=stats(series,mask.bit_count())
        result[key]=seen[mask]
    result['records']=repeats(g,triples,by_freq)
    result['uniform5']=distinct(g,geo.blocks['5pct'],triples)
    null=shuffled(g,base)
    return dict(versions=result,null=null,kind=g.kind,geometry=geo.describe())


def summarize(rows,k_min=50):
    names=sorted(set(k for w in rows.values() for k in w['versions']))
    report={}
    for variant in names:
        active=[name for name,g in rows.items() if variant in g['versions'] and g['versions'][variant]['n']>=k_min]
        if not active:
            continue
        item={}
        for choice in ('all',variant):
            stats={}
            for t in K+('full',):
                if isinstance(t,int) and t>k_min:
                    continue
                vals=[rows[g]['versions'][choice]['counts'][str(t)] for g in active]
                p=sum(F(x,c) for c,x,y in vals)/len(active)
                v=sum(F(y,c*UNIT) for c,x,y in vals)/len(active)
                stats[str(t)]=[float(p),float(v),sum(x>0 for c,x,y in vals)]
            item[choice]=stats
        report[variant]=dict(tables=len(active),names=active,values=item)
    return report


def report():
    results={g.name:table(g) for g in menus(edges=True) if g.n>=50}
    null={str(k):[float(sum(F(r['null'][str(k)][j]) for r in results.values())/len(results))
                  for j in range(3)] for k in K}
    return dict(matched50=summarize(results),matched20=summarize(results,20),shuffled=null),results


if __name__=='__main__':
    summary,raw=report()
    (HERE/'controls.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,separators=(',',':')))
