"""Small evidence bundles, computed from the local run directory. Does not launch solvers."""
import argparse, platform
from analyze import *
import reach, other_target, profile_replay, fork_report, shadow
FINDINGS=HERE/'findings'
DEF=['r1dev','r2dev','r4dev','r6dev','r6full','r8dev','r9full']
FIELDS='case version seconds seed status score cost B quality E wall cpu peak_ws internal loops steps work'.split()
def routecases(labels,folder):
    folder.mkdir(parents=True,exist_ok=True)
    runs=[];sources={};effects=[]
    for lab in labels:
        data=load(lab);assert data
        groups=collections.defaultdict(dict)
        for r in data:
            groups[(r['case'],r['seed'],r['seconds'])][r['version']]=r
            runs.append(dict(label=lab,**r))
            k=(lab,r['version'])
            signature={k:r[k] for k in ['exe_sha','source_sha']}
            assert sources.setdefault(k,signature)==signature
        names=sorted(set(r['version'] for r in data))
        assert all(sorted(g)==names for g in groups.values()),lab
        base=names[0]
        for name in names:
            deltas=[];cs=collections.defaultdict(list);fs=collections.defaultdict(list);ss=collections.defaultdict(list)
            time_ratio=[];steps_ratio=[]
            for (case,seed,seconds),r in groups.items():
                b=r[base];a=r[name]
                assert b['input_sha']==a['input_sha']
                d=a['score']-b['score']
                deltas.append(d);cs[case].append(d)
                fs[case.split('-',1)[1]].append(d);ss[seed].append(d)
                time_ratio.append(a['wall']/b['wall'])
                if b.get('steps'):steps_ratio.append(a['steps']/b['steps'])
            x=np.array(deltas);v=np.array([np.mean(t) for t in cs.values()])
            lo,hi=bootstrap(v)
            sig=sources[lab,name]
            effects.append(dict(label=lab,version=name,base=base,n=len(x),graphs=len(v),
                         valid=sum(r['version']==name and r['status']=='ok' for r in data),
                         sum_delta=x.sum(),mean=x.mean(),median=np.median(x),wins=int((x>1.e-9).sum()),
                         ties=int((abs(x)<=1.e-9).sum()),losses=int((x< -1.e-9).sum()),lower=lo,upper=hi,
                         min_seed_total=min(map(sum,ss.values())),max_seed_total=max(map(sum,ss.values())),
                         min_delete_family=x.sum()-max(map(sum,fs.values())),max_delete_family=x.sum()-min(map(sum,fs.values())),
                         positive_families=sum(sum(w)>1.e-9 for w in fs.values()),families=len(fs),
                         median_wall_ratio=np.median(time_ratio),median_step_ratio=np.median(steps_ratio) if steps_ratio else '',
                         **sig))
    table(folder/'effects.csv',effects)
    table(folder/'runs.csv',runs,['label']+FIELDS)
    print('summarized',len(runs),len(effects))
def diagnostic(folder):
    folder.mkdir(exist_ok=True,parents=True)
    other_target.report(['short','other'],folder/'reachable.csv')
    profile_replay.report(folder/'profile.csv')
    fork_report.report(False,folder/'fork.csv')
    shadow.summary(folder/'shadow.csv')
    all_records=[]
    for p in sorted(reach.REC.glob('*.json')):
        r=json.loads(p.read_text())
        assert sha(p.with_suffix('.raw'))==r['data_sha'] and sha(p.with_suffix('.tape'))==r['tape_sha']
        a=dict(case=r['case'],seed=r['seed'],input_sha=r['input_sha'],source_sha=r['source_sha'],ticks=r['stat'][0],trajectory_hash=r['stat'][1],
          counters=r['stat'][2:],order=r['order'],score=r['score'],reference=r['reference'],target=r['target'],
          record_wall=r['record']['wall'],replay_wall=r['replay']['wall'])
        for tag in ['short','other']:
            x=json.loads((other_target.OTHER/tag/p.name).read_text());assert x['run_sha']==sha(p)
            a[tag]=x['ref'];a[tag+'_wall']=x['wall']
        for tag,loc in [('meter',profile_replay.METER),('fork',fork_report.FOLDER),('shadow',shadow.SH)]:
            x=json.loads((loc/p.name).read_text());assert x['run_sha']==sha(p)
            a[tag+'_wall']=x['wall']
        all_records.append(a)
    assert len(all_records)==16
    with (folder/'identities.jsonl').open('w',encoding='ascii',newline='\n') as f:
        for a in all_records:print(json.dumps(a,separators=(',',':')),file=f)
