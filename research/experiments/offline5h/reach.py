"""Replay AL262 over actual recorded solver clocks; measure the opportunity funnel."""
from trial import *
REC=WORK/'reach'
HEADER=['rot','swap','chord','applied','strong','accepted','improved','enter','warm']
STAGES=['enter','applied','accepted','improved','warm','tail']
def source():
    s=one(al(),'inline double cpu(){return clock()*(1./CLOCKS_PER_SEC);}','inline double cpu(){return Reach::stamp();}')
    s=one(s,'inline double cpu()', 'namespace Reach{double stamp();}inline double cpu()')
    s=one(s,'void retain(){','\n'+(HERE/'reach.hpp').read_text()+'\nvoid retain(){')
    s=one(s,'int main(){read();',r'''int main(){read();Reach::open();
    if(auto x=getenv("OFF_SECONDS"))LIMIT=atof(x);
    seed=strtoull(getenv("OFF_SEED"),nullptr,10);''')
    s=one(s,'best=cur;bestVal=v;','best=cur;bestVal=v;OBSERVE(Reach::bestHit(best.a));')
    s=one(s,'best=trial;bestVal=trial.value();','best=trial;bestVal=trial.value();OBSERVE(Reach::bestHit(best.a));')
    s=one(s,'double h=x+y+z-Ck(a)','OBSERVE(Reach::offer(Reach::ROT,p,a,b,b,d));double h=x+y+z-Ck(a)')
    s=one(s,'double h=x+y+z+t-Ck(i-1)','OBSERVE(Reach::offer(Reach::SWAP,p,i-1,i,j-1,j));double h=x+y+z+t-Ck(i-1)')
    s=one(s,'double z=v+w+m+t-price(a,a)',r'''OBSERVE(if(D>0)Reach::offer(Reach::CHORD,p,a,b,c,d);
        else Reach::offer(Reach::CHORD,p,n-d,n-c,n-b,n-a));double z=v+w+m+t-price(a,a)''')
    s=one(s,'initW();Learn::init();','initW();Learn::init();OBSERVE(Reach::enter(cur.a));')
    s=one(s,'Loom::run(end);Flux::final(end);','OBSERVE(Reach::terminal=true);Loom::run(end);Flux::final(end);OBSERVE(Reach::terminal=false);')
    s=one(s,'q.apply();++steps;',r'''q.apply();++steps;
        OBSERVE(Reach::edge(cur.a,q.a,r.next);Reach::edge(cur.a,q.d,r.next);
        Reach::edge(cur.a,q.a+q.d-q.b,r.next);if(q.b!=q.c)Reach::edge(cur.a,q.a+q.d-q.c,r.next));''')
    s=one(s,'{cur=keep;if(kbest!=orig)','{cur=keep;OBSERVE(Reach::order(Reach::ACCEPT,Reach::SAVED,cur.a));if(kbest!=orig)')
    s=one(s,'Learn::sync();',r'''Learn::sync();
    Reach::hash=(Reach::hash*1823771201537ULL)^(uint64_t(cur.c)+seed+uint64_t(cur.g)*21998381ULL+steps+scanned);''')
    return one(s,'auto& res=feasible?best:cheap;',r'''auto& res=feasible?best:cheap;
    Reach::close();fprintf(stderr,"%zu %llu %llu %lld %lld %lld %lld %d %d\n",
        Reach::ticks.size(),(unsigned long long)Reach::hash,(unsigned long long)seed,chains,steps,scanned,res.c,res.g,res.e);''')
def build_all():
    p=build.SRC/'reach.cpp';p.write_bytes(source().encode())
    for suffix in ['record','replay']:
        build.compile_solver('reach_'+suffix,p,build.PARENTS['AL262'],['-O2','-std=gnu++23']+(['-DMEASURE'] if suffix=='replay' else []))
def counts(path,n):
    raw=zlib.decompress(path.read_bytes());num=(n+1)**2*len(HEADER)
    a=np.frombuffer(raw,count=num,dtype='<u4').reshape(len(HEADER),n+1,n+1)
    m=np.frombuffer(raw,offset=num*4,dtype='u1').reshape(len(STAGES),6,n)
    return a,m
