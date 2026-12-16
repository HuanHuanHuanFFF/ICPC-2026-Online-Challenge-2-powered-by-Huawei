from reach import *
import tempfile
FIELDS='calls same moved up rec empty cycle excess repeat again over attempts back steps swaps chord rot scan total scan_ns cross_ns swap_ns motion_ns cycles_ns'.split()
EXTRA='temp jit noise gap expected prob visits subcost'.split()
def withnoise(s):
    s=one(s,'inline void offer(double h,','double maxpert=0,altpert=0; inline void offer(double pert,double h,')
    s=one(s,'if(h>highest){second=highest;','if(h>highest){altpert=maxpert;maxpert=pert;second=highest;')
    s=one(s,'second=h;backup.a=a;','altpert=pert;second=h;backup.a=a;')
    for expr in ['x+y+z-Ck(a)','x+y+z+t-Ck(i-1)']:
        s=one(s,'double h='+expr,'double pert=temp*jitter();double h='+expr)
    assert s.count('coeff*dc+temp*jitter();')==2
    s=s.replace('coeff*dc+temp*jitter();','coeff*dc+pert;').replace('if(h>second)offer(h,','if(h>second)offer(pert,h,')
    s=one(s,'double z=v+w+m+t-price(a,a)','double pert=f.temp*jitter();double z=v+w+m+t-price(a,a)')
    s=one(s,'f.coeff*dc-f.beta*max(-250000,min(weak,0))+f.temp*jitter();','f.coeff*dc-f.beta*max(-250000,min(weak,0))+pert;')
    s=one(s,'f.second=f.highest;f.highest=z;','f.second=f.highest;f.highest=z;f.altpert=f.maxpert;f.maxpert=pert;')
    return s
def profile_src():
    s=source()
    s=one(s,'#define OBSERVE(...) do {__VA_ARGS__;} while(false)','#define OBSERVE(...) ((void)0)')
    s=s[:s.index('    auto fp=fopen(getenv("OFF_TARGET")')]+s[s.index('#else\n    ticks.reserve'):]
    s=s[:s.index('    auto f=fopen(getenv("OFF_COUNTS")')]+s[s.index('#else\n    ft=fopen(getenv("OFF_TAPE")'):]
    s=withnoise(s)
    s=one(s,'struct Repair {','\n'+(HERE/'profile.hpp').read_text()+'\nstruct Repair {')
    s=one(s,'if(pick(100)<swapprob){','if(pick(100)<swapprob){')
    s=one(s,'if(arcMode==2||','if(Meter::timing)Meter::z->swap_ns+=Meter::tick()-Meter::time1;if(arcMode==2||')
    s=one(s,'bool visited=false,pickedBackup=false;', 'Meter::start(progress,T,r.pivot);bool visited=false,pickedBackup=false;')
    s=one(s,'r.prepare(wait,k+2<depth,k);r.scan();',r'''r.prepare(wait,k+2<depth,k);
       ll cnt0=scanned;
       if(Meter::timing)Meter::time1=Meter::tick();
       r.scan();Meter::z->scan+=scanned-cnt0;
       if(Meter::timing){auto endtick=Meter::tick();Meter::z->scan_ns+=endtick-Meter::time1;Meter::time1=endtick;}''')
    s=one(s,'if(k)Site::note(r.pivot,r.highest);',r'''if(Meter::timing)Meter::z->cross_ns+=Meter::tick()-Meter::time1;
       auto zz=Meter::z;
       if(r.highest> -1.e10){
         zz->jit+=r.temp/edgeScale;zz->noise+=r.maxpert/edgeScale;zz->visits++;
         if(r.second> -1.e10){zz->attempts++;zz->prob+=r.highest-r.maxpert<r.second-r.altpert;}
       }
       if(k)Site::note(r.pivot,r.highest);''')
    s=one(s,'++rewound;reroute.reverse','++zz->back;++rewound;reroute.reverse')
    s=one(s,'if(r.highest< -1e10)break;double before=','if(r.highest< -1e10){if(!k)zz->empty++;break;}double before=')
    s=one(s,'q.apply();++steps;',r'''if(Meter::timing)Meter::time1=Meter::tick();q.apply();++steps;
       if(Meter::timing)zz->motion_ns+=Meter::tick()-Meter::time1;
       Meter::step(orig,q.a,q.b,q.c,q.d,k);''')
    s=one(s,'book.undo();if(Learn::count)','Meter::z->rec+=bestVal>record;Meter::z->same+=changed&&kbest==orig;book.undo();if(Learn::count)')
    s=one(s,'Learn::sync();','Learn::sync();Meter::finish(origin,T,orig);')
    s=one(s,'Reach::close();','Reach::close();Meter::save();')
    return s
