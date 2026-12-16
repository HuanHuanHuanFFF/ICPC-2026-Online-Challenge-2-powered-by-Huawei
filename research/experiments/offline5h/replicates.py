"""First run, repeats, raw and complete-case sensitivities on graph and family units."""
from panel import *
def summarize(nrep,save=False):
    labels=['final','paired1','paired2'][:nrep]
    allstats=[];detail=[];timing=[];anomalies=[]
    for split in ['hold','shift']:
        keys={name:kind for name,kind,n,seed in spec(split)}
        d=collections.defaultdict(lambda:collections.defaultdict(dict))
        for number,label in enumerate(labels):
            rr=load(label+split)
            assert len(rr)==len(VERSIONS)*len(keys),(split,label,len(rr))
            for r in rr:
                v=r['version'][:-4];c=r['case']
                assert c in keys and v in VERSIONS and r['seed']==0
                assert number not in d[c][v]
                d[c][v][number]=r
                if r['status']!='ok' or r['wall']>=5:
                    anomalies.append(dict(split=split,run=label,**{k:r.get(k,'') for k in ['case','version','start','stop','status','wall','os_lifetime','cpu','exit','mem_mib']}))
        complete={c for c in keys if all(all(r['status']=='ok' for r in d[c][v].values())for v in VERSIONS)}
        for v in VERSIONS:
            rr=[r for c in keys for r in d[c][v].values()]
            for c in keys:
                assert len({(r['input_sha'],r['exe_sha'],r['source_sha'])for r in d[c][v].values()})==1
            spans=[]
            for c in keys:
                points=[r['score'] for r in d[c][v].values() if r['status']=='ok']
                if len(points)==nrep:spans.append(max(points)-min(points))
            duration=[r['os_lifetime']for r in rr if 'os_lifetime' in r]
            timing.append(dict(split=split,v=v,n=len(rr),ok=sum(r['status']=='ok' for r in rr),over=sum(r['wall']>5 for r in rr),
                   cpu=np.mean([r['cpu'] for r in rr]),max_wall=max(r['wall']for r in rr),max_os=max(duration,default=''),
                   max_ws_mib=max(r['peak_ws'] for r in rr)/2**20,span_graphs=len(spans),median_span=np.median(spans),max_span=max(spans)))
        print(split,'graphs with all outputs',len(complete),'of',len(keys))
        for v,b in [('V204','V203'),('V204','AL262'),('V203','AL262'),('V203.1','A299'),('V204','V203.1'),('V203.1','V203'),('A299','AL262')]:
            for use in [*labels,'mean','median','complete']:
                fam=collections.defaultdict(list);diff=[];cpu=[]
                for c in keys:
                    if use=='complete' and c not in complete:continue
                    calc=np.median if use=='median' else np.mean
                    numbers=[labels.index(use)] if use in labels else list(range(nrep))
                    def value(name,field):return calc([d[c][name][i][field] for i in numbers])
                    actual=value(v,'score')-value(b,'score')
                    cpu.append(value(v,'cpu')-value(b,'cpu'))
                    diff.append(actual);fam[keys[c]].append(actual)
                arr=np.array(diff)
                family=np.array([np.mean(x)for x in fam.values()])
                l,h=bootstrap(arr);lo,hi=bootstrap(family)
                stats=dict(split=split,comparison=use,version=v,base=b,n=len(arr),mean=arr.mean(),median=np.median(arr),wins=sum(arr>1.e-9),
                        tie=sum(abs(arr)<=1.e-9),loss=sum(arr< -1.e-9),graph_low=l,graph_high=h,families=len(fam),family_mean=family.mean(),
                        family_low=lo,family_high=hi,positive_families=sum(family>1.e-9),cpu_delta=np.mean(cpu))
                allstats.append(stats)
                if v=='V204' and b=='V203':
                    print(use,len(arr),stats['wins'],stats['tie'],stats['loss'],np.round([arr.mean(),l,h,lo,hi],6),stats['positive_families'])
                if use in ('mean','median','complete'):
                    for kind,y in fam.items():
                        detail.append(dict(split=split,comparison=use,v=v,parent=b,family=kind,n=len(y),delta=np.mean(y),wins=sum(t>1e-9 for t in y)))
    if save:
        assert nrep==3
        table(FOLD/'three-runs.csv',allstats);table(FOLD/'three-families.csv',detail);table(FOLD/'three-clocks.csv',timing)
        if anomalies:table(FOLD/'timing-issues.csv',anomalies)
    print('anomalies',len(anomalies))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--reps',type=int,default=3);p.add_argument('--save',action='store_true')
    a=p.parse_args();summarize(a.reps,a.save)
