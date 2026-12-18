"""T01 clock-identical replay and conditional histories of accepted states."""
from lab import *
import argparse
BASE=WORK/'clock'
OBS=WORK/'t01'
def clock_path(name):
    return next(p for p in [CACHE/'reach'/name,BASE/name,WORK/'recovered'/name] if p.exists())
def clocks(group):
    return sorted({clock_path(f.name) for folder in [CACHE/'reach',BASE,WORK/'recovered'] for f in folder.glob('dev'+str(group)+'*.json')},key=lambda p:p.name)
FLAGS=['-O2','-std=gnu++23']
dtype=[(k,'<i8') for k in 'chain steps work time seed'.split()]+[(k,'<f8') for k in 'progress temp current best offered chosen'.split()]+[(k,'<i4') for k in 'depth used pivot before after reset'.split()]
def src():
    s=tape_source()
    s=one(s,'void chained(double end){',r'''
namespace Memo{
FILE *dest;char buf[1<<20];
struct Row{
  ll chain,steps,work,time;uint64_t key;
  double progress,temp,current,best,offered,chosen;
  int depth,used,pivot,before,after,reset;
} row;
static_assert(sizeof(Row)==112);
void start(){
    dest=fopen(getenv("LOG"),"wb");if(!dest)abort();setvbuf(dest,buf,_IOFBF,sizeof buf);
}
void finish(){if(fclose(dest))abort();}
}
void chained(double end){''')
    s=one(s,'Reach::open();','Reach::open();Memo::start();')
    s=one(s,'Reach::close();','Memo::finish();Reach::close();')
    s=one(s,'}Repair r{};r.pivot=pick(n+1);',r'''}
    auto& rec=Memo::row;
    rec={chains,steps,scanned,(ll)Reach::at,seed,progress,blockT/edgeScale,cur.value(),bestVal,0.,0.,0,0,0,0,0,0};
    Repair r{};r.pivot=pick(n+1);''')
    s=one(s,'Move trail[64];','Move trail[64];rec.depth=depth;rec.pivot=r.pivot;rec.before=cur.a[r.pivot];rec.after=cur.a[r.pivot+1];')
    s=one(s,'if((ctrl&8)&&cur.value()<bestVal-24.*T/price){cur=best;', 'if((ctrl&8)&&cur.value()<bestVal-24.*T/price){rec.reset=1;cur=best;')
    s=one(s,'Learn::sync();','Learn::sync();rec.used=changed;rec.offered=kbest;rec.chosen=cur.value();if(fwrite(&rec,sizeof(rec),1,Memo::dest)!=1)abort();')
    return s
def compile_all():
    compile_cpp('watch',src(),flags=FLAGS+['-DMEASURE'])
    compile_cpp('chrono',tape_source(),flags=FLAGS)
def measure(p):
    r=json.loads(p.read_text());case=r['case'];z,h=run.readcase(case);assert h==r['input_sha']
    OBS.mkdir(exist_ok=True)
    meta=OBS/p.name;res=meta.with_suffix('.logz')
    ex=exe_info('watch')['exe_sha']
    if meta.exists():
        j=json.loads(meta.read_text())
        assert j['exe']==ex and j['base']==sha(p) and j['data']==sha(res)
        return
    t=p.with_suffix('.tape');assert sha(t)==r['tape_sha']
    with tempfile.TemporaryDirectory(dir=WORK) as root:
        tape=Path(root)/'clock';log=Path(root)/'log'
        tape.write_bytes(zlib.decompress(t.read_bytes()))
        st,out,err=invoke([BIN/'watch.exe'],run.inputfile(case),dict(OFF_TAPE=str(tape),LOG=str(log),OFF_SECONDS=str(r['seconds']),OFF_SEED=str(r['seed'])),timeout=20+r['seconds']*4)
        assert st['exit']==0 and list(map(int,out.split()))==r['order'] and list(map(int,err.split()))==r['stat'],(case,st,err[:300])
        a=np.fromfile(log,dtype=dtype);assert len(a)==r['stat'][3] and np.all(a['chain']==np.arange(len(a)))
        res.write_bytes(zlib.compress(a.tobytes(),1))
        dump(meta,dict(case=case,exe=ex,base=sha(p),data=sha(res),seconds=r['seconds'],count=len(a),**st))
        print(case,len(a),round(st['wall'],3),flush=True)
def record(case,secs,seed):
    BASE.mkdir(exist_ok=True)
    f=BASE/f'{case}_{secs:g}_{seed}.json';t=f.with_suffix('.tape')
    z,h=run.readcase(case);ex=exe_info('chrono')['exe_sha']
    if f.exists():
        old=json.loads(f.read_text());assert old['exe']==ex and old['input_sha']==h and old['tape_sha']==sha(t);return f
    st,out,err=invoke([BIN/'chrono.exe'],run.inputfile(case),dict(OFF_TAPE=str(t),OFF_SECONDS=str(secs),OFF_SEED=str(seed)),timeout=10+secs*1.4)
    assert not st['exit'],(case,st,err)
    sc=bench.inspect(z,out)
    stat=list(map(int,err.split()))
    assert sc['status']=='ok' and len(stat)==9 and t.stat().st_size==8*stat[0]
    t.write_bytes(zlib.compress(t.read_bytes(),1))
    dump(f,dict(case=case,input_sha=h,exe=ex,stat=stat,order=list(map(int,out.split())),seconds=secs,seed=seed,tape_sha=sha(t),**sc,**st))
    return f
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--old',action='store_true');p.add_argument('--dev',type=int);p.add_argument('--seconds',type=float,default=25);p.add_argument('--seed',type=int,default=727764532323);p.add_argument('--count',type=int,default=16)
    p.add_argument('--replay25',action='store_true')
    a=p.parse_args()
    if a.make:compile_all()
    if a.old:
        for f in clocks(0)[:a.count]:
            if not freed():break
            measure(f)
    if a.replay25:
        for f in clocks(1)[:a.count]:
            if not freed():break
            measure(f)
    if a.dev!=None:
        for c in dev(a.dev)[:a.count]:
            if not freed():break
            t=record(c,a.seconds,a.seed)
            if not freed():break
            measure(t)
