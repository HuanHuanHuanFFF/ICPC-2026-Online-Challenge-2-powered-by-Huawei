"""T21. Reconstruct piecewise constant working and best permutations on both clock pools."""
from lab import *
import trace,argparse
DIR=WORK/'live';DIR.mkdir(exist_ok=True)
def code():
    s=tape_source()
    s=one(s,'void chained(double end){',r'''
namespace Life{
 FILE *file;char buf[1<<20];
 Plan last[2];bool seen[2];
 void open(){
    file=fopen(getenv("FILEOUT"),"wb");if(!file)abort();
    setvbuf(file,buf,_IOFBF,sizeof buf);
 }
 void emit(ll k,int t,const Plan& a){
    if(seen[t]&&!memcmp(a.a+1,last[t].a+1,n*4))return;
    seen[t]=true;last[t]=a;
    unsigned short out[N];
    for(int i=0;i<n;i++)out[i]=a.a[i+1];
    int x[2]={int(k),t};
    if(fwrite(x,4,2,file)!=2||fwrite(out,2,n,file)!=n)abort();
 }
 void close(){
   if(fclose(file))abort();
 }
}
void chained(double end){''')
    s=one(s,'Reach::open();','Reach::open();Life::open();')
    s=one(s,'Reach::close();','Life::close();Reach::close();')
    # A row k refers to the instant before entering chain k, including a possible Flux update.
    s=one(s,'}Repair r{};r.pivot=pick(n+1);','}Life::emit(chains,0,cur);Life::emit(chains,1,best);Repair r{};r.pivot=pick(n+1);')
    return s
def layout(n):return np.dtype([('k','<i4'),('best','<i4'),('a','<u2',n)])
def load(meta):
    rec=json.loads(meta.read_text());f=meta.with_suffix('.changes')
    assert rec['data']==sha(f)
    j=trace.OBS/meta.name
    assert rec['watch']==sha(j)
    tape=trace.clock_path(meta.name)
    t=json.loads(tape.read_text())
    a=np.frombuffer(zlib.decompress(j.with_suffix('.logz').read_bytes()),dtype=trace.dtype)
    b=np.frombuffer(zlib.decompress(f.read_bytes()),dtype=layout(len(t['order'])))
    times=np.frombuffer(zlib.decompress(tape.with_suffix('.tape').read_bytes()),dtype='<f8')[a['time']-1]
    return t,a,b,times
def verify(z,raw,a):
    # Verify every score and permutation, explicitly checking edges on a deterministic subsample.
    n=z.n
    assert raw['k'][0]==0 and raw['k'][1]==0 and np.all(np.diff(raw['k'])>=0)
    for i in range(0,len(raw),1024):
        b=raw[i:i+1024];x=b['a'].astype('i4')-1
        assert np.all(np.sort(x,axis=1)==np.arange(n))
        assert np.all((np.arange(n)>=z.windows[x,0])&(np.arange(n)<=z.windows[x,1]))
        y=z.o[x]
        c=((z.L+y.cumsum(1)-y)*z.p[x]+y*z.q[x]).sum(1)
        D=z.Q+z.s[x[:,:-1],x[:,1:]].sum(1)
        E=z.r[x[:,:-1],x[:,1:]].sum(1)
        assert np.all(c<=z.B)
        val=np.log(D)-c/z.B-2e-6*E
        true=np.where(b['best'],a['best'][b['k']],a['current'][b['k']])
        assert abs(val-true).max()<1e-10
        choose=x[(np.arange(i,i+len(x))%32==0) | (b['best']==1)]
        pos=np.argsort(choose,axis=1)
        if len(z.edges):assert np.all(pos[:,z.edges[:,0]]<pos[:,z.edges[:,1]])
    for h in [0,1]:
        y=raw['k'][raw['best']==h]
        z0=a['best' if h else 'current']
        idx=y[np.searchsorted(y,np.arange(len(a)),side='right')-1]
        assert np.all(z0[idx]==z0)
def process(f):
    meta=DIR/f.name;out=meta.with_suffix('.changes')
    w=trace.OBS/f.name;ex=exe_info('life')['exe_sha']
    if meta.exists():
        q=json.loads(meta.read_text())
        assert q['exe']==ex and q['watch']==sha(w) and q['data']==sha(out)
        return
    j=json.loads(f.read_text());c=j['case'];z,h=run.readcase(c)
    assert h==j['input_sha']
    tick=f.with_suffix('.tape');assert j['tape_sha']==sha(tick)
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        p=Path(tmp)/'go';r=Path(tmp)/'data'
        p.write_bytes(zlib.decompress(tick.read_bytes()))
        env=dict(OFF_SEED=str(j['seed']),OFF_SECONDS=str(j['seconds']),OFF_TAPE=str(p),FILEOUT=str(r))
        st,y,e=invoke([BIN/'life.exe'],run.inputfile(c),env=env,timeout=j['seconds']*3+22.)
        assert st['exit']==0 and list(map(int,y.split()))==j['order'] and list(map(int,e.split()))==j['stat'],(c,e[:200],st)
        rows=np.memmap(r,dtype=layout(z.n),mode='r')
        a=np.frombuffer(zlib.decompress(w.with_suffix('.logz').read_bytes()),dtype=trace.dtype)
        v0=time.process_time();verify(z,rows,a)
        first=int(np.sum(rows['best']))
        with out.open('wb') as dst:
            compressor=zlib.compressobj(1)
            for i in range(0,len(rows),4096):dst.write(compressor.compress(rows[i:i+4096].tobytes()))
            dst.write(compressor.flush())
        dump(meta,dict(case=c,seed=j['seed'],seconds=j['seconds'],watch=sha(w),exe=ex,data=sha(out),cur=len(rows)-first,best=first,check_cpu=time.process_time()-v0,**st))
        print(c,len(rows),first,round(st['wall'],2),out.stat().st_size,flush=True)
        del rows
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--dev',default='0,1')
    v=p.parse_args()
    if v.make:compile_cpp('life',code(),flags=trace.FLAGS+['-DMEASURE'])
    for k in v.dev.split(','):
        for f in trace.clocks(k):
            if memory()<2750 or __import__('shutil').disk_usage(WORK).free<4*1024**3:break
            process(f)
