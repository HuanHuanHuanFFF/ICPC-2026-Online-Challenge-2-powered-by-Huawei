from scan import *
b={(x['case'],x['j']):x for x in read(out/'AL262-after.csv')}
rows=read(out/sys.argv[1])
g=collections.defaultdict(list)
for x in rows:
    v=b[x['case'],x['j']]
    assert abs(float(v['delta'])-float(x['target']))<1.e-8
    for name,ok in [('all',True),('delayed',float(v['delay'])>=1.),('follow5',1<=int(v['age'])<=5)]:
        if ok:g[name,int(x['mode']),int(x['budget']),int(x['dense'])].append(x)
ans=[]
for (name,mode,k,dense),v in sorted(g.items()):
    val=lambda key:np.array([float(x[key]) for x in v])
    d=val('target');u=np.minimum(d,val('gain'))
    info=dict(group=name,mode=mode,k=k,dense=dense,n=len(v),valid=int(val('valid').sum()),wins=int((val('gain')>1.e-8).sum()),recover=u.sum(),share=u.sum()/d.sum(),raw=val('gain').sum(),labels=val('labels').mean(),evalRate=val('trials').sum()/max(1.,val('before').sum()),us=val('ns').mean()/1000.)
    ans.append(info);print(*(round(x,5) if isinstance(x,float) else x for x in info.values()))
save(out/('summary-'+sys.argv[1]),ans)
