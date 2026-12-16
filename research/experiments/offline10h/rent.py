"""T05. Restricted counterfactuals on the exact clock. Compare with prior fork data."""
from lab import *
import fork,profile_replay,trace,argparse
FOLDER=WORK/'rent80'
H=12
LOCAL=fork.LOCAL+[x+str(i) for i in range(3) for x in ['a','b','u','v']]+['lx0','ry0']
def code():
    s=profile_replay.withnoise(tape_source())
    extra=one((OLD/'fork.hpp').read_text(),'H=6,D=38',f'H={H},D={len(LOCAL)}')
    extra=one(extra,'copy_n(list,D,r.data);','copy_n(list,38,r.data);Rent::add(r.data+38,weakpos,unit*invB);')
    s=one(s,'void chained(double end){','\n'+(HERE/'rent.hpp').read_text()+'\n'+extra+'\nvoid chained(double end){')
    s=one(s,'Reach::open();','Reach::open();Fork::open();')
    s=one(s,'Reach::close();','Reach::close();Fork::finish();')
    s=one(s,'initW();Learn::init();','initW();Learn::init();Rent::init();')
    s=one(s,'if(r.highest< -1e10)break;double before=','if(r.highest< -1e10)break;Fork::choose(r,wait,k,depth,progress,T,orig,kbest,visited);double before=')
    return s
def unpack(raw):
    d=len(LOCAL)
    q=np.frombuffer(raw,dtype='<f8').reshape(-1,len(fork.COMMON)+2*(d+2*(H+1)))
    a=q[:,:len(fork.COMMON)];b=q[:,len(fork.COMMON):].reshape(len(q),2,-1)
    x=b[:,:,:d];y=b[:,:,d:].reshape(len(q),2,2,H+1)
    assert np.isfinite(q).all() and np.allclose(y[:,:,:,0],x[:,:,1,None])
    assert (np.diff(y,axis=-1)>=0).all() and np.all(x[:,0,0]>=x[:,1,0]-1e-9)
    return a,x,y
def measure(p,count):
    FOLDER.mkdir(exist_ok=True)
    exe=BIN/'rent.exe';ex=exe_info('rent')['exe_sha']
    j=json.loads(p.read_text());case=j['case'];z,h=run.readcase(case);assert h==j['input_sha']
    f=FOLDER/p.name;res=f.with_suffix('.zdata')
    if f.exists():
        m=json.loads(f.read_text())
        assert m['data']==sha(res) and m['exe']==ex and m['base']==sha(p) and count==m['count']
        return
    with tempfile.TemporaryDirectory(dir=WORK) as tmp:
        ft=Path(tmp)/'clock';data=Path(tmp)/'data'
        tape=p.with_suffix('.tape');assert sha(tape)==j['tape_sha']
        ft.write_bytes(zlib.decompress(tape.read_bytes()))
        skip=max(1,round(j['stat'][4]/count))
        env=dict(OFF_TAPE=str(ft),OFF_SECONDS=str(j['seconds']),OFF_SEED=str(j['seed']),FORK_OUT=str(data),FORK_SKIP=str(skip))
        st,out,err=invoke([exe],run.inputfile(case),env=env,timeout=90+j['seconds']*3)
        if st['exit'] or list(map(int,out.split()))!=j['order'] or list(map(int,err.split()))!=j['stat']:raise ValueError((case,st,err[:450]))
        raw=data.read_bytes();a,x,y=unpack(raw)
        res.write_bytes(zlib.compress(raw,1))
        dump(f,dict(case=case,base=sha(p),exe=ex,count=count,skip=skip,samples=len(a),data=sha(res),**st))
        print('ok',case,len(a),round(st['wall'],3),flush=True)
def dataset(split):
    names=[];values=[]
    for p in sorted(FOLDER.glob('dev'+str(split)+'*.json')):
        j=json.loads(p.read_text());r=p.with_suffix('.zdata');assert sha(r)==j['data']
        a,x,y=unpack(zlib.decompress(r.read_bytes()))
        names.extend([j['case']]*len(a));values.append((a,x,y))
    return (np.array(names),*(np.concatenate(q) for q in zip(*values)))
if __name__=='__main__':
    q=argparse.ArgumentParser()
    q.add_argument('--make',action='store_true');q.add_argument('--old',action='store_true')
    q.add_argument('--long',action='store_true');q.add_argument('--limit',type=int,default=16)
    opt=q.parse_args()
    if opt.make:compile_cpp('rent',code(),flags=trace.FLAGS+['-DMEASURE'])
    if opt.old:
        for f in trace.clocks(0)[:opt.limit]:
            if not freed():break
            measure(f,2500)
    if opt.long:
        for f in trace.clocks(1)[:opt.limit]:
            if not freed():break
            measure(f,4500)
