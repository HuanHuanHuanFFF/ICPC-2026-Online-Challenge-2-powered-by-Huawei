from profile_replay import *
SH=WORK/'shadow'
def body(s,measure):
    code=(HERE/'r8.hpp').read_text()
    if not measure:
        code=code[:code.index('#ifdef SHADOW_LOG')]+code[code.index('#endif')+6:]
        code=code[:code.index('#ifdef SHADOW_LOG')]+code[code.index('#else')+5:code.index('#endif')]+code[code.index('#endif')+6:]
    s=one(s,'struct Repair {','\n'+code+'\nstruct Repair {')
    s=one(s,'double h=x+y+z-Ck(a)',r'''Close::note(x+y+z-Ck(a)-Ck(b)-Ck(d)-coeff*dc,a,b,b,d);
        double h=x+y+z-Ck(a)''')
    s=one(s,'double h=x+y+z+t-Ck(i-1)',r'''Close::note(x+y+z+t-Ck(i-1)-Ck(i)-Ck(j-1)-Ck(j)-coeff*dc,i-1,i,j-1,j);
        double h=x+y+z+t-Ck(i-1)''')
    s=one(s,'double z=v+w+m+t-price(a,a)',r'''double physical=v+w+m+t-price(a,a)-price(b,b)-price(c,c)-price(d,d)-f.coeff*dc;
        if(D>0)Close::note(physical,a,b,c,d);else Close::note(physical,n-d,n-c,n-b,n-a);
        double z=v+w+m+t-price(a,a)''')
    s=one(s,'bool visited=false,pickedBackup=false;', 'Close::available=false;Close::start(orig,T,progress);bool visited=false,pickedBackup=false;')
    s=one(s,'r.prepare(wait,k+2<depth,k);r.scan();','r.prepare(wait,k+2<depth,k);Close::stage();r.scan();')
    s=one(s,'if(k)Site::note(r.pivot,r.highest);','Close::remember();if(k)Site::note(r.pivot,r.highest);')
    tail='Close::trace(progress,kbest,orig,T);' if measure else 'Close::finish(kbest,orig,lo,hi,changed,keep);'
    return one(s,'book.undo();if(Learn::count)','book.undo();'+tail+'if(Learn::count)')
def compile_shadow():
    s=source()
    s=one(s,'#define OBSERVE(...) do {__VA_ARGS__;} while(false)','#define OBSERVE(...) ((void)0)')
    s=s[:s.index('    auto fp=fopen(getenv("OFF_TARGET")')]+s[s.index('#else\n    ticks.reserve'):]
    s=s[:s.index('    auto f=fopen(getenv("OFF_COUNTS")')]+s[s.index('#else\n    ft=fopen(getenv("OFF_TAPE")'):]
    s=body(s,True)
    s=one(s,'Reach::open();','Reach::open();Close::mode=3;')
    s=one(s,'Reach::close();','Reach::close();Close::done();')
    p=build.SRC/'shadow.cpp';p.write_bytes(s.encode())
    build.compile_solver('shadow',p,build.PARENTS['AL262'],['-O2','-std=gnu++23','-DMEASURE','-DSHADOW_LOG'])
def measure_one(p):
    SH.mkdir(exist_ok=True);exe=BIN/'shadow.exe';r=json.loads(p.read_text());case=r['case'];result=SH/p.name
    if result.exists():
        old=json.loads(result.read_text());assert old['run_sha']==sha(p) and old['exe_sha']==sha(exe);return
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock';ft.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        data=Path(tmp)/'summary'
        env=dict(os.environ,OFF_TAPE=str(ft),OFF_SECONDS=str(r['seconds']),OFF_SEED=str(r['seed']),OFF_SHADOW=str(data))
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=75)
            except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t;cpu,rss=telemetry(proc)
        if proc.returncode:raise RuntimeError((case,proc.returncode,err[:800]))
        assert list(map(int,out.split()))==r['order'] and list(map(int,err.split()))==r['stat'],(case,err,r['stat'])
        fields='chains found better real record same miss'.split();extra='amount activity newrec terminal'.split()
        raw=data.read_bytes();assert len(raw)==(4*11+3)*8
        blocks=np.frombuffer(raw,count=4,dtype=[(k,'<i8') for k in fields]+[(k,'<f8') for k in extra])
        assert blocks['chains'].sum()==r['stat'][3]
        stats=np.frombuffer(raw,offset=4*11*8,dtype='<i8').tolist()
        rows=[{k:b[k].item() for k in fields+extra} for b in blocks]
        dump(result,dict(case=case,run_sha=sha(p),exe_sha=sha(exe),cpu=cpu,wall=wall,rss=rss,stop=now(),stats=stats,rows=rows))
        print(case,round(wall,3),stats,blocks['better'].sum(),blocks['record'].sum(),round(blocks['terminal'].sum(),8),flush=True)
def summary(out=None):
    data=[json.loads(p.read_text()) for p in SH.glob('*.json')]
    if not data:return
    records=[dict(case=d['case'],phase=i,**row) for d in data for i,row in enumerate(d['rows'])]
    print(len(data),'graphs')
    if out:table(out,records)
    for i in range(5):
        subset=[r for r in records if i==4 or r['phase']==i]
        print(i,{k:round(sum(r[k] for r in subset),5) for k in records[0] if k not in ['case','phase']})
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--until');p.add_argument('--save',type=Path)
    opt=p.parse_args()
    if opt.make:compile_shadow()
    if opt.run:
        for file in sorted(REC.glob('*.json')):
            if opt.until and time.time()+80>dt.datetime.fromisoformat(opt.until).timestamp():break
            measure_one(file)
    summary(opt.save)
