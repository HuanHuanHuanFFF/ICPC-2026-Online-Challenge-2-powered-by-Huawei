from scan import *
traces={(r['case'],r['j']):r for r in read(out/'AL262-after.csv')}
rows=read(out/'lifetime.csv')
def assess(key):
    bag=collections.defaultdict(lambda:[collections.Counter(),collections.Counter()])
    for x in rows:
        meta=traces[x['case'],x['j']]
        t=key(meta);arm=int(float(meta['delay'])>=1.)
        for field in ['arcs','kept','stable','first','delta','inv','stayed','last','fresh']:
            if field in x:bag[t][arm][field]+=float(x[field])
        bag[t][arm]['events']+=1
    ans=dict(strata=len(bag),overlap=0,n0=0,n1=0,a0=0,a1=0)
    measures=['stable','kept','first']
    for field in measures:ans[field+'0']=ans[field+'1']=0.
    total=0.
    for x,y in bag.values():
        if not x['arcs'] or not y['arcs']:continue
        ans['overlap']+=1;ans['n0']+=x['events'];ans['n1']+=y['events']
        ans['a0']+=x['arcs'];ans['a1']+=y['arcs']
        weight=min(x['arcs'],y['arcs'])
        total+=weight
        for k in measures:
            ans[k+'0']+=weight*x[k]/x['arcs'];ans[k+'1']+=weight*y[k]/y['arcs']
    for field in measures:
        ans[field+'0']/=total;ans[field+'1']/=total
    return dict(weight=total,**ans)
def split(z):
    return max(1,int(z['d'])).bit_length()
def phase(z):
    return min(4,int(float(z['t'])//20))
reports=[]
for name,f in [('raw',lambda r:0),('case',lambda r:r['case']),('size',split),('phase',phase),('phase-size',lambda r:(phase(r),split(r))),('case-size',lambda r:(r['case'],split(r))),('all',lambda r:(r['case'],phase(r),split(r)))]:
    d=dict(rule=name,**assess(f))
    print(name,d['n0'],d['n1'],d['weight'],*(round(d[k],4) for k in ['stable0','stable1','kept0','kept1','first0','first1']))
    reports.append(d)
save(out/'strata.csv',reports)
