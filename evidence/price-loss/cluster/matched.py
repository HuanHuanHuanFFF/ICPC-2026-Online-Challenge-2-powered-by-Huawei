"""Given the same true champion and price setter, redraw the remaining observations."""

from collections import Counter,defaultdict
from bisect import insort,bisect_left
from fractions import Fraction as F
from itertools import combinations
from json import loads,dumps
from math import comb
import gzip

from basis import choose
from menu import HERE,menus
from clusters import Geometry
from verify import inspect_truth,subset

K=50
LABELS=('quality_top10','quality_bottom_half','true_top10','cheaper','next','role','group','near','component')


def summarize(g,geometry):
    counts=Counter()
    m=g.n
    for block in geometry.blocks['5pct']:
        counts.update(components=1,rows=len(block))
        if len(block)<2:
            continue
        first,last=min(block),max(block)
        common=bool(set.intersection(*(g.roles[x] for x in block)))
        fine=bool(set.intersection(*(g.groups[x] for x in block)))
        top=10*first<m<=10*last
        half=2*first<m<=2*last
        aligned=g.h[first]==max(g.h[x] for x in block)
        labels=dict(common=common,fine=fine,cross_top10=top,cross_half=half,aligned=aligned,nontrivial=1)
        counts.update(labels)
        counts.update({key+'_rows':value*len(block) for key,value in labels.items()})
        counts['width_sum']+=last-first
    return counts


