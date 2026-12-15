"""Rebuild the research statistics without network access. Keep the original round frozen."""
import csv,json,statistics as st,math
from pathlib import Path
from collections import defaultdict
from datetime import datetime
from audit import read,dump,d,cp,a

runs=read(a/'submissions.csv')[2:]
scores=read(a/'online.csv')[50:]
def sample(rows):
    return {s['version']:[float(x['points']) for x in scores if x['submission']==s['submission']] for s in rows}

def analyze():
    paths=[a/'B1.jsonl',a/'B2.jsonl']+sorted(a.glob('e*/duels.jsonl'))
    switches=[1,0,3,2,3,4,5,4,2]
    evo=[]
    for f,n in zip(paths,switches,strict=True):
        r=[json.loads(x)for x in f.read_text().splitlines()]
        replay=r[-1]
        winners=[x for x in r[1:-1] if x['sha256']==replay['sha256']]
        assert len(winners)==1
        winner=winners[0]
        evo.append(dict(batch=f.stem if f.stem!='duels' else f.parent.name,requests=len(r)-2,valid=sum(x['validity'] for x in r[1:-1]),switches=n,cases=int(r[0]['combined_score']/100),selected=winner['job'],initial=round(winner['delta'],6),repeat=round(replay['delta'],6),repeat_without_best=round(replay['without_best'],6),sha256=replay['sha256']))
    dump('evox.csv',evo)
    print('EvoX',sum(x['requests']for x in evo),sum(x['valid']for x in evo),sum(switches),*[round(st.median([x[key]for x in evo[2:]]),6) for key in ['initial','repeat','repeat_without_best']])
    kda=[]
    for folder in ['','deep','wave','jump','last']:
        p=a/'official'/folder
        trials=read(p/'trials.csv')
        logs=read(p/'runs.csv')
        for lane in ('A1','A2'):
            rows=[x for x in logs if x['lane']==lane]
            valid=[s for s in rows if float(s['output'])>0]
            cases=[s for s in trials if s['lane']==lane and s['source'].startswith('candidate')]
            versions=sorted({x['version'] for x in runs if x['sha256'] in {s['sha'] for s in cases}})
            kda.append(dict(batch=folder or 'first',lane=lane,turns=len(rows),metered=len(valid),tool_events=sum(int(x['tools']) for x in rows),minutes=round((datetime.fromisoformat(rows[-1]['end'])-datetime.fromisoformat(rows[0]['start'])).total_seconds()/60,2),measured_hashes=len({s['sha']for s in cases}),direct_versions=' '.join(versions)))
    dump('kda.csv',kda)
    print('KDA',*[sum(x[f]for x in kda) for f in ('turns','metered','tool_events','minutes','measured_hashes')])
    rows=runs[5:]
    assert rows[0]['version']=='V29'
    data=sample(rows)
    ref=data['V44.3']
    pts=[]
    for i,v in enumerate(zip(*data.values()),1):
        q=st.quantiles(v,n=4,method='inclusive')
        pts.append(dict(test=i,minimum=min(v),median=st.median(v),maximum=max(v),spread=round(max(v)-min(v),6),iqr=round(q[2]-q[0],6),sd=round(st.stdev(v),6),gain_over_443=round(max(v)-ref[i-1],6)))
    dump('point_variation.csv',pts)
    print('top sd',sorted([(x['sd'],x['test'])for x in pts],reverse=True)[:6])
    totals=[float(x['total']) for x in rows]
    base_sd=st.stdev(totals)
    excluded=[sum(x for i,x in enumerate(v,1)if i not in(3,10,23)) for v in data.values()]
    print('series',len(totals),min(totals),st.median(totals),max(totals),base_sd,st.stdev(excluded),sum(v>=910 for v in totals))
    print('best outside 3,10,23',sorted(zip(excluded,data),reverse=True)[:4])
    for u,v in [('V44.3','V29'),('V54.1','V44.3'),('V55','V44.3'),('V44','V37.1'),('V54.1','V55')]:
        if u not in data or v not in data: continue
        x=[p-q for p,q in zip(data[u],data[v])]
        print(u,v,round(sum(x),5),sum(z>0 for z in x),sum(z==0 for z in x),round(sum(x[j-1]for j in (3,10,23)),5))
    flags=d/'flags.csv'
    if flags.exists():
        r=read(flags)
        assert len(r)==192
        pairs=defaultdict(dict)
        for t in r:pairs[t['case'],int(t['repeat'])][t['mode']]=float(t['points'])
        assert all(len(t)==4 for t in pairs.values())
        tests=sorted({k[0]for k in pairs})
        effects=[]
        for u,v in [('O2_unroll','base'),('O2','O3'),('O3','base'),('O2','O2_unroll'),('O2','base')]:
            diff=[[pairs[t,i][u]-pairs[t,i][v] for t in tests] for i in range(2)]
            x=list(map(st.mean,zip(*diff)))
            effects.append(dict(arm=u,vs=v,first=round(sum(diff[0]),6),second=round(sum(diff[1]),6),mean=round(sum(x),6),median=round(st.median(x),6),without_best=round(sum(x)-max(x),6),wins=sum(z>0 for z in x),ties=sum(z==0 for z in x),losses=sum(z<0 for z in x)))
        dump('flag_effects.csv',effects)
        print('over5',sum(int(x['over5']) for x in r),max(float(x['wall_s']) for x in r))

if __name__=='__main__': analyze()
