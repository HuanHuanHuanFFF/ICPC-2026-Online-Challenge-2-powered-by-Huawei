from scan import *
data=read(out/'block.csv')
b={(r['case'],int(r['j'])):r for r in read(out/'AL262-after.csv')}
ans=[]
for name,cond in [('all',lambda x:True),('delayed',lambda x:float(x['delay'])>=1),('burst',lambda x:float(x['delay'])<.01)]:
    for j in range(3):
        v=[r for r in data if int(r['arm'])==j and cond(b[r['case'],int(r['t'])])]
        measure=lambda key:np.array([float(r[key]) for r in v])
        a=measure('delta')
        info=dict(group=name,arm=j,n=len(v),improve=(a>1.e-8).sum(),total=a.sum(),meanSize=measure('size').mean(),labels=measure('nodes').mean(),over=measure('over').sum(),us=measure('ns').mean()/1000.)
        ans.append(info);print(info)
save(out/'block-summary.csv',ans)
