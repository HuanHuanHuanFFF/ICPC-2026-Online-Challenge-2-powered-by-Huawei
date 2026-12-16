from counter import *
FEATURES='c0 c1 c2 raw_future one two m0 m1 m2 total spread paid clean both4 both8 either4 term n4 n8 ne4 rot swap ns'.split()
def program():
    base=parent()
    base=one(base,'struct Repair {',(HERE/'ahead.hpp').read_text()+'\nstruct Repair {')
    for terms,indices in [('a,b,b,d,x,y,z','a,b,b,d'),('i-1,i,j-1,j,x,y,z,t','i-1,i,j-1,j')]:
        key='if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add('+terms+');'
        new='if(Ahead::live){double u=h-(paid>=0?Ledger::toll[paid]*edgeScale:0.);Ahead::offer(pivot,'+indices+',paid,h+beta*clamp(weak,-250000,0),u,u+add('+terms+'));return;}\n'+key
        base=one(base,key,new)
    base=one(base,'const int* limit=spanCap[pick','const int* limit=Ahead::live?spanCap[5]:spanCap[pick')
    base=one(base,'if(pick(100)<swapprob){','if(Ahead::live||pick(100)<swapprob){')
    base=one(base,'if(arcMode==2||','if(!Ahead::live&&(arcMode==2||')
    base=one(base,'pick(100)>=arcExact)){filtered','pick(100)>=arcExact))){filtered')
    s=(HERE/'fork.cpp').read_text()
    s=one(s,'initW();auto& a=','initW();Ahead::prepare();auto& a=')
    s=one(s,'finish,change;','finish,change;double info[Ahead::K];')
    s=one(s,'==21*sizeof(double)','==(21+Ahead::K)*sizeof(double)')
    s=one(s,'t.other=double(q.b!=q.c);t.tail=val;',r'''t.other=double(q.b!=q.c);t.tail=val;
   Ahead::begin();Ledger::now=1;
   r.prepare(wait,true,1);r.beta=1.;r.temp=0.;r.coeff=cur.g*invB;
   r.scan();Ahead::end(t.info);break;'''.replace('r.prepare(wait,true,1);r.beta=1.;','r.beta=1.;r.prepare(wait,true,1);'))
    # Evaluate once for each distinct first action. Advance the parent seed stream by three pairs.
    s=one(s,'Line results[3][2];','Line results[1][2];')
    s=one(s,'for(int i=0;i<3;i++){\n    uint64_t key','for(int i=0;i<1;i++){\n    uint64_t key')
    s=one(s,'fwrite(results,sizeof(Line),6,stdout);','fwrite(results,sizeof(Line),2,stdout);for(int x=0;x<4;x++)rng();')
    return '#ifdef _WIN32\n#include <fcntl.h>\n#include <io.h>\n#endif\n'+base[:base.index('int main(){')]+header()+'\n'+s
def probe():
    exe,meta=compile_program('ahead',program())
    dt=np.dtype([('stage','<i4'),('rep','<i4'),('a','<f8',(2,len(COLUMNS)+len(FEATURES)))])
    data=[];cpu0=0.
    folder=WORK/'ahead';folder.mkdir(exist_ok=True)
    for ix,r in enumerate(readcsv(HERE/'fork.csv')):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        c=r['case'];raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a[:2])+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=8.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu
        lines=np.frombuffer(x,dtype=dt)
        old=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)
        assert np.array_equal(lines['stage'],old['stage']) and np.array_equal(lines['rep'],old['rep'])
        assert np.array_equal(lines['a'][:,:,:17],old['a'][:,0,:,:17]),c
        table=folder/(c+'.npy')
        np.save(table,lines['a'][:,:,21:])
        data.append(dict(case=c,cpu=cpu,peak=rss,lines=len(lines),source=meta['source'],sha=sha(table)))
        if ix%16==15:print(ix+1,cpu0,flush=True)
    writecsv(HERE/'ahead.csv',data);print('child CPU',cpu0)
def pairs():
    names=[];original=[];f=[];stage=[]
    for r in readcsv(HERE/'ahead.csv'):
        c=r['case'];p=WORK/'ahead'/(c+'.npy');assert sha(p)==r['sha']
        ex=np.load(p);raw=np.fromfile(WORK/'fork'/(c+'.bin'),dtype=DT)
        samples=raw['a'].mean(axis=1)
        names.extend([c]*len(ex));stage.append(raw['stage']);original.append(samples);f.append(ex)
    return np.array(names),np.concatenate(stage),np.concatenate(original),np.concatenate(f)
def analyze():
    names,stage,old,extra=pairs()
    cols=COLUMNS+FEATURES
    assert len(set(cols))==len(cols)
    x=np.concatenate((old,extra),axis=2);x=x[:,0,:]-x[:,1,:]
    dif={c:x[:,i] for i,c in enumerate(cols)}
    v=dif['raw'];y=dif['peak'];h=dif['h']
    base=['h','raw','debt','weak2','fee','other','tip']
    models={'base':base,'raw':base+['c0'],'fee':base+['c1'],'two':base+['c2'],'all':base+FEATURES,
            'raw_future':base+['raw_future'],'credits':base+['two','m2'],'slope':['raw','c0','c1','c2','m2','h'],
            'sparse':base+['both4','both8','either4','term','n4','n8','ne4'],'sketch':base+['c0','c2','m2','total','paid','clean']}
    out=[];coef=[]
    for phase in [0,1,2]:
        for fold in [0,1]:
            fit=np.array([int(s[3])//2==fold for s in names])
            sel=(stage==phase) if phase<2 else np.ones(len(stage),bool)
            test=sel&~fit;train=sel&fit
            pred={'h':h,'oracle':y}
            for f in ['c0','c1','c2','clean','both4','both8','either4','term','m2']:pred['rule_'+f]=v+dif[f]
            for model,labels in models.items():
                z=np.column_stack([dif[c] for c in labels])
                q=z[train].T@z[train];b=np.linalg.solve(q+np.diag(.02*np.diag(q)+.0001),z[train].T@y[train])
                pred[model]=z@b
                for c,k in zip(labels,b):coef.append(dict(phase=phase,train=fold,model=model,name=c,coef=k))
            for c in sorted(set(names[test])):
                a=test&(names==c)
                r=dict(case=c,phase=phase,train=fold,rows=int(a.sum()))
                for tag,w in pred.items():
                    pick=w[a]<0
                    r[tag]=np.where(pick,-y[a],0.).mean()
                    r[tag+'_rate']=pick.mean()
                out.append(r)
    writecsv(HERE/'ahead-folds.csv',out);writecsv(HERE/'ahead-coef.csv',coef)
    for tag in pred:
        print(tag,end=' ')
        for phase in [0,1,2]:
            rows=[r for r in out if r['phase']==phase]
            print(round(statistics.mean(r[tag] for r in rows),5),end=' ')
        print('rate',round(statistics.mean(r[tag+'_rate'] for r in rows),4),'wins',sum(r[tag]>0 for r in rows))
    print('CPU',time.process_time())
if __name__=='__main__':
    if len(sys.argv)==1:probe()
    analyze()
