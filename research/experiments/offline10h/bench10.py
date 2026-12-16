"""Local, interleaved and resumable development tests. One Windows process per test."""
from lab import *
import shutil,argparse,concurrent.futures as futures
# Subprocesses inherit the old exact scorer and the old input archive for development only.
GROUP=WORK/'runs'
def configure():
    run.BIN=BIN
    run.WORK=WORK
    cases.OUT=WORK/'cases'
    run.inputfile=lambda name: build.original('n48') if name=='n48' else (WORK/'cases'/(name+'.in')) if (WORK/'cases'/(name+'.in')).is_file() else (CACHE/'cases'/(name+'.in'))
    run.readcase.cache_clear()
def harness(s,ns='Test',pre='',stats=''):
    return one(one(s,'int main(){',r'''int main(){
    if(auto x=getenv("OFF_SECONDS"))LIMIT=atof(x);
    if(auto x=getenv("OFF_SEED"))seed=strtoull(x,nullptr,10);
    if(auto x=getenv("OFF_VARIANT")){auto v=strrchr(x,'_');if(v)'''+ns+'::mode=atoi(v+1);}'+pre),
        'auto& res=feasible?best:cheap;', 'auto& res=feasible?best:cheap;'+stats+
        'fprintf(stderr,"OFF %.8f %lld %lld %lld 0\\n",cpu(),chains,steps,scanned);')
def modes(name,source,variants,parent=PARENT,flags=None):
    compile_cpp(name,source,parent,flags)
    for i in variants:
        for ext in ['.exe','.json']:
            orig=BIN/(name+ext);out=BIN/(name+'_'+str(i)+ext)
            if not out.exists() or sha(orig)!=sha(out):shutil.copyfile(orig,out)
def prefix_group(s):return GROUP/s
def panel(names,group,seconds,seeds,shuffle=747141):
    rand=random.Random(shuffle);tasks=[]
    for j,seed in enumerate(seeds):
        items=list(group);rand.shuffle(items)
        for c in items:
            order=list(names);rand.shuffle(order)
            for v in order:tasks.append((v,c,seconds,seed))
    return tasks
def sensor():
    if not run.WIN:return '-'
    try:return subprocess.check_output(['nvidia-smi','--query-gpu=temperature.gpu,utilization.gpu,memory.used,power.draw','--format=csv,noheader,nounits'],timeout=4,creationflags=PRIO).decode().strip().replace(' ','')
    except Exception:return '-'
