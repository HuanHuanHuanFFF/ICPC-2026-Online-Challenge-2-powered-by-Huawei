"""T52. Same-clock final-branch recovery traces and censored samples."""
from trace import *
DEST=WORK/'recover';DEST.mkdir(exist_ok=True)
FIELDS='chain step remain progress temp slot x y offer raw pivot prior expect site pending loss peak left0 right0 left1 right1 span0 span1 mob0 mob1 deg0 deg1 scoreA gap edgeCost odds used next future lag completion record'.split()
def source():
    s=tape_source()
    s=one(s,'void chained(double end){',(HERE/'recover.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'Reach::open();','Reach::open();Recover::open();')
    s=one(s,'Reach::close();','Recover::close();Reach::close();')
    s=one(s,'Learn::sample(r.pivot,val);','Learn::sample(r.pivot,val);Recover::log0(r.pivot,depth,progress,T,val,before,orig,record,kbest,r.highest,r.beta,wait.rebate(),r.active);')
    s=one(s,'book.undo();if(Learn::count)Learn::finish(', 'book.undo();Recover::finish(orig,record,depth);if(Learn::count)Learn::finish(')
    return s
def make():return compile_cpp('recover',source(),flags=FLAGS+['-DMEASURE'])
def view(p):
    x=np.memmap(p,dtype='<f4',mode='r').reshape(-1,len(FIELDS))
    return dict(zip(FIELDS,x.T,strict=True))
def runone(path,mask):
    j=json.loads(path.read_text());c=j['case'];z,h=run.readcase(c)
    assert h==j['input_sha']
    log=DEST/(c+'.raw');meta=log.with_suffix('.json');ex=exe_info('recover')
    if meta.exists():
        q=json.loads(meta.read_text());assert sha(log)==q['data'] and q['source']==ex['source_sha'] and q['clock']==sha(path) and q['mask']==mask
        return q
    orig=path.with_suffix('.tape');assert sha(orig)==j['tape_sha']
    with tempfile.TemporaryDirectory(dir=DEST) as root:
        tape=Path(root)/'clock';tape.write_bytes(zlib.decompress(orig.read_bytes()))
        env=dict(OFF_SECONDS=str(j['seconds']),OFF_SEED=str(j['seed']),OFF_TAPE=str(tape),RECOVER=str(log),MASK=str(mask))
        t,o,e=invoke([BIN/'recover.exe'],run.inputfile(c),env,timeout=200)
        assert t['exit']==0,(c,t,e[:300])
        assert list(map(int,o.split()))==j['order'] and list(map(int,e.split()))==j['stat'],(c,o[-80:],e[:300],j['stat'])
    f=view(log);n=len(f['chain'])
    assert np.all(np.diff(f['chain'])>=0) and np.all(f['used']<=f['remain']) and np.all(f['lag']<=f['used'])
    assert all(np.all(f[k]>=0) for k in ('left0','left1','right0','right1','mob0','mob1'))
    k=(f['remain']>0)&(f['pivot']>.10)&(f['pivot']<4.)
    q=dict(case=c,input=h,clock=sha(path),source=ex['source_sha'],exe=ex['exe_sha'],data=sha(log),mask=mask,rows=n,chains=int(np.sum(f['step']==0)),
              active=int(k.sum()),clipped=int((f['pivot']>=4).sum()),continued=int((f['used']>0).sum()),improves=int(f['completion'].sum()),records=int(f['record'].sum()),
              debt=float(f['pivot'][k].mean()),returned=float(f['future'][k].mean()),**t)
    dump(meta,q)
    return q
def measure0(indices,count):
    for i in indices:
        result=[]
        for p in clocks(i)[:count]:
            if memory()<1850:print('drain',memory());break
            q=runone(p,7 if i==0 else 31);result.append(q);print(q['case'],q['rows'],q['active'],q['clipped'],round(q['wall'],3),flush=True)
        if len(result)==16:
            write(HERE/'evidence'/('t52-dev'+str(i)+'.csv'),result)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--dev',default='0,1');a.add_argument('--count',type=int,default=16)
    q=a.parse_args()
    if q.make:make()
    measure0(map(int,q.dev.split(',')),q.count)