def table(g,k,known):
    geo=Geometry(g)
    shape=summarize(g,geo)
    n,h,d,b=g.n,g.h,g.d,g.b
    quality=sorted(-x for x in h)
    rank=[bisect_left(quality,-x) for x in h]
    high=sum(10*v<n for v in rank)
    expected=comb(n,k)-choose(n-high,k)
    coeff={(m,s):choose(m,s) for m in range(n+1) for s in (k-1,k-2,k-3)}
    weight={s:[choose(v,s-1) for v in range(n)] for s in (k-1,k-2)}
    totals=defaultdict(lambda:defaultdict(Counter))
    discrepancy=defaultdict(Counter)
    ordering=sorted(range(n),key=lambda i:(h[i],-i))
    lost=0
    labels={}
    for a in range(n-k+1):
        peak=max(h[a:])
        thresholds=sorted(((h[a]-h[x])*b//(d[a]-d[x]),x)
                    for x in range(a+1,n) if d[x]<d[a] and (h[a]-h[x])*b<peak*(d[a]-d[x]))
        if not thresholds:
            continue
        names=[()]*n
        for x in range(a+1,n):
            mask=(10*rank[x]<n,2*rank[x]>=n,10*x<n,d[x]<d[a],x==a+1,
                  bool(g.roles[a]&g.roles[x]),bool(g.groups[a]&g.groups[x]),
                  geo.d[a][x]<=geo.cut['5pct'],geo.group[a]==geo.group[x])
            names[x]=tuple(z for z,v in zip(LABELS,mask) if v)
        labels[a]=names
        pool=[]
        present=Counter()
        active=Counter()
        live=0
        for i in ordering:
            if i<a:
                continue
            if i==a or h[i]>h[a]:
                s=k-1-int(i!=a)
                while live<len(thresholds) and thresholds[live][0]<h[i]:
                    x=thresholds[live][1]
                    assert h[x]<h[a]
                    live+=1
                    active.update(names[x])
                m=len(pool)
                if s and m>=s and live:
                    allsets=coeff[m,s]
                    bad=allsets-coeff[m-live,s]
                    lost+=bad
                    # Distances multiplied by the number of failing submenus in this stratum.
                    overlap1=overlap2=0
                    passed_ids=sorted((x for _,x in thresholds[:live]),
                                      key=lambda x:(h[i]*d[x]-h[x]*b,x))
                    for j,v in enumerate(passed_ids,1):
                        as_first=weight[s][m-1-bisect_left(pool,v)]
                        as_returned=weight[s][m-j]
                        overlap1+=min(live*as_returned,bad)
                        overlap2+=min(as_first*bad,as_returned*allsets)
                    discrepancy['active'][live]+=bad*live-overlap1
                    discrepancy['first'][allsets]+=bad*allsets-overlap2
                    for q in range(2,min(s,live)+1):
                        mass=comb(live,q)*choose(m-live,s-q)
                        discrepancy['multiple'][1]+=mass
                        discrepancy['coupling'][q]+=(q-1)*mass
                    uniform=totals['uniform'][m]
                    for label,number in present.items():
                        uniform[label]+=bad*number
                    passed=totals['active'][live]
                    for label,number in active.items():
                        passed[label]+=bad*number
                    # First in true rank among the remaining (unforced) observations.
                    grouped=defaultdict(int)
                    row=weight[s]
                    for t,x in enumerate(pool[:m-s+1]):
                        grouped[names[x]]+=row[m-1-t]
                    assert sum(grouped.values())==allsets
                    earliest=totals['first'][allsets]
                    for keys,num in grouped.items():
                        contribution=bad*num
                        for label in keys:
                            earliest[label]+=contribution
            if i!=a:
                insort(pool,i)
                present.update(names[i])
    returned=totals['returned'][1]
    reference=0
    for a,i,j,w in g.buckets():
        v=choose(w.bit_count(),k-2-int(a!=i))
        reference+=v
        if v:
            for label in labels[a][j]:
                returned[label]+=v
    assert reference==lost==known['events'].get('error',[0])[0]
    result={}
    for kind,stats in totals.items():
        result[kind]={key:str(sum((F(count[key],den) for den,count in stats.items()),F(0))) for key in LABELS}
    if lost and 'next_matched' in known:
        assert F(result['first']['next'])==F(known['next_matched'])
        assert F(result['active']['cheaper'])==lost
    bounds={tag:sum((F(x,d) for d,x in discrepancy[tag].items()),F(0))
            for tag in ('active','first','multiple','coupling')}
    assert bounds['active']<=bounds['coupling']<=bounds['multiple']<=lost
    return dict(den=comb(n,k),miss=lost,has_top=expected,counts=result,components=shape,
                tv={k:str(x) for k,x in bounds.items()})


def direct(g,k):
    strata=defaultdict(lambda:defaultdict(Counter))
    discrepancy=Counter()
    total=miss=0
    for rows in combinations(range(g.n),k):
        total+=1
        a,i,j=inspect_truth(g,rows)
        t=strata[a,i]
        extra=set(rows)-{a,i}
        if extra:
            t['first'][min(extra)]+=1
        if a==j:
            continue
        t['returned'][j]+=1
        miss+=1
        live=[x for x in extra if (g.h[x]-g.h[a])*g.b>g.h[i]*(g.d[x]-g.d[a])]
        assert j in live
        discrepancy['multiple']+=len(live)>1
        discrepancy['coupling']+=F(len(live)-1,len(live))
        for x in live:
            t['active'][x]+=F(1,len(live))
    for t in strata.values():
        count=sum(t['returned'].values())
        if not count:
            continue
        for tag in ('first','active'):
            v=sum(t[tag].values())
            covered=sum(min(F(y),F(count*t[tag][x],v)) for x,y in t['returned'].items())
            discrepancy[tag]+=count-covered
    known=dict(events={'error':[miss]})
    return total,known,discrepancy


def run():
    prior=loads(gzip.decompress((HERE/'pivots.json.gz').read_bytes()))
    evidence=loads((HERE/'shape.json').read_bytes())['tables']
    rows={}
    audited=Counter()
    for g in menus(edges=True):
        small=subset(g,evidence[g.name])
        if small.n>=2:
            k=min(small.n,5)
            total,known,tv=direct(small,k)
            predicted=table(small,k,known)
            assert all(F(value)==tv[tag] for tag,value in predicted['tv'].items())
            audited.update(subsets=total,miss=known['events']['error'][0],menus=1)
        if g.n>=K:
            rows[g.name]=table(g,K,prior[g.name][str(K)])
    components=Counter()
    totals=defaultdict(Counter)
    baseline=errors=F(0)
    for row in rows.values():
        components.update(row['components'])
        baseline+=F(row['has_top'],row['den'])
        errors+=F(row['miss'],row['den'])
        for kind,sub in row['counts'].items():
            totals[kind].update({key:F(value)/row['den'] for key,value in sub.items()})
    summary={kind:{key:float(totals[kind][key]/errors) for key in LABELS} for kind in totals}
    discrepancy={tag:float(sum(F(row['tv'][tag])/row['den'] for row in rows.values())/errors)
                 for tag in ('first','active','coupling','multiple')}
    return dict(k=K,baseline_max_quality_top10=float(baseline/len(rows)),
                miss=float(errors/len(rows)),conditional=summary,components=components,
                tv=discrepancy,direct=audited),rows


if __name__=='__main__':
    summary,raw=run()
    (HERE/'matched.json.gz').write_bytes(gzip.compress(dumps(raw,separators=(',',':')).encode(),mtime=0))
    print(dumps(summary,indent=2))