def runone(case,r,secs,seed):
    REC.mkdir(parents=True,exist_ok=True)
    tag=f'{case}_{secs:g}_{seed}';path=REC/(tag+'.json')
    tape=REC/(tag+'.tape');target=REC/(tag+'.target');data=REC/(tag+'.raw')
    z,h=readcase(case)
    src=sha((build.SRC/'reach.cpp'))
    if path.exists():
        old=json.loads(path.read_text())
        assert old['input_sha']==h and old['source_sha']==src and old['target']==r['order'] and old['data_sha']==sha(data)
        return
    assert h==r['input_sha'] and r['seconds']==100 and r['status']=='ok' and r['version']=='AL262'
    env=os.environ.copy();env.update(OFF_TAPE=str(tape),OFF_SECONDS=str(secs),OFF_SEED=str(seed))
    info=dict(case=case,input_sha=h,source_sha=src,start=now(),seed=seed,seconds=secs,target=r['order'],reference=r['path'].name)
    for variant in ['record','replay']:
        exe=BIN/f'reach_{variant}.exe'
        if variant=='replay':
            target.write_text(' '.join(map(str,r['order'])))
            env.update(OFF_TARGET=str(target),OFF_COUNTS=str(data))
        mi=json.loads(exe.with_suffix('.json').read_text())
        assert sha(exe)==mi['exe_sha'] and mi['source_sha']==src
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=secs*7+5)
            except subprocess.TimeoutExpired:
                proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t
            cpu,rss=telemetry(proc)
        info[variant]=dict(cpu=cpu,wall=wall,rss=rss,exe_sha=mi['exe_sha'])
        if proc.returncode:raise RuntimeError((case,proc.returncode,err.decode(errors='replace')[-1000:]))
        if variant=='record':
            saved=(out,err)
            info['order']=list(map(int,out.split()))
            info['stat']=list(map(int,err.split()))
            assert len(info['stat'])==9 and info['stat'][0]*8==tape.stat().st_size
            info.update(bench.inspect(z,out));assert info['status']=='ok'
        else:
            assert (out,err)==saved,(saved[1],err)
            data.write_bytes(zlib.compress(data.read_bytes(),1))
            q,m=counts(data,z.n)
            # Every new arc attributed to an applied proposal must have been enumerated.
            assert np.all((q[3]==0)|(q[:3].sum(axis=0)>0))
            assert np.all(q[4]<=q[3])
            for k in range(6):assert not m[:,k,z.n-k-1:].any()
            assert not m[1,0,:-1][q[3,r['order'][:-1],r['order'][1:]]==0].any()
    tape.write_bytes(zlib.compress(tape.read_bytes(),1))
    info.update(stop=now(),data_sha=sha(data),tape_sha=sha(tape))
    dump(path,info)
    print(case,info['stat'][:2],round(info['record']['wall'],3),round(info['replay']['wall'],3),flush=True)
def analyze():
    out=[]
    for p in sorted(REC.glob('*.json')):
        r=json.loads(p.read_text())
        n=len(r['order']);b=np.array(r['target']);a=np.array(r['order'])
        q,m=counts(p.with_suffix('.raw'),n)
        u=q[:,b[:-1],b[1:]]
        final=np.diff(np.argsort(a)[b-1])==1
        path=np.r_[np.diff(np.argsort(a)[b-1])==1,False]
        start=m[0,0,:-1]>0
        for k in range(6):
            end=np.array([path[i:i+k+1].all() for i in range(n-1-k)])
            seen=m[:,k,:len(end)].astype(bool)
            before=seen[0]|seen[4]
            visited=before|seen[1]|seen[5]
            accepted=before|seen[2]|seen[5]
            records0=before|seen[3]|seen[5]
            assert np.all(~end|records0) and np.all(~accepted|visited) and np.all(~records0|visited)
            row=dict(case=r['case'],k=k+1,total=len(end),final=int(end.sum()),entered=int(seen[0].sum()),
                     warm=int(before.sum()),visit=int(visited.sum()),accepted=int(accepted.sum()),record=int(records0.sum()),
                     visit_notfinal=int((visited&~end).sum()),record_notfinal=int((records0&~end).sum()))
            if k==0:
                possible=u[:3].sum(axis=0)>0
                row.update(scan=int((possible|before|seen[5]).sum()),strong=int((before|(u[4]>0)|seen[5]).sum()),
                           missed_scan=int((~possible&~before&~seen[5]&~end).sum()),applied_novel=int(((u[3]>0)&~before&~end).sum()))
            out.append(row)
    if not out:return
    print('edges in motif, total, warm, enter, visited, accepted, record, final, visited/missed, record/missed')
    for k in range(1,7):
        x=[a for a in out if a['k']==k]
        agg=lambda s:sum(a[s] for a in x)
        count=agg('total');missing=count-agg('final')
        print(k,count,*(round(agg(s)/count,4) for s in ['warm','entered','visit','accepted','record','final']),
              round(agg('visit_notfinal')/max(1,missing),4),round(agg('record_notfinal')/max(1,missing),4))
        if k==1:print('scan',agg('scan'),'strong',agg('strong'),'missed_scan',agg('missed_scan'),'applied_novel',agg('applied_novel'))
    return out
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--count',type=int,default=16);p.add_argument('--secs',type=float,default=4.52)
    p.add_argument('--until');p.add_argument('--save',type=Path)
    opt=p.parse_args()
    if opt.make:build_all()
    if opt.run:
        pool={r['case']:r for r in load('ref') if r['version']=='AL262' and r['seconds']==100}
        for case,*_ in list(spec('dev'))[:opt.count]:
            if opt.until and time.time()+opt.secs*8+12>dt.datetime.fromisoformat(opt.until).timestamp():break
            if case in pool:runone(case,pool[case],opt.secs,DEVSEED[5])
    out=analyze()
    if opt.save and out:table(opt.save,out)