def execute(label,jobs,cap=2,until=None,extra=None,hard=False):
    assert len(set(run.key(j) for j in jobs))==len(jobs)
    configure()
    folder=prefix_group(label);folder.mkdir(parents=True,exist_ok=True)
    control=WORK/(label+'.slots')
    meta=folder/'plan.txt'
    identity={k:rawtometa(k)['source_sha'] for k in sorted(set(j[0] for j in jobs))}
    spec=json.dumps(dict(source=identity,keys=[run.key(j) for j in jobs],extra=extra,hard=hard),sort_keys=True)+'\n'
    if meta.exists():assert meta.read_text()==spec
    else:meta.write_text(spec)
    if not until:until=time.time()+7200
    queue=list(reversed(jobs));active={};s0=time.monotonic();last=s0
    lastgpu=-1e9;gpu='-';tick=run.ticks();slots=cap;streak=0;util=-1
    print('START',label,len(jobs),now(),cap,hard,flush=True)
    with (folder/'load.tsv').open('a',buffering=1) as log,futures.ThreadPoolExecutor(max_workers=cap) as pool:
        while active or queue:
            t=time.monotonic();mem=memory()
            if t-last>=4 or util==-1:
                a,b=run.ticks()
                util=100*(1-(a-tick[0])/(b-tick[1])) if b>tick[1] else 0
                tick=a,b;last=t
                if t-lastgpu>45 and not hard:
                    gpu=sensor();lastgpu=t
                if mem<3050 or util>71:slots=max(1,slots-1);streak=0
                elif mem>3700 and util<57:
                    streak+=1
                    if streak>=3:slots=min(cap,slots+1);streak=0
                else:streak=0
                free=shutil.disk_usage(WORK).free//2**20
                print(now(),round(util,2),mem,free,slots,len(active),len(queue),gpu,sep='\t',file=log)
                if free<3500:queue.clear();print('DRAIN:disk')
            target=cap
            if control.exists():
                try:target=int(control.read_text(encoding='utf-8-sig').strip())
                except ValueError:target=1
            if target<0 or time.time()>=until:
                if queue:print('DRAIN',len(queue),now(),flush=True)
                queue.clear()
            # The production panel uses a single child. Keep over 1.6 GiB free even
            # for a child at the full 256 MiB limit. Leave larger batches conservative.
            floor=1920 if hard and cap==1 and util<50 else 2400
            while queue and len(active)<min(slots,target) and mem>floor and util<90:
                j=queue.pop()
                if time.time()+j[2]*1.25+6>until:print('DEFER',len(queue)+1,now());queue.clear();break
                future=pool.submit(run.point,j,folder,False,extra,(5. if hard else None))
                active[future]=j
            if not active:
                if queue:time.sleep(1)
                continue
            done,_=futures.wait(list(active),timeout=1,return_when=futures.FIRST_COMPLETED)
            for f in done:
                j=active.pop(f);x=f.result()
                if x:print(run.key(j),x['status'],round(x['score'],6),round(x['wall'],3),x['cpu'],x.get('steps'),len(queue),flush=True)
    print('DONE',label,now(),round(time.monotonic()-s0,1),flush=True)
def load(label):
    return [json.loads(p.read_text()) for p in sorted(prefix_group(label).glob('*.json'))]
def report(label,base=None,save=False,hard=False):
    records=load(label)
    if not records:return
    raw={run.key((x['version'],x['case'],x['seconds'],x['seed'])) for x in records}
    plan=set(json.loads((prefix_group(label)/'plan.txt').read_text())['keys'])
    assert raw<=plan
    print(label,len(raw),'/',len(plan))
    if save:
        assert raw==plan
        fields='case version seconds seed status score cost B quality E wall cpu os_lifetime peak_ws internal steps work diagnostics source_sha input_sha'.split()
        write(HERE/'evidence'/(label+'.csv'),[{k:x.get(k,'') if k!='diagnostics' else x.get(k,'').replace('\r\n','\n') for k in fields} for x in records])
    def invalid(r):
        return r['status']!='ok' or hard and (r.get('os_lifetime',r['wall'])>5 or r['peak_ws']>256*1024**2)
    def value(r):return 0 if invalid(r) else r['score']
    algorithms=sorted(set(x['version'] for x in records));base=base or algorithms[0]
    pair=lambda v:{(x['case'],x['seed']):x for x in records if x['version']==v}
    a=pair(base)
    for v in algorithms:
        b=pair(v);k=sorted(set(a)&set(b))
        if not k:continue
        m=collections.defaultdict(list)
        for i in k:
            assert a[i]['input_sha']==b[i]['input_sha']
            m[i[0]].append(value(b[i])-value(a[i]))
        d=np.array([np.mean(m[i]) for i in sorted(m)])
        low,hi=np.quantile(np.random.default_rng(6297823).choice(d,(4000,len(d))).mean(axis=1),[.025,.975])
        speed=[b[i]['steps']/a[i]['steps'] for i in k if a[i].get('steps') and b[i].get('steps')]
        print(v,len(k),len(d),sum((d>0).tolist()),sum((d<0).tolist()),*(round(float(x),5) for x in [d.mean(),low,hi,np.median(d),np.mean(speed) if speed else 0]),'failed',sum(invalid(b[i]) for i in k))
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('label');arg.add_argument('--save',action='store_true');arg.add_argument('--base');arg.add_argument('--hard',action='store_true')
    opt=arg.parse_args();report(opt.label,opt.base,opt.save,opt.hard)
