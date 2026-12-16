from scan import *
b={(x['case'],x['j']):x for x in read(out/'AL262-after.csv')}
rows=read(out/'lifetime.csv');assert len(rows)==len(b)
g=collections.defaultdict(list)
for row in rows:
    z=b[row['case'],row['j']]
    assert abs(float(z['delta'])-float(row['delta']))<1.e-8
    d=float(z['delay']);age=int(z['age'])
    for label,ok in [('all',True),('delayed',d>=1),('chasm',d>=5),('first5',1<=age<=5),('later',age>5),('early',age<0),('burst',d<.01),('single',int(z['calls'])==0)]:
        if ok:g[label].append(row)
ans=[];groups=[]
for label,items in g.items():
    by=collections.defaultdict(collections.Counter)
    for r in items:
        for k in list(r)[2:]:by[r['case']][k]+=float(r[k])
    for c,item in by.items():groups.append(dict(group=label,case=c,**item))
    x={k:sum(v[k] for v in by.values()) for k in list(rows[0])[2:]}
    col=lambda a:[v[a+'Arc']+v[a+'Cost'] for v in by.values()]
    f=col('first');l=col('last')
    ans.append(dict(group=label,n=len(items),cases=len(by),**x,firstCredit=sum(f),lastCredit=sum(l),firstPos=sum(y>1e-8 for y in f),lastPos=sum(y>1e-8 for y in l)))
    print(label,len(items),len(by),'delta',round(x['delta'],5),'arcs',*(round(x[k],5) for k in ['arcs','kept','stable','first']),'inversions',*(round(x[k],5) for k in ['inv','on','last','fresh']),'credit',round(sum(f),5),round(sum(l),5),'range',round(min(f),4),round(max(f),4),round(min(l),4),round(max(l),4))
save(out/'lifetime-summary.csv',ans);save(out/'lifetime-bycase.csv',groups)
