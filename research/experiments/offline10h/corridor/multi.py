from scan import *
import json
def measure(label):
    prior={x['case']:x for x in read(out/'c37-verified.csv')}
    refs={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    rows=read(out/(label+'.csv'));orders={};wins={}
    for line in (out/(label+'.orders')).read_text().splitlines():
        c,m,*p=line.split();orders[c,m]=' '.join(p)
    stats=[]
    for mode in sorted(set(r['mode'] for r in rows),key=int):
        items=[r for r in rows if r['mode']==mode]
        stat=lambda x:np.array([float(r[x]) for r in items])
        useful=stat('delta')>1e-8
        summary=dict(mode=mode,n=len(items),certified=int(stat('complete').sum()),valid=int(stat('ok').sum()),improved=int(useful.sum()),gain=np.maximum(stat('delta'),0.).sum(),novel=int(stat('novel')[useful].sum()),ms=stat('ns').mean()/1.e6,total=stat('ns').sum()/1.e9,maxsets=stat('maxsets').max(),labels=stat('labels').sum(),sets=stat('sets').sum())
        summary['complete']=summary.pop('certified')
        print(summary);stats.append(summary)
        for r in items:
            c=r['case']
            assert abs(float(r['origin'])-refs[c]['score'])<1.e-8
            if float(r['delta'])>1.e-9 and (c not in wins or float(r['score'])>float(wins[c]['score'])+1.e-10):wins[c]=r
    best=[]
    for c,r in sorted(wins.items()):
        m=r['mode'];p=refs[c];ref=float(prior.get(c,p)['score']);delta=float(r['score'])-ref
        best.append(dict(**r,original=p['score'],input_sha=p['input_sha'],prior=ref,extra=delta,order=orders[c,m]))
        print(c,m,r['delta'],r['novel'],round(delta,8))
    print('net',sum(max(0,r['extra']) for r in best))
    save(out/(label+'-summary.csv'),stats)
    if best:save(out/(label+'-wins.csv'),best)
if __name__=='__main__':measure(sys.argv[1])
