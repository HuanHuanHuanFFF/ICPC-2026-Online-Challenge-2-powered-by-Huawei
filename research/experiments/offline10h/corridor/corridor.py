from scan import *
def report(name):
    rows=read(out/name)
    data={(r['case'],int(r['j'])):r for r in read(out/'AL262-after.csv')}
    def info(r):return data[(r['case'],int(r['j']))]
    m=collections.defaultdict(list)
    for r in rows:
        assert info(r)['case']==r['case']
        if int(r['mode'])==-1:assert abs(float(r['reference'])-float(info(r)['delta']))<1.e-7
        m[int(r['mode']),int(r['k'])].append(r)
    ans=[]
    for label,filt in [('all',lambda u:True),('delayed',lambda u:float(u['delay'])>=1),('follow5',lambda u:1<=int(u['age'])<=5)]:
        for j in [-1,1,4,16]:
            for k in range(1,6):
                items=[r for r in m[j,k] if filt(info(r))]
                if not items:continue
                avg=lambda x:np.mean([float(r[x]) for r in items])
                target=sum(float(info(r)['delta']) for r in items)
                recovered=sum(min(float(r['gain']),float(info(r)['delta'])) for r in items)
                row=dict(group=label,donor=j,k=k,n=len(items),wins=sum(float(r['gain'])>1.e-8 for r in items),done=sum(int(r['done']) for r in items),valid=sum(int(r['valid']) for r in items),covered=sum(int(info(r)['width'])<=k for r in items) if j==-1 else -1,target=target,won=recovered,share=recovered/target,add=sum(float(r['gain']) for r in items),us=avg('ns')*1.e-3,p95=np.quantile([float(r['ns']) for r in items],.95)*1.e-3,labels=avg('labels'))
                ans.append(row)
                print(*(round(v,5) if isinstance(v,float) else v for v in row.values()))
    save(out/('summary-'+name),ans)
if __name__=='__main__':report(sys.argv[1])
