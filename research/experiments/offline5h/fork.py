from profile_replay import *
FOLDER=WORK/'fork'
COMMON='chains steps f k remaining temp cur incumbent beta noise rewound pending history debt'.split()
LOCAL='h val perturb weak second third fee risk split swap unit width drift area site rebate promoted xl xr yl yr xm ym forced degx degy samex samey dummy det xlo yhi lx ly credit credit2 degree loss'.split()
def compile_fork():
    s=source()
    s=one(s,'#define OBSERVE(...) do {__VA_ARGS__;} while(false)','#define OBSERVE(...) ((void)0)')
    s=s[:s.index('    auto fp=fopen(getenv("OFF_TARGET")')]+s[s.index('#else\n    ticks.reserve'):]
    s=s[:s.index('    auto f=fopen(getenv("OFF_COUNTS")')]+s[s.index('#else\n    ft=fopen(getenv("OFF_TAPE")'):]
    s=withnoise(s)
    s=one(s,'void chained(double end){','\n'+(HERE/'fork.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'Reach::open();','Reach::open();Fork::open();')
    s=one(s,'Reach::close();','Reach::close();Fork::finish();')
    s=one(s,'if(r.highest< -1e10)break;double before=','if(r.highest< -1e10)break;Fork::choose(r,wait,k,depth,progress,T,orig,kbest,visited);double before=')
    p=build.SRC/'fork.cpp';p.write_bytes(s.encode())
    build.compile_solver('fork',p,build.PARENTS['AL262'],['-O2','-std=gnu++23','-DMEASURE'])
def unpack(buf):
    q=np.frombuffer(buf,dtype='<f8').reshape(-1,len(COMMON)+2*(len(LOCAL)+14))
    a=q[:,:len(COMMON)];b=q[:,len(COMMON):].reshape(len(q),2,-1)
    feats=b[:,:,:len(LOCAL)];results=b[:,:,len(LOCAL):].reshape(len(q),2,2,7)
    assert np.isfinite(q).all() and np.allclose(results[:,:,:,0],feats[:,:,1,None])
    assert (np.diff(results,axis=-1)>=0).all()
    assert np.all(feats[:,0,0]>=feats[:,1,0]-1.e-9)
    return a,feats,results
def measure_fork(p,count):
    FOLDER.mkdir(exist_ok=True)
    exe=BIN/'fork.exe'
    r=json.loads(p.read_text());case=r['case']
    result=FOLDER/p.name;arr=result.with_suffix('.zdata')
    if result.exists():
        old=json.loads(result.read_text());assert old['run_sha']==sha(p) and old['exe_sha']==sha(exe) and old['count']==count;return
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock'
        ft.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        data=Path(tmp)/'pairs'
        skip=max(1,round(r['stat'][4]/count))
        env=dict(os.environ,OFF_TAPE=str(ft),OFF_SECONDS=str(r['seconds']),OFF_SEED=str(r['seed']),FORK_OUT=str(data),FORK_SKIP=str(skip))
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=54)
            except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t;cpu,rss=telemetry(proc)
        if proc.returncode:raise RuntimeError((case,proc.returncode,err[:800]))
        assert list(map(int,out.split()))==r['order'] and list(map(int,err.split()))==r['stat'],(case,err,r['stat'])
        buf=data.read_bytes();a,feat,y=unpack(buf)
        arr.write_bytes(zlib.compress(buf,1))
        dump(result,dict(case=case,run_sha=sha(p),exe_sha=sha(exe),cpu=cpu,wall=wall,rss=rss,stop=now(),count=count,samples=len(a),skip=skip,data_sha=sha(arr)))
        print(case,len(a),round(wall,3),round((y[:,0,:,-1]-y[:,1,:,-1]).mean(),4),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--until');p.add_argument('--count',type=int,default=1900)
    opt=p.parse_args()
    if opt.make:compile_fork()
    if opt.run:
        for file in sorted(REC.glob('*.json')):
            if opt.until and time.time()+57>dt.datetime.fromisoformat(opt.until).timestamp():break
            measure_fork(file,opt.count)
