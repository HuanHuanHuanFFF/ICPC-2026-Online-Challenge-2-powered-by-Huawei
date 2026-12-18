"""T54. Empirical return to previously tried pivot arcs in the exact clock archive."""
from trace import *
def recent(ids):
    n=len(ids)
    a=np.argsort(ids,kind='stable');v=np.empty(n,dtype=np.int64)
    b=np.roll(a,1);v[a]=np.where((ids[a]==ids[b])&(b<a),b,-1)
    return v
def data(p):
    f=p.with_suffix('.logz');j=json.loads(p.read_text())
    assert sha(f)==j['data']
    a=np.frombuffer(zlib.decompress(f.read_bytes()),dtype=dtype);n=len(a)
    diff=a['offered']-a['current'];ad=a['chosen']-a['current'];up=a['offered']-a['best']
    b=np.abs(ad)>1.e-12
    work=np.diff(a['work'],append=a['work'][-1:]);steps=np.diff(a['steps'],append=a['steps'][-1:])
    q=np.r_[0,np.cumsum(b.astype(np.int64))]
    rows=[]
    for mark,key in [('edge',512*a['before']+a['after']),('tail',a['before']),('head',a['after']),('site',a['pivot'])]:
        prev=recent(key)
        prevsafe=np.maximum(prev,0);delta=q[:-1]-q[prevsafe+1]
        assert np.all(delta[prev>=0]>=0)
        # Only vary within one of ten equal-clock windows. Cross-window observations start afresh.
        epoch=np.minimum(9,(10*a['progress']).astype(np.int32))
        code=np.where(a['used'][prevsafe]==0,1,np.where(abs(diff[prevsafe])<=1.e-12,2,np.where(diff[prevsafe]>0,3,4)))
        code=np.where((prev<0)|(epoch!=epoch[prevsafe]),0,code+4*np.digitize(delta,[1,8,64]))
        seen=(epoch*17+code)[:-1]
        def count(x):return np.bincount(seen,weights=x[:-1],minlength=170)
        parts=dict(n=count(np.ones(n)),fail=count(a['used']==0),same=count((abs(diff)<1.e-12)&(a['used']>0)),
            increase=count(diff>1.e-12),changed=count(b),win=count(up>1.e-12),gain=count(np.maximum(0.,np.expm1(up))),
            offered=count(np.maximum(0.,np.expm1(diff))),work=count(work),steps=count(steps))
        for k,x in enumerate(parts['n']):
            if x:
                rows.append(dict(case=j['case'],seconds=j['seconds'],label=mark,epoch=k//17,code=k%17,**{a:b[k] for a,b in parts.items()}))
    return rows
def summarize(rows,label):
    folder=WORK/'starting';folder.mkdir(exist_ok=True)
    write(folder/(label+'.csv'),rows)
    result=[]
    for sec in [4.52,25]:
        for typ in ['edge','site','tail','head']:
            for mode in ['all','late']:
                a=[x for x in rows if x['seconds']==sec and x['label']==typ and (mode=='all' or x['epoch']>=4)]
                strata=collections.defaultdict(lambda:np.zeros(9))
                rates=['n','fail','same','increase','changed','win','gain','work','steps']
                record=collections.defaultdict(list)
                for x in a:
                    r=np.array([x[f] for f in rates]);g=(x['case'],x['epoch'])
                    strata[g]+=r;record[x['code']].append((g,r))
                for k in sorted(record):
                    total=np.sum([v for g,v in record[k]],axis=0)
                    exp=np.sum([strata[g]*(v[0]/strata[g][0]) for g,v in record[k]],axis=0)
                    real=total/total[0];expected=exp/total[0]
                    d=dict(zip(rates[1:],real[1:]));base=dict(zip(rates[1:],expected[1:]))
                    result.append(dict(seconds=sec,series=mode,kind=typ,code=k,n=int(total[0]),**d,
                        **{'rel_'+key:d[key]/base[key] if base[key] else 0 for key in rates[1:]}))
    write(HERE/'evidence'/(label+'.csv'),result)
    for r in result:
        if r['seconds']==25 and r['kind']=='edge' and r['series']=='all':
            print(r['code'],r['n'],*(round(r[k],4) for k in ['fail','same','increase','changed','rel_increase','rel_changed','rel_win','rel_gain','rel_work']))
if __name__=='__main__':
    a=[]
    for p in sorted(OBS.glob('dev*.json')):a+=data(p)
    summarize(a,'t54')