def compile_meter():
    p=build.SRC/'meter.cpp';p.write_bytes(profile_src().encode())
    build.compile_solver('meter',p,build.PARENTS['AL262'],['-O2','-std=gnu++23','-DMEASURE'])
METER=WORK/'meter'
def measure(p):
    METER.mkdir(exist_ok=True)
    exe=BIN/'meter.exe'
    r=json.loads(p.read_text());case=r['case']
    result=METER/p.name
    if result.exists():
        old=json.loads(result.read_text());assert old['run_sha']==sha(p) and old['exe_sha']==sha(exe);return
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock'
        ft.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        data=Path(tmp)/'profile'
        env=dict(os.environ,OFF_TAPE=str(ft),OFF_SECONDS=str(r['seconds']),OFF_SEED=str(r['seed']),PROFILE=str(data))
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=38)
            except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t;cpu,rss=telemetry(proc)
        if proc.returncode:raise RuntimeError((case,proc.returncode,err[:800]))
        assert list(map(int,out.split()))==r['order'] and list(map(int,err.split()))==r['stat'],(case,err,r['stat'])
        rec=np.fromfile(data,dtype=[(k,'<i8') for k in FIELDS]+[(k,'<f8') for k in EXTRA])
        assert len(rec)==6 and [int(rec[k].sum()) for k in ['calls','steps','scan']]==r['stat'][3:6]
        z=[{k:b[k].item() for k in FIELDS+EXTRA} for b in rec]
        dump(result,dict(case=case,run_sha=sha(p),exe_sha=sha(exe),cpu=cpu,wall=wall,rss=rss,stop=now(),blocks=z))
        print(case,round(wall,3),flush=True)
def report(save=None):
    arr=[]
    for p in sorted(METER.glob('*.json')):
        z=json.loads(p.read_text())
        for i,b in enumerate(z['blocks']):arr.append(dict(case=z['case'],phase=i,**b))
    if not arr:return
    if save:table(save,arr)
    def data(rows):
        def val(name):return sum(r[name] for r in rows)
        def fr(key,name='calls'):return val(key)/max(1,val(name))
        return [val('calls'),fr('steps'),fr('scan','steps'),fr('same'),fr('moved'),fr('up'),fr('rec'),fr('cycle'),
          fr('excess','steps'),fr('repeat','steps'),fr('again'),fr('over','moved'),fr('expected'),fr('back','steps'),
          fr('noise','visits'),fr('prob','attempts'),fr('temp'),fr('gap'),fr('swaps','steps'),fr('chord','steps'),
          fr('scan_ns','total'),fr('swap_ns','total'),fr('cross_ns','total'),fr('motion_ns','total'),fr('cycles_ns','total')]
    print('sample calls steps scan same moved up record cycle postcycle repeat requery revisit exp back noise flip temp gap swap chord scan_t swap_t cross_t move_t cycle_t')
    for k in list(range(6))+['ALL']+sorted(set(r['case'] for r in arr)):
        sub=[r for r in arr if k=='ALL' or r['phase']==k or r['case']==k]
        print(k,' '.join(f'{v:.4f}' if isinstance(v,float) else str(v) for v in data(sub)))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--until');p.add_argument('--save',type=Path)
    opt=p.parse_args()
    if opt.make:compile_meter()
    if opt.run:
        for file in sorted(REC.glob('*.json')):
            if opt.until and time.time()+40>dt.datetime.fromisoformat(opt.until).timestamp():break
            measure(file)
    report(opt.save)
