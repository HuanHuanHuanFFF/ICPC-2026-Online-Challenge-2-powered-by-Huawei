"""Every frozen parent, same frozen score table. No new permutation or timing work."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
from collections import Counter,defaultdict
import gzip
import json

from bounds import nexp,scale,diff,show

BASE=Path(__file__).resolve().parent
FILE=BASE/'records'/'bills.json.gz'
SHA='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
FILTER={'REC','past-final','clock-end','archived','root','label','ridgeDev','poolDev'}
assert sha256(FILE.read_bytes()).hexdigest()==SHA


def measure(name,table,which):
    rows=table['readings']
    ids=sorted(h for h,d in rows.items() if not which or not FILTER.isdisjoint(d['roles']))
    n=len(ids)
    if not n:
        return None
    base=500000*table['B']
    num=table['Q']+100000*(table['n']-1)
    h=[rows[key]['g']+table['Q'] for key in ids]
    d=[rows[key]['C']*500000+rows[key]['r']*table['B'] for key in ids]
    assert min(h)>=1000
    # A strict rational interval, no floating ranking or inherited rank.
    bounds=[scale(F(100*x,num),nexp(F(y,base))) for x,y in zip(h,d)]
    assert all(abs(F(rows[key]['score'])-bounds[i][0])<F(1,10**21) for i,key in enumerate(ids))
    order=sorted(range(n),key=lambda i:bounds[i][0],reverse=True)
    for i,j in zip(order,order[1:]):
        assert (h[i],d[i])==(h[j],d[j]) or bounds[i][0]>bounds[j][1]
    champ=order[0]
    x,y=h[champ],d[champ]
    floor=F(0)
    cap=None
    for v,t in zip(h,d):
        if y==t:
            assert x>=v
        if t>y:
            floor=max(floor,F((v-x)*base,t-y))
        if t<y:
            cap=min(cap or F(10**30),F((v-x)*base,t-y))
    assert cap is None or floor<=cap
    def same(i,j):return (h[i],d[i])==(h[j],d[j])
    result={'name':name,'zero':not any(table['diagonal']),'n':n,'h_star':x,
            'interval_milli':[str(floor),str(cap)],'champion_sha':ids[champ]}
    counts=Counter()
    leading=order[(n-1)//10]
    worst=None
    sumlo=sumhi=F(0)
    tickets=defaultdict(list)
    labels=[]
    for number,parent in enumerate(order):
        price=h[parent]
        top=number<=(n-1)//10 or same(parent,leading)
        vals=[v*base-price*t for v,t in zip(h,d)]
        mx=max(vals)
        winners=[i for i in order if vals[i]==mx]
        chosen=winners[0]
        final=chosen if bounds[chosen][0]>bounds[parent][0] else parent
        m=same(chosen,champ)
        assert m==(price>=floor and (cap is None or price<=cap))
        labels.append(f'{ids[parent]} {price} {ids[chosen]} {ids[final]} {int(top)}')
        counts['all']+=1
        counts['top']+=top
        counts['price_ties']+=len(winners)>1
        counts['first_pass_miss']+=not m
        if same(final,champ):
            continue
        under=price<floor
        assert under or (cap is not None and price>cap)
        counts['small_parent_h' if under else 'large_parent_h']+=1
        counts['retained_loss']+=1
        counts['top_loss']+=top
        counts['returned_parent']+=final==parent
        lo,hi=diff(bounds[champ],bounds[final])
        assert lo>0
        sumlo+=lo
        sumhi+=hi
        for threshold in ('0.0001','0.001','0.01','0.1'):
            assert lo>F(threshold) or hi<F(threshold)
            counts['more_than_'+threshold]+=lo>F(threshold)
        if worst is None or lo>worst[0]:
            worst=(lo,hi,parent,chosen,final,top)
        if top:
            tickets['top'].append((lo,hi))
    result['counts']={k:v for k,v in sorted(counts.items()) if v}
    result['sum']=show(sumlo,sumhi,19)
    if tickets['top']:
        result['top_max']=show(*max(tickets['top']),19)
    if worst:
        lo,hi,b,w,f,top=worst
        result['max']=show(lo,hi,19)
        result['case']={'top':top,'parent':ids[b],'chosen':ids[w],'retained':ids[f],
                        'h_milli':[h[i] for i in (b,w,f,champ)],
                        'exact_penalty':[str(F(d[i],base)) for i in (b,w,f,champ)],
                        'raw_score':[show(*bounds[i],17) for i in (b,w,f,champ)]}
    result['parent_comparisons_sha']=sha256(('\n'.join(labels)+'\n').encode()).hexdigest()
    return result


def summary(items):
    counts=Counter()
    stats=Counter()
    totals=[F(0),F(0)]
    means=[F(0),F(0)]
    for r in items:
        counts.update(r['counts'])
        for flag in ('first_pass_miss','retained_loss','top_loss','small_parent_h','large_parent_h'):
            stats[flag]+=r['counts'].get(flag,0)>0
        for j in (0,1):
            totals[j]+=F(r['sum'][j])
            means[j]+=F(r['sum'][j])/r['n']
    def worst(key):
        z=max((F(r[key][0]),r['name'],r[key]) for r in items if key in r) if any(key in r for r in items) else None
        return z[1:] if z else []
    return {'tables':len(items),'graphs':dict(stats),'parents':dict(counts),
            'mean_equal_menus':show(*(x/len(items) for x in means),15),
            'mean_equal_words':show(*(x/counts['all'] for x in totals),15),
            'maximum':worst('max'),'top_maximum':worst('top_max')}


def record():
    graphs=json.loads(gzip.decompress(FILE.read_bytes()))['graphs']
    report={'source':SHA}
    for flag in (False,True):
        items=[x for name,v in sorted(graphs.items()) if (x:=measure(name,v,flag))]
        report['restricted' if flag else 'all']={
          'summaries':{'all':summary(items),'10':summary([x for x in items if x['n']>=10]),
                       'zero':summary([x for x in items if x['zero']]),
                       'zero10':summary([x for x in items if x['zero'] and x['n']>=10])},
          'per_table':items}
    return report


if __name__=='__main__':
    print(json.dumps(record(),indent=2))
