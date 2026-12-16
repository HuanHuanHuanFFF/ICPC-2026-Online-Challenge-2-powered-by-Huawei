from scan import *
def market():
    base={(r['case'],r['j']):r for r in read(out/'AL262-after.csv')}
    rows=read(out/'market.csv')
    assert len(rows)==8*sum(int(x['d'])>=21 for x in base.values())
    table=[]
    for name,cond in [('delayed',lambda r:float(r['delay'])>=1.),('rest',lambda r:float(r['delay'])<1.)]:
        for mode in range(8):
            f=lambda r:base[r['case'],r['j']]
            items=[r for r in rows if int(r['mode'])==mode and cond(f(r))]
            src=sum(int(r['k'])+1 for r in items)
            D=sum(float(f(r)['delta']) for r in items)
            gain=sum(min(float(r['gain']),float(f(r)['delta'])) for r in items)
            x=dict(mode=mode,group=name,pairs=len(items),ports=src,**{k:sum(int(r[k]) for r in items)/src for k in ('match','allowed','top1','top3','top10','d3','d10')},path=sum(int(r['path']) for r in items),valid=sum(int(r['valid']) for r in items),denominator=D,recovered=gain,us=np.mean([(int(r['geom'])+int(r['ns']))/1000 for r in items]))
            table.append(x)
            print(*(k if not isinstance(k,float) else round(k,4) for k in x.values()))
    save(out/'market-summary.csv',table)
if __name__=='__main__':market()
