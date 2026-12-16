from scan import *
rows=read(out/'partial.csv')
base={(r['case'],r['j']):r for r in read(out/'AL262-after.csv')}
assert len(rows)==17*len(base)
g=collections.defaultdict(list)
for r in rows:
    arm=int(r['arm']);info=base[r['case'],r['j']]
    assert abs(float(info['delta'])-float(r['target']))<1.e-8
    for key,ok in [('all',True),('delayed',float(info['delay'])>=1.),('follow5',1<=int(info['age'])<=5)]:
        if ok:g[key,arm].append(r)
summary=[]
for (k,j),v in sorted(g.items()):
    a=lambda f:np.array([float(r[f]) for r in v])
    delta=a('target');z=np.minimum(delta,a('gain'))
    d=dict(group=k,arm=j,n=len(v),known=a('pieces').mean(),valid=a('valid').sum(),total=delta.sum(),gain=z.sum(),fraction=z.sum()/delta.sum(),add=a('gain').sum(),us=a('ns').mean()/1000)
    summary.append(d);print(*(round(x,5) if isinstance(x,float) else x for x in d.values()))
save(out/'partial-summary.csv',summary)
