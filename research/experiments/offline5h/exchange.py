"""2x2 offline-only continuation panel. External roots never enter a standalone candidate."""
from trial import *
BOOT=WORK/'boot'
def generate(count=32,save=None):
    BOOT.mkdir(exist_ok=True)
    src={(r['case'],r['version']):r for r in load('ref') if r['seed']==SEED[0] and r['seconds']==5}
    combined=[]
    for name,*_ in list(spec('dev'))[:count]:
        z,_=readcase(name);rows=[]
        for v in ['AL262','Probe']:
            r=src[name,v];t=records(r)
            j=int(np.flatnonzero(t['phase']<=1)[-1])
            a=t['a'][j].tolist()
            score,c,g,e=replay(z,t[j:j+1])
            rows.append(' '.join(map(str,[int(c[0]),int(g[0]),int(e[0]),*a])))
            combined.append(dict(case=name,root=v,phase=int(t['phase'][j]),time=t['t'][j],score=score[0],
                cost=int(c[0]),G=int(g[0]),E=int(e[0]),input_sha=r['input_sha'],seed=r['seed'],version_sha=r['source_sha']))
        p=BOOT/(name+'.boot');blob=('\n'.join(rows)+'\n').encode()
        if p.exists():assert p.read_bytes()==blob
        else:p.write_bytes(blob)
    if save:
        table(save,combined)
        with save.with_suffix('.txt').open('w',encoding='ascii',newline='\n') as f:
            for r in combined:
                i=int(r['root']=='Probe')
                print(r['case'],r['root'],(BOOT/(r['case']+'.boot')).read_text().splitlines()[i],file=f)
def build_boot():
    code=r'''{
        int source=getenv("OFF_VARIANT")[5]-'0';
        FILE* boot=fopen(getenv("OFF_BOOT"),"r");if(!boot||source<0||source>1)abort();
        long long checkC;int checkQ,checkE;
        for(int which=0;which<=source;which++){
           if(fscanf(boot,"%lld%d%d",&checkC,&checkQ,&checkE)!=3)abort();
           for(int i=1;i<=n;i++)if(fscanf(boot,"%d",&ROOTARRAY[i])!=1)abort();
        }
        fclose(boot);
        RECALC
        fprintf(stderr,"Boot %d %lld %d %d %.6f\n",source,checkC,checkQ,checkE,NOWCLOCK);
        LIMIT=NOWCLOCK+3.96;
    }'''
    for name,parent in [('R31A','AL262'),('R31B','Probe')]:
        raw=build.instrument(build.original(parent).read_text(),parent)
        if parent=='AL262':
            t=code.replace('ROOTARRAY','best.a').replace('NOWCLOCK','cpu()').replace('RECALC',r'''
            best.assess();bestVal=best.value();
            if(best.c!=checkC||best.g!=checkQ||best.e!=checkE||best.c>B)abort();
            seed=strtoull(getenv("OFF_SEED"),nullptr,10);''')
            raw=one(raw,'Offline::phase=2;chained(LIMIT);',t+'Offline::phase=2;chained(LIMIT);')
        else:
            t=code.replace('ROOTARRAY','ans.a').replace('NOWCLOCK','elapsed()').replace('RECALC',r'''
            ans.recalc();best=ans.score();
            if(ans.C!=checkC||ans.T!=checkQ||ans.E!=checkE||ans.C>B||!ans.valid())abort();
            randstate=strtoull(getenv("OFF_SEED"),nullptr,10);''')
            raw=one(raw,'st=ans;Offline::phase=2;repairWalk(LIMIT);',t+'st=ans;Offline::phase=2;repairWalk(LIMIT);')
        aliases(name,raw,[0,1],parent)
def families(dest=None):
    rr=collections.defaultdict(lambda:collections.defaultdict(list))
    for r in load('ref'):
        if r['seconds']==5:rr[r['case']][r['version']].append(r['score'])
    rows=[]
    for case in sorted(rr):
        f=case.split('-')[1]
        names=[s for s in rr if s.split('-')[1]==f and s!=case]
        assert len(names)==3 and all(len(rr[case][v])==5 for v in BASE)
        m={v:np.mean(rr[case][v]) for v in BASE}
        target=max(BASE,key=lambda v:np.mean([np.mean(rr[s][v]) for s in names]))
        rows.append(dict(case=case,family=f,**m,best=max(m,key=m.get),oracle=max(m.values())-m['AL262'],loo=target,
            cross=m[target]-m['AL262'],calendar=m['A299']-m['AL262'],probe=m['Probe']-m['AL262']))
    for k in ['cross','oracle','calendar','probe']:print(k,np.mean([r[k] for r in rows]))
    if dest:table(dest,rows)
def effects(label,save=None):
    data=load(label);group=collections.defaultdict(dict)
    for r in data:
        assert r['status']=='ok',(r['case'],r['version'],r.get('diagnostics'))
        seed=r['seed'];name=r['case']
        l=r['diagnostics'].splitlines()[0].split()
        assert l[0]=='Boot' and r['version'].endswith(l[1]) and 3.958<=r['internal']-float(l[-1])<=4.1
        expected=(BOOT/(name+'.boot')).read_text().splitlines()[int(l[1])].split()
        assert l[2:5]==expected[:3]
        group[name,seed][r['version'][3:]]=r['score']
    rows=[]
    for (name,seed),g in group.items():
        if len(g)!=4:continue
        a,b,c,d=map(g.get,['A_0','A_1','B_0','B_1'])
        rows.append(dict(case=name,seed=seed,**g,root_A=b-a,root_B=d-c,root=(b-a+d-c)/2,
            continuation_A=c-a,continuation_B=d-b,continuation=(c-a+d-b)/2,interaction=(d-c)-(b-a)))
    if not rows:return
    print('rows',len(rows),len(data),flush=True)
    for k in ['root_A','root_B','root','continuation_A','continuation_B','continuation','interaction']:
        a=graph_means(rows,k)
        print(k,len(a),round(a.mean(),6),np.round(bootstrap(a),6),sum(a>0))
    if save:
        assert len(rows)*4==len(data)
        table(save,rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--generate',action='store_true');p.add_argument('--count',type=int,default=32)
    p.add_argument('--slots',type=int,default=2);p.add_argument('--until');p.add_argument('--save',type=Path)
    p.add_argument('--indices',default='3,5');p.add_argument('--label',default='r31')
    a=p.parse_args()
    if a.make:build_boot()
    if a.generate:
        generate(a.count,a.save.with_name('initial.csv') if a.save else None)
        families(a.save.with_name('portfolio.csv') if a.save else None)
    if a.run:
        jobs=design(['R31A_0','R31A_1','R31B_0','R31B_1'],'dev',0,a.count,4.52,list(map(int,a.indices.split(','))))
        execute(a.label,jobs,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,False,
            dict(OFF_BOOT='build/cf2291/offline5h/boot/%CASE%.boot'))
    effects(a.label,a.save)
