"""Paired exact-clock throughput experiment on the identical recorded wall schedule."""
from reach import *
import tempfile
PERF=WORK/'speed'
def playback():
    s=source()
    s=one(s,'#define OBSERVE(...) do {__VA_ARGS__;} while(false)','#define OBSERVE(...) ((void)0)')
    s=s[:s.index('    auto fp=fopen(getenv("OFF_TARGET")')]+s[s.index('#else\n    ticks.reserve'):]
    s=s[:s.index('    auto f=fopen(getenv("OFF_COUNTS")')]+s[s.index('#else\n    ft=fopen(getenv("OFF_TAPE")'):]
    return s
def transpose(s):
    s=one(s,'namespace Ledger {',r'''
alignas(64) int TT[N][N];
void refreshT(){
    for(int s=0;s<=n;s+=32)for(int j=0;j<=n;j++)
        for(int i=s;i<=min(n,s+31);i++)TT[j][i]=W[i][j];
}
namespace Ledger {''')
    s=one(s,'Entry a[512];','Entry a[704];')
    s=one(s,'a[used++]={&x,x};x+=d;','''a[used++]={&x,x};x+=d;
      uintptr_t off=uintptr_t(&x)-uintptr_t(&W[0][0]);
      if(off<sizeof(W)){
        int &t=TT[off/4%N][off/4/N];a[used++]={&t,t};t=x;
      }''')
    s=one(s,'initW();Learn::init();','initW();Learn::init();refreshT();')
    s=one(s,'W[i][j]=prior[i][j]-x[i]-y[j];','W[i][j]=prior[i][j]-x[i]-y[j];refreshT();')
    s=one(s,'int x=W[p[a]][p[b+1]], y=W[p[b]][p[d+1]], z=W[p[d]][p[a+1]];',
            'int x=reverse?TT[p[b+1]][p[a]]:W[p[a]][p[b+1]],y=W[p[b]][p[d+1]],z=reverse?W[p[d]][p[a+1]]:TT[p[a+1]][p[d]];')
    s=one(s,'int x=W[p[i-1]][p[j]],y=W[p[j]][p[i+1]];','int x=reverse?TT[p[j]][p[i-1]]:W[p[i-1]][p[j]],y=reverse?W[p[j]][p[i+1]]:TT[p[i+1]][p[j]];')
    s=one(s,'int z=W[p[j-1]][p[i]],t=W[p[i]][p[j+1]];','int z=reverse?W[p[j-1]][p[i]]:TT[p[i]][p[j-1]],t=reverse?TT[p[j+1]][p[i]]:W[p[i]][p[j+1]];')
    s=one(s,'int tail=side>0?W[p[b]][p[a+1]]:W[p[a]][p[b+1]];', 'int tail=side>0?W[p[b]][p[a+1]]:TT[p[b+1]][p[a]];')
    return one(s,'int head=side>0?W[p[a]][p[b+1]]:W[p[b]][p[a+1]];', 'int head=side>0?TT[p[b+1]][p[a]]:W[p[b]][p[a+1]];')
def debt(s):
    i=s.index('int prev[2]={},s=0;for(int i=0;i<owed')
    j=s.index('int j=min(x,y)',i)
    return s[:i]+r'''
    auto due=[&](int i){int k=f[i];return (k!=a&&k!=b&&k!=c&&k!=d)?g[i]:0;};
    int e0=due(0),e1=due(1),e2=due(2);
    int prev[]={e0?e0:e1?e1:e2,e0&&e1?e1:e0||e1?e2:0};
    '''+s[j:]
def speed_source(s,variant):
    if 'T' in variant:s=transpose(s)
    if 'D' in variant:s=debt(s)
    if 'N' in variant:s=one(s,'O3,unroll-loops','O3,no-unroll-loops')
    return s
def compile_many(variants):
    data=playback()
    for variant in variants:
        p=build.SRC/('speed'+variant+'.cpp')
        p.write_bytes(speed_source(data,variant).encode())
        build.compile_solver('speed'+variant,p,build.PARENTS['AL262'],['-O2','-std=gnu++23','-DMEASURE'])
def test(p,typ,rep,index):
    exe=BIN/('speed'+typ+'.exe')
    r=json.loads(p.read_text());case=r['case']
    PERF.mkdir(exist_ok=True);result=PERF/(case+'_'+typ+'_'+str(rep)+'.json')
    if result.exists():
        old=json.loads(result.read_text());assert old['run_sha']==sha(p) and old['exe_sha']==sha(exe);return
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock';ft.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        env=dict(os.environ,OFF_TAPE=str(ft),OFF_SECONDS=str(r['seconds']),OFF_SEED=str(r['seed']))
        with inputfile(case).open('rb') as f:
            t=time.perf_counter()
            proc=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,env=env)
            try:out,err=proc.communicate(timeout=40)
            except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
            wall=time.perf_counter()-t;cpu,rss=telemetry(proc)
        if proc.returncode:raise RuntimeError((case,proc.returncode,err[:800]))
        assert list(map(int,out.split()))==r['order'] and list(map(int,err.split()))==r['stat'],(case,typ,err,r['stat'])
        dump(result,dict(case=case,variant=typ,rep=rep,index=index,run_sha=sha(p),exe_sha=sha(exe),cpu=cpu,wall=wall,rss=rss,stop=now()))
        print(case,typ,rep,round(wall,4),round(cpu,4),flush=True)
def report(dest=None):
    rows=[json.loads(p.read_text()) for p in sorted(PERF.glob('*.json'))]
    if not rows:return
    base={(r['case'],r['rep']):r for r in rows if r['variant']=='B'}
    for typ in sorted(set(r['variant'] for r in rows)):
        matched=[(r,base[r['case'],r['rep']]) for r in rows if r['variant']==typ and (r['case'],r['rep']) in base]
        if not matched:continue
        for k in ['cpu','wall']:
            x=np.array([math.log(b[k]/r[k]) for r,b in matched])
            print(typ,k,len(x),round(math.exp(x.mean()),5),round(math.exp(np.median(x)),5),sum(x>0))
    if dest:table(dest,rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default='B,N,T,D');p.add_argument('--reps',type=int,default=2)
    p.add_argument('--save',type=Path);p.add_argument('--until');o=p.parse_args()
    variants=o.variants.split(',')
    if o.make:compile_many(variants)
    if o.run:
        r=random.Random(123242);tasks=[]
        for file in sorted(REC.glob('*.json')):
            order=variants[:];r.shuffle(order)
            tasks.append((file,order))
        for rep in range(o.reps):
            for file,order in tasks:
                for i,typ in enumerate(order if rep%2==0 else order[::-1]):
                    if o.until and time.time()+41>dt.datetime.fromisoformat(o.until).timestamp():sys.exit(0)
                    test(file,typ,rep,i)
    report(o.save)
