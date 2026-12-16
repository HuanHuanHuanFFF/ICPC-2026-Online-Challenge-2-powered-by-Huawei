from live import *
def build_context():
    s=first(raw(),'void chained(double end){',(here/'context.hpp').read_text()+'\nvoid chained(double end){')
    s=first(s,'double orig=cur.value(),record=bestVal;', 'Tape::start();double orig=cur.value(),record=bestVal;')
    s=first(s,'Learn::sample(r.pivot,val);','Learn::sample(r.pivot,val);Tape::note(k);')
    s=first(s,'book.undo();if(Learn::count)','book.undo();Tape::finish(origin,keep,changed,orig,kbest,T,progress);if(Learn::count)')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Tape::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Tape::close();auto& res=feasible?best:cheap;')
    compiler(s,'context')
def sample(label,split,seconds,seed,period):
    loc=out/label;loc.mkdir(exist_ok=True)
    for p in sorted((old/'cases').glob('dev'+split+'-*.in')):
        dest=loc/(p.stem+'.bin');tmp=dest.with_suffix('.part')
        with p.open('rb') as f:
            assert not run([str(out/'context.exe'),str(seconds),str(seed),str(period),str(tmp)],int(seconds+6),f,dest.with_suffix('.log'))
        assert tmp.stat().st_size<15e6
        tmp.replace(dest)
def report(name):
    with (out/name).open() as f:rows=list(csv.DictReader(f))
    results=[]
    for label,pick in [('all',lambda x:True),('collect',lambda x:int(x['accepted'])==0),('accept',lambda x:int(x['accepted'])==1),('record',lambda x:float(x['lead'])>1.e-9),('stuck',lambda x:float(x['lead'])<=1.e-9)]:
        for arm in range(9):
            sub=[x for x in rows if int(x['arm'])==arm and pick(x)]
            if not sub:continue
            s=lambda key:np.array([float(x[key]) for x in sub])
            avg=lambda key:np.mean(s(key))
            info=dict(group=label,arm=arm,n=len(sub),meanD=avg('d'),width=avg('width'),hits=int((s('alt')>1e-8).sum()),wins=int((s('raise')>1e-8).sum()),over=s('alt').sum(),records=s('raise').sum(),ns=avg('ns'),throughput=1e9*s('alt').sum()/s('ns').sum(),recordrate=1e9*s('raise').sum()/s('ns').sum())
            print(label,arm,*(round(x,6) if isinstance(x,float) else x for x in list(info.values())[2:]))
            results.append(info)
    with (out/('summary-'+name)).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=results[0],lineterminator='\n');w.writeheader();w.writerows(results)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--folder',default='c20')
    p.add_argument('--split',default='0')
    p.add_argument('--seconds',type=float,default=1.5)
    p.add_argument('--seed',type=int,default=99018587)
    p.add_argument('--period',type=int,default=31)
    p.add_argument('--report')
    a=p.parse_args()
    if a.build:build_context()
    if not a.report:sample(a.folder,a.split,a.seconds,a.seed,a.period)
    else:report(a.report)
