"""Evaluate a true tail, without changing earlier choices or booking it as a paid sweep."""
from slope import *
import seam
def roots():
    db=seam.archive()
    best=read(HERE/'evidence/front1-valid.csv')
    for row in best:
        name=row['case'];z,h=run.readcase(name)
        assert h==row['input_sha']
        yield name,z,h,[(x.split('__')[1]+x.split('__')[2]+'_'+x.split('__')[3],y)
            for x,y in db[name] if ('__AL262__5__' in x or '__A299__5__' in x or '__AL262__100__' in x)
        ]+[('front1',list(map(int,row['order'].split())))]
def report(label,rows):
    s=[]
    for tag in ['AL2625','A2995','AL262100','front1']:
        for k in sorted({r['k'] for r in rows}):
            group=[r for r in rows if r['source'].split('_')[0]==tag and r['k']==k]
            if not group:continue
            d=np.array([x['gain'] for x in group]);t=np.array([x['ns'] for x in group])/1e6
            v=dict(tag=tag,k=k,n=len(d),wins=int((d>1.e-10).sum()),invalid=sum(1-x['valid'] for x in group),base=float(np.mean([x['root'] for x in group])),avg=float(np.mean(d)),total=float(np.sum(d)),median_gain=float(np.median(d)),max_gain=float(np.max(d)),median_ms=float(np.median(t)),avg_ms=float(np.mean(t)),max_ms=float(np.max(t)),q99=float(np.quantile(t,.99)))
            s.append(v);print(tag,k,v['n'],v['wins'],round(v['avg'],7),round(v['avg_ms'],4),round(v['max_ms'],4),flush=True)
    write(HERE/'evidence'/(label+'-summary.csv'),s)
def runend(label,ks,group):
    rows=[];wins=[];usage=[]
    for c,z,h,p in roots():
        if c not in group:continue
        assert len(p)==12
        a=[q for _,q in p]
        base=[sol(z,q)[-1] for q in a];best=base[-1];top=None
        ans,t=query(z,a,ks,label);usage.append(dict(case=c,**t))
        for r in ans:
            i=r['i'];v=r['score']
            gain=max(0.,v-base[i]) if r['valid'] else 0.
            item=dict(case=c,source=p[i][0],root=base[i],valid=r['valid'],k=r['k'],gain=gain,ns=r['ns'],setup=r['setup'],labels=r['labels'])
            rows.append(item)
            if v>best+1.e-10 and r['valid']:
                top=dict(**item,input_sha=h,score=v,order=' '.join(map(str,r['order'])))
                best=v
        if top:wins.append(top)
        print(c,len(ans),round(t['wall'],3),round(best-base[-1],8),flush=True)
    write(WORK/(label+'-records.csv'),rows)
    write(HERE/'evidence'/(label+'-process.csv'),usage)
    if wins:write(HERE/'evidence'/(label+'-winners.csv'),wins)
    report(label,rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--ks',default='3,5,7,9,11')
    p.add_argument('--label',default='t30b');p.add_argument('--dev',default='0,1,2,3')
    a=p.parse_args();runend(a.label,list(map(int,a.ks.split(','))),dev(*map(int,a.dev.split(','))))
