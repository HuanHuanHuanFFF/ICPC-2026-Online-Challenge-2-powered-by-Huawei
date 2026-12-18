from live import *
from tail import integrate
def build():
    source=integrate(raw())
    intro='''#include <chrono>
using Watch=std::chrono::steady_clock;
long long captureTime=0;
double under=-1.,after=-1.;
'''
    # <chrono> also declares std::span on GCC 13. Keep the original global helper unambiguous.
    source=intro+source.replace('pick(span(', 'pick(::span(')
    source=first(source,'void save(){copy_n(best.a+1,n,h[r++%K]+1);}',r'''void save(){
    auto t=Watch::now();copy_n(best.a+1,n,h[r++%K]+1);
    captureTime+=std::chrono::duration_cast<std::chrono::nanoseconds>(Watch::now()-t).count();
}''')
    source=first(source,'int main(){read();','int main(int argc,char**argv){seed=strtoull(argv[1],nullptr,10);read();')
    source=first(source,'Stitch::finish();auto& res=feasible?best:cheap;',r'''
        int k=Stitch::r;
        if(feasible){
            assert(k>0&&equal(best.a+1,best.a+1+n,Stitch::h[(k-1)%32]+1));
        }else assert(k==0);
        Plan from=feasible?best:cheap;under=cpu();
        auto t=Watch::now();
        Stitch::finish();
        long long paid=std::chrono::duration_cast<std::chrono::nanoseconds>(Watch::now()-t).count();
        after=cpu();
        auto& res=feasible?best:cheap;
        fprintf(stderr,"TAIL %d %lld %lld %.9f %.9f %lld %lld %lld %lld %d %d %lld %d %d\n",k,captureTime,paid,under,after,chains,steps,scanned,from.c,from.g,from.e,res.c,res.g,res.e);
        for(int i=1;i<=n;i++)fprintf(stderr,"%d%c",from.a[i],i<n?' ':'\n');
    ''')
    compiler(source,'paid')
def collect(seed,only=None):
    loc=out/'paid';loc.mkdir(exist_ok=True)
    cases=sorted((old/'cases').glob('dev[0-3]-*.in'));random.Random(seed).shuffle(cases)
    exe=out/'paid.exe';e=hashlib.sha256(exe.read_bytes()).hexdigest()
    for p in cases:
        if only and p.stem not in only:continue
        name=p.stem;tag=name+'-'+str(seed)
        path=loc/(tag+'.json');log=loc/(tag+'.out')
        if path.exists():assert json.loads(path.read_text())['exe']==e;continue
        z,cbase=load(name)
        if not log.exists():
            with p.open('rb') as f:
                rc=run([str(exe),str(seed)],10,f,log)
            assert rc==0,log
        stats=json.loads(ledger.read_text().splitlines()[-1])
        assert stats['args']==[str(exe),str(seed)]
        records=log.read_text().splitlines()
        top=next(x for x in records if x.startswith('TAIL '))
        prior,result=[x for x in records if not x.startswith('TAIL ')]
        elements=top.split()
        assert elements[0]=='TAIL'
        names='saves capture_ns merge_ns before after chains steps scans c0 g0 e0 c1 g1 e1'.split()
        assert len(names)==len(elements)-1
        obs={k:float(v) for k,v in zip(names,elements[1:])}
        base=bench.inspect(z,prior);child=bench.inspect(z,result)
        if (base['cost']+cbase,round(base['quality']*1000),round(base['E']*1000))!=(obs['c0'],obs['g0'],obs['e0']):
            base,child=child,base
        for i,q in enumerate([base,child]):
            assert q['status']=='ok'
            q['cost']+=cbase;q['score']*=np.exp(-cbase/z.B)
            assert q['cost']==int(obs[f'c{i}']) and round(q['quality']*1000)==int(obs[f'g{i}']) and round(q['E']*1000)==int(obs[f'e{i}'])
            assert q['cost']<=z.B
        assert child['score']>=base['score']-1.e-8
        row=dict(case=name,seed=seed,exe=e,**obs,base=base['score'],final=child['score'],gain=child['score']-base['score'],wall=stats['wall'],cpu=stats['cpu'],peak=stats['peak'])
        path.write_text(json.dumps(row)+'\n')
def summarize():
    rows=[json.loads(r.read_text()) for r in sorted((out/'paid').glob('*.json'))]
    with (out/'paid.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],lineterminator='\n');w.writeheader();w.writerows(rows)
    v=lambda k:np.array([r[k] for r in rows])
    ar=v('gain')
    print('results',len(rows),int((ar>1.e-9).sum()),np.mean(ar),np.sum(ar),np.max(ar),'graphs',len(set(r['case'] for r in rows if r['gain']>1.e-9)))
    print('maxima',float(v('wall').max()),float(v('cpu').max()),float(v('after').max()),int(v('peak').max()))
    for k in ['saves','capture_ns','merge_ns','wall','cpu']:print(k,np.mean(v(k)),np.quantile(v(k),[.5,.95,1.]))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--run',action='store_true')
    p.add_argument('--only',nargs='+')
    a=p.parse_args()
    if a.build:build()
    if a.run:
        for seed in [4312097301,88977513659]:collect(seed,a.only)
    summarize()
