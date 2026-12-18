"""Aggregate a sealed run in chronological order. Resampling unit is one entire input."""
from formal import *
def verified(label):
    data={x['case']:x for x in read(E/(label+'-inputs.csv'))}
    plans=read(E/(label+'-plan.csv'));spec={x['binary']:x for x in read(E/(label+'-binaries.csv'))}
    records={(x['case'],x['version']):x for x in load(label)}
    assert len(records)==len(plans)
    out=[]
    for k,y in enumerate(plans):
        name=y['binary'];c=y['case'];x=records[c,name];b=spec[name];z=data[c]
        assert x['source_sha']==b['sha'] and x['exe_sha']==b['exe'] and x['input_sha']==z['input_sha']
        assert str(y['seed'])==b['seed'] and x['seconds']==4.52 and x['seed']==0 and not x.get('extra')
        if k:assert out[-1]['stop']<=x['start']
        valid=x['status']=='ok' and x.get('os_lifetime',x['wall'])<=5 and x['peak_ws']<=256*2**20
        out.append(dict(**y,panel=z['panel'],family=z['family'],index=b['index'],admitted=int(valid),points=x['score'] if valid else 0,
                        **{k:x.get(k,'') for k in ['start','stop','status','score','cost','B','quality','E','wall','os_lifetime','cpu','peak_ws','mem_mib','input_sha','source_sha','exe_sha']}))
    write(E/(label+'-results.csv'),out)
    return out
def summarize(label,vs):
    rows=verified(label)
    tests=list(itertools.combinations(vs,2));out=[]
    indexes=sorted({str(x['index']) for x in rows})
    for kind in ['standard','shift','structure','non-special','all']:
        for i in ['all']+indexes:
            m={(x['v'],x['case'],x['seed']):float(x['points']) for x in rows if
                (kind=='all' or kind==x['panel'] or kind=='non-special' and x['panel']!='structure') and (i=='all' or str(x['index'])==i)}
            if not m:continue
            for a,b in tests:
                p=collections.defaultdict(list)
                for v,c,s in m:
                    if v==b:p[c].append(m[b,c,s]-m[a,c,s])
                d=np.array([np.mean(p[j]) for j in sorted(p)]);n=len(d)
                low,hi=np.quantile(np.random.default_rng(841361).choice(d,(20000,n)).mean(1),[.025,.975])
                g=dict(panel=kind,index=i,a=a,b=b,n=n,pairs=sum(map(len,p.values())),wins=int(np.sum(d>0)),ties=int(np.sum(d==0)),losses=int(np.sum(d<0)),mean=float(np.mean(d)),lo=float(low),hi=float(hi),median=float(np.median(d)),sum=float(np.sum(d)),drop_best=float((sum(d)-max(d))/(n-1)) if n>1 else 0.)
                out.append(g)
                if i=='all':print(kind,a,b,n,*(round(g[k],5) for k in ['mean','lo','hi','wins','drop_best']))
    write(E/(label+'-effects.csv'),out)
    rows2=[]
    for v in vs:
        g=[x for x in rows if x['v']==v]
        rows2.append(dict(v=v,n=len(g),valid=sum(x['admitted'] for x in g),avg=statistics.mean(x['points'] for x in g),wall=sum(x['wall'] for x in g),cpu=sum(x['cpu'] for x in g),max_wall=max(x['wall'] for x in g),max_lifetime=max(x['os_lifetime'] or x['wall'] for x in g),max_peak=max(x['peak_ws'] for x in g),min_free=min(x['mem_mib'] for x in g)))
    write(E/(label+'-resources.csv'),rows2)
def judge(label,threads=2):
    # Run only once timed tasks are completely finished. Resume from per-record proof files.
    rows=verified(label);cache=WORK/'judged'/label;cache.mkdir(exist_ok=True,parents=True)
    exe=scorer();h=sha(exe);origin=prefix_group(label);temp=cache/'work';temp.mkdir(exist_ok=True)
    def step(x):
        k=run.key((x['binary'],x['case'],4.52,0));p=origin/(k+'.json')
        j=json.loads(p.read_text());meta=cache/(k+'.json');ident=sha(p)
        if meta.exists():
            t=json.loads(meta.read_text());assert t['record']==ident and t['scorer']==h
        else:
            t=dict(record=ident,scorer=h,**check_record(j,exe))
            dump(meta,t)
        return {**{k:x[k] for k in ['case','v','index','seed','status','score','admitted']},**t,'order':' '.join(map(str,j.get('order',[])))}
    out=[]
    for k in range(0,len(rows),48):
        w=min(threads,1 if memory()<3300 else 2)
        with futures.ThreadPoolExecutor(max_workers=w) as pool:
            out+=list(pool.map(step,rows[k:k+48]))
        print('checked',len(out),len(rows),w,flush=True)
    for i in sorted({x['index'] for x in out}):
        q=[x for x in out if x['index']==i]
        write(E/(label+'-judge-'+str(i)+'.csv'),q)
    print(len(out),sum(x['verdict']=='valid' for x in out),max(x['error'] or 0 for x in out),sum(x['judge_cpu'] for x in out))
if __name__=='__main__':
    q=argparse.ArgumentParser();q.add_argument('label');q.add_argument('--judge',action='store_true');q.add_argument('--threads',type=int,default=2)
    a=q.parse_args()
    if a.judge:judge(a.label,a.threads)
    else:summarize(a.label,list(dict.fromkeys(x['v'] for x in read(E/(a.label+'-binaries.csv')))))
