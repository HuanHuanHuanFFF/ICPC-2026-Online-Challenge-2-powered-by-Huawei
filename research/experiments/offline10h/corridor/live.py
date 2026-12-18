"""Single-process, interleaved AL262 variants on old dev only. Local experiments."""
from mkprobe import *
import random
import csv
import numpy as np
sys.path.insert(0,str(here.parents[1]/'dot-r01/persistent'))
import bench
def gen(label='c4',hook=None):
    s=raw()
    if hook is None:hook=(here/'live.hpp').read_text()
    s=first(s,'void chained(double end){',(here/'ribbon.hpp').read_text()+'\n'+hook+'\nvoid chained(double end){')
    s=first(s,'book.undo();if(Learn::count)','book.undo();Live::refine(changed,origin,keep,kbest,progress,lo,hi);if(Learn::count)')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Live::init(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Live::report();auto& res=feasible?best:cheap;')
    compiler(s,'live-'+label)
def load(case):
    p=out/'AL262-roots'/(case+'.bin')
    with p.open('rb') as f:
        def pull(k,d='<i4'):return np.fromfile(f,d,k).astype(np.int64)
        n,q=map(int,pull(2));B,C=map(int,pull(2,'<i8'))
        o=pull(n);h=pull(n);win=pull(2*n).reshape(n,2)-1
        s,e=pull(2*n*n).reshape(n,n,2).transpose(2,0,1)
        edges=pull(2*pull(1)[0]).reshape(-1,2)-1
    # Fold the fixed cost into C. Dot score uses an arbitrary L and p_out contribution.
    z=bench.Instance(n,0,B,q,o,h,np.zeros(n,dtype=np.int64),s,e,edges,win)
    return z,C
def judge(path,z,C):
    data=path.read_text().splitlines()
    stats=next(row.split()[1:] for row in data if row.startswith('LIVE '))
    fields='chains steps scanned internal value calls good rec nodes active over adopted h own saved'.split()
    assert len(stats)==len(fields)
    x={k:float(v) for k,v in zip(fields,stats)}
    order=list(map(int,next(row for row in data if not row.startswith('LIVE ')).split()))
    b=bench.score(z,[v-1 for v in order])
    assert b['status']=='ok',b
    b['score']*=np.exp(-C/z.B)
    b['cost']+=C
    if b['cost']>z.B:
        b['status']='budget';b['score']=0.
    else:
        assert abs(b['score']-100*np.exp(x['value'])/(z.Q+100000*(z.n-1)))<1.e-8
    return dict(**x,score=b['score'],cost=b['cost'],status=b['status'])
def trial(label,folder,seconds,split,seed,arms,cap=250,only=None):
    loc=out/folder;loc.mkdir(exist_ok=True)
    cases=sorted((old/'cases').glob('dev'+split+'-*.in'))
    if only:cases=[p for p in cases if p.stem in only]
    rng=random.Random(seed+189917)
    rng.shuffle(cases)
    exe=out/('live-'+label+'.exe')
    eh=hashlib.sha256(exe.read_bytes()).hexdigest()
    for p in cases:
        a=arms.copy();rng.shuffle(a);case=p.stem
        z,C=load(case)
        ih=hashlib.sha256(p.read_bytes()).hexdigest()
        for arm in a:
            log=loc/(case+f'-{seed}-{arm}.log');res=log.with_suffix('.json')
            args=[str(exe),str(seconds),str(seed),str(arm),str(cap)]
            if res.exists():
                row=json.loads(res.read_text());assert row['exe']==eh and row['seconds']==seconds and row['cap']==cap and ih==row['input']
                continue
            with p.open('rb') as f:
                code=run(args,int(seconds+5),f,log)
            last=json.loads(ledger.read_text().splitlines()[-1]);assert last['args']==args
            sample=dict(case=case,arm=arm,seconds=seconds,seed=seed,cap=cap,exe=eh,input=ih,start=last['start'],wall=last['wall'],cpu=last['cpu'],peak=last['peak'])
            if code:
                sample.update(status='error',score=0.)
            else:
                sample.update(**judge(log,z,C))
            res.write_text(json.dumps(sample,sort_keys=True)+'\n')
            if code:raise RuntimeError(log)
def summarize(folder):
    rows=[json.loads(p.read_text()) for p in sorted((out/folder).glob('*.json'))]
    assert rows
    with (out/(folder+'-scores.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
    arms=sorted(set(r['arm'] for r in rows))
    def subs(arm):return [r for r in rows if r['arm']==arm]
    def vals(arm,key):return np.array([r[key] for r in subs(arm)])
    print('rows',len(rows),'failed',sum(r['status']!='ok' for r in rows))
    assert all([(r['case'],r['seed']) for r in subs(a)]==[(r['case'],r['seed']) for r in subs(arms[0])] for a in arms)
    print('arm score wall cpu peak chains steps calls over rec own saved')
    for a in arms:
        print(a,*(round(float(np.mean(vals(a,k))),6) for k in ['score','wall','cpu','peak','chains','steps','calls','over','rec','own','saved']))
        for b in arms:
            if a<=b:continue
            d=vals(a,'score')-vals(b,'score')
            print(f'{a}-{b}',round(float(d.mean()),6),round(float(np.median(d)),6),int((d>1e-8).sum()),int((d< -1e-8).sum()),round(float(d.min()),5),round(float(d.max()),5))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--summarize',action='store_true')
    p.add_argument('--label',default='c4')
    p.add_argument('--folder',default='')
    p.add_argument('--split',default='0')
    p.add_argument('--seconds',type=float,default=1.15)
    p.add_argument('--seed',type=int,default=73406522)
    p.add_argument('--arms',nargs='+',type=int,default=[0,1,2,3])
    p.add_argument('--cap',default=250,type=int)
    p.add_argument('--only',nargs='+')
    args=p.parse_args()
    if args.build:gen(args.label)
    if args.folder:
        if not args.summarize:trial(args.label,args.folder,args.seconds,args.split,args.seed,args.arms,args.cap,args.only)
        summarize(args.folder)