def references(folder,include_focus=False):
    data=load('ref')
    assert set(r['path'].stem for r in data)==set(key(j) for j in reference(list(spec('dev'))))
    groups=collections.defaultdict(list)
    if include_focus:
        more=load('focus')
        assert len(more)==18
        table(folder/'long300.csv',more,FIELDS+['first','last','events','source_sha','input_sha'])
        focus=[]
        for r in more:
            hundred=next(a for a in data if a['case']==r['case'] and a['version']==r['version'] and a['seconds']==100)
            ss=slices(r)
            focus.append(dict(case=r['case'],version=r['version'],a=hundred['score'],b=r['score'],delta=r['score']-hundred['score'],
                  at100=ss[100]['value'],from100=r['score']-ss[100]['value'],from200=r['score']-ss[200]['value'],
                  step_ratio=r['steps']/hundred['steps'],**pieces(hundred,r),**shape(hundred['order'],r['order'])))
        table(folder/'extended.csv',focus)
        data+=more
    for r in data:groups[r['case']].append(r)
    assert len(groups)==64
    file=folder/('best_plus.jsonl' if include_focus else 'best.jsonl')
    winners=collections.Counter()
    with file.open('w',encoding='ascii',newline='\n') as f:
        for case in sorted(groups):
            r=max(groups[case],key=lambda q:q['score'])
            z,h=readcase(case);assert r['input_sha']==h
            s=bench.score(z,[i-1 for i in r['order']])
            assert s['status']=='ok' and abs(s['score']-r['score'])<=1.e-9
            winners[r['version'],r['seconds']]+=1
            a={k:r[k] for k in ('case','version','seconds','seed','input_sha','source_sha','score','quality','E','cost','B','order')}
            print(json.dumps(a,separators=(',',':')),file=f)
    print('groups',len(groups),'best',winners)
def attention():
    jobs=[]
    for lab in sorted((WORK/'runs').iterdir()):
        if not lab.is_dir():continue
        data=load(lab.name)
        if not data:continue
        spans=sorted((dt.datetime.fromisoformat(r['start']),dt.datetime.fromisoformat(r['stop'])) for r in data)
        union=0;end=spans[0][0]
        for a,b in spans:
            union+=max(0,(b-max(a,end)).total_seconds());end=max(end,b)
        jobs.append(dict(label=lab.name,n=len(data),valid=sum(r['status']=='ok' for r in data),
           start=spans[0][0].isoformat(),stop=end.isoformat(),active_wall=union,
           cpu_seconds=sum(r['cpu'] or 0 for r in data),process_wall=sum(r['wall'] for r in data),peak_ws=max(r['peak_ws'] or 0 for r in data)))
    return jobs
def resources(dest):
    jobs=attention();table(dest,jobs);print('jobs',len(jobs),sum(a['n'] for a in jobs),sum(a['cpu_seconds'] for a in jobs))
    extra=[]
    for name,p in [('replay',reach.REC),('short',other_target.OTHER/'short'),('other',other_target.OTHER/'other'),
                   ('meter',profile_replay.METER),('fork',fork_report.FOLDER),('shadow',shadow.SH)]:
        rows=[json.loads(f.read_text()) for f in p.glob('*.json')]
        if name=='replay':rows=[r[k] for r in rows for k in ['record','replay']]
        extra.append(dict(name=name,count=len(rows),cpu=sum(r['cpu'] or 0 for r in rows),wall=sum(r['wall'] for r in rows),max_ws=max(r['rss'] or 0 for r in rows)))
    table(dest.with_name(dest.stem+'-replay.csv'),extra);print('replay',sum(a['count'] for a in extra),sum(a['cpu'] for a in extra))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--diag',action='store_true');p.add_argument('--labels')
    p.add_argument('--resource');p.add_argument('--ref',action='store_true')
    p.add_argument('--extra',action='store_true')
    p.add_argument('--folder',type=Path,default=FINDINGS)
    o=p.parse_args();o.folder.mkdir(exist_ok=True,parents=True)
    if o.diag:diagnostic(o.folder/'diagnostics')
    if o.labels:routecases(DEF if o.labels=='default' else o.labels.split(','),o.folder/'trials')
    if o.resource:resources(o.folder/(o.resource+'.csv'))
    if o.ref or o.extra:
        target=o.folder/'reference'
        if o.ref:report(target)
        references(target,o.extra)
