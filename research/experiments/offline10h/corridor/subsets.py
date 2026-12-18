from scan import *
def report(name):
    base={(r['case'],r['j']):r for r in read(out/'AL262-after.csv')}
    rows=read(out/name)
    assert len(rows)==16*sum(int(x['d'])>=4 for x in base.values())
    ans=[]
    grouped=collections.defaultdict(list)
    for r in rows:grouped[int(r['mode']),int(r['size'])].append(r)
    f=lambda r:base[r['case'],r['j']]
    for label,cond in [('delayed',lambda r:float(r['delay'])>=1.),('follow5',lambda r:1<=int(r['age'])<=5),('wide',lambda r:int(r['d'])>=21),('all',lambda r:True)]:
        for mode in range(8):
            for size in [12,18]:
                sub=[r for r in grouped[mode,size] if cond(f(r))]
                target=sum(float(f(r)['delta']) for r in sub)
                gain=sum(min(float(r['gain']),float(f(r)['delta'])) for r in sub)
                ret=dict(group=label,mode=mode,width=size,n=len(sub),recall=sum(int(r['overlap']) for r in sub)/sum(int(r['d']) for r in sub),hit=sum(float(r['gain'])>1e-8 for r in sub),target=target,gain=gain,ratio=gain/target,excess=sum(float(r['gain']) for r in sub),us=sum(float(r['time']) for r in sub)/len(sub)*1e-3)
                ans.append(ret)
                print(*(round(x,5) if isinstance(x,float) else x for x in ret.values()))
    save(out/('summary-'+name),ans)
if __name__=='__main__':report(sys.argv[1])
