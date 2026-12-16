from live import *
def build_fork():
    st=raw();i=st.index('Repair r{};r.pivot=pick');j=st.index('book.undo();if(Learn::count)',i)
    body=st[i:j]+'book.undo();'
    body=first(body,'++chains;','if(fixed>=0)r.pivot=fixed;int initial=r.pivot;++chains;')
    body=first(body,'q.apply();++steps;','q.apply();if(!head)head=code(cur);++steps;')
    body=first(body,'if((steps&63)==0||scanned-stamp>=250000){now=cpu();stamp=scanned;if(now>=end)break;}','')
    hook=first((here/'drift.hpp').read_text(),'int pay=u[x]+v[y]+int(g*d[x][y]);','int pay=0;')
    hook+='\n'+first((here/'fork.hpp').read_text(),'FORK_BODY',body)
    st=first(st,'Repair r{};r.pivot=pick', 'Fork::explore(blockT,progress);Repair r{};r.pivot=pick')
    st=first(st,'book.undo();if(Learn::count)','book.undo();Fork::check(changed,kbest,keep);if(Learn::count)')
    st=first(st,'void chained(double end){',hook+'\nvoid chained(double end){')
    st=first(st,'double progress=(now-start)/(end-start);Flux::capture','double progress=(now-start)/(end-start);Drift::refresh(progress);Flux::capture')
    st=first(st,'int main(){read();','int main(int argc,char**argv){Fork::open(argc,argv);read();')
    st=first(st,'auto& res=feasible?best:cheap;', 'Fork::close();auto& res=feasible?best:cheap;')
    compiler(st,'fork')
def sample(split,seconds,seed,step,folder,only=None):
    outdir=out/folder;outdir.mkdir(exist_ok=True)
    for p in sorted((old/'cases').glob('dev'+split+'-*.in')):
        if only and p.stem not in only:continue
        temp=outdir/(p.stem+'.part')
        with p.open('rb') as f:
            assert not run([str(out/'fork.exe'),str(seconds),str(seed),'0',str(step),str(temp)],int(seconds+6),f,temp.with_suffix('.log'))
        temp.replace(temp.with_suffix('.csv'))
def summary(folder):
    import collections
    outdir=out/folder
    items=[]
    for p in sorted(outdir.glob('dev*.csv')):
        with open(p,newline='') as f:items0=list(csv.DictReader(f))
        assert len(items0)%5==0
        for a in range(1,5):
            base=items0[0::5];alt=items0[a::5]
            assert len(base)==len(alt)>0
            assert all(x['chain']==y['chain'] and int(y['arm'])==a for x,y in zip(base,alt))
            vals=lambda key,b:np.array([float(r[key]) for r in b])
            delta=lambda key:vals(key,alt)-vals(key,base)
            move=lambda key:np.array([x[key]!=y[key] for x,y in zip(base,alt)])
            d1=vals('fromRoot',alt);d0=vals('fromRoot',base)
            actual=vals('prob',alt)*d1-vals('prob',base)*d0
            rows=dict(case=p.stem,arm=a,n=len(alt),pivot=move('pivot').sum(),head=move('head').sum(),changed=move('last').sum(),above=(d1>d0+1e-9).sum(),below=(d1<d0-1e-9).sum(),positive0=np.maximum(0.,d0).sum(),positive1=np.maximum(0.,d1).sum(),probDiff=delta('prob').sum(),expected=actual.sum(),recordDiff=delta('vsBest').sum(),work=delta('scans').sum(),base=vals('scans',base).sum())
            items.append(rows)
    with (out/(folder+'-summary.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=items[0],lineterminator='\n');w.writeheader();w.writerows(items)
    for a in range(1,5):
        each=[r for r in items if r['arm']==a]
        n=sum(r['n'] for r in each)
        print('arm',a,len(each),n,{k:round(sum(float(r[k]) for r in each),5) for k in list(each[0])[3:]})
        for key in ['expected','recordDiff','probDiff']:
            print(key,'mean chain graph',round(float(np.mean([r[key]/r['n'] for r in each])),8),'graphs+',sum(r[key]>0 for r in each))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--folder',default='c10')
    p.add_argument('--split',default='0')
    p.add_argument('--seconds',type=float,default=1.6)
    p.add_argument('--seed',type=int,default=521743606)
    p.add_argument('--interval',type=int,default=37)
    p.add_argument('--only',nargs='+')
    p.add_argument('--summary',action='store_true')
    a=p.parse_args()
    if a.build:build_fork()
    if not a.summary:sample(a.split,a.seconds,a.seed,a.interval,a.folder,a.only)
    summary(a.folder)
