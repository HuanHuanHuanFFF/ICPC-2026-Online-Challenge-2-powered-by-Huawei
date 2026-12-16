from network import *
from edge_entropy import header
COLUMNS='h raw debt stat dyn frozen rare excess stagegap leftroom rightroom travel weak2 angle fee tip other peak tail finish change'.split()
INDEX={j:i for i,j in enumerate(COLUMNS)}
DT=np.dtype([('stage','<i4'),('rep','<i4'),('a','<f8',(3,2,len(COLUMNS)))])
def run():
    root=WORK/'fork';root.mkdir(exist_ok=True)
    base=parent()
    code='#ifdef _WIN32\n#include <fcntl.h>\n#include <io.h>\n#endif\n'+base[:base.index('int main(){')]+header()+'\n'+(HERE/'fork.cpp').read_text()
    exe,meta=compile_program('fork',code)
    usage=[];cpu0=0
    for ix,c in enumerate(sorted(set(r['case'] for r in readcsv(PUBLIC/'effects.csv')))):
        if (WORK/'stop.flag').exists() or memory()<2100:raise SystemExit('resource stop')
        raw,a=states(c)
        blob=raw+b'\n'+('\n'.join(' '.join(map(str,s)) for s in a[:2])+'\n').encode()
        p=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
        try:x,err=p.communicate(blob,timeout=8.)
        except subprocess.TimeoutExpired:
            p.kill();p.communicate();raise
        assert not p.returncode and not err,(c,p.returncode,err)
        cpu,rss=telemetry(p);cpu0+=cpu
        f=root/(c+'.bin')
        f.write_bytes(x)
        lines=np.frombuffer(x,dtype=DT)
        fields=lines['a']
        assert len(lines)<=512 and np.isfinite(fields).all()
        assert (fields[:,:,0,0]>=fields[:,:,1,0]).all()
        assert (np.ptp(fields[:,:,:,:17],axis=1)<1.e-12).all()
        assert (fields[:,:,:,INDEX['peak']]>=fields[:,:,:,INDEX['raw']]).all()
        usage.append(dict(case=c,used=len(lines),skipped=512-len(lines),cpu=cpu,peak=rss,sha=sha(f),source=meta['source']))
        if ix%16==15:print(ix+1,'graphs',cpu0,sum(q['used'] for q in usage),flush=True)
    writecsv(HERE/'fork.csv',usage)
def assess():
    batch=[]
    for r in readcsv(HERE/'fork.csv'):
        p=WORK/'fork'/(r['case']+'.bin')
        assert sha(p)==r['sha']
        raw=np.fromfile(p,dtype=DT)
        fields=raw['a'].mean(axis=1);diff=fields[:,0,:]-fields[:,1,:]
        name=np.full(len(diff),r['case'])
        batch.append((name,raw['stage'],diff))
    names,stage,X=map(np.concatenate,zip(*batch))
    assert len(set(names))==64
    samples=[np.array([n[3] in '01' for n in names]),np.array([n[3] in '23' for n in names])]
    out=[];weights=[]
    for phase in [0,1,2]:
        mask=(stage==phase) if phase<2 else np.ones(len(stage),bool)
        for fold in [0,1]:
            tr,te=samples[fold]&mask,samples[1-fold]&mask
            y=X[:,INDEX['peak']]
            base=['h','raw','debt','weak2','fee','other','tip']
            models={'base':base,'level':base+['stat'],'both':base+['stat','dyn'],'rarity':base+['rare'],'all':COLUMNS[:17]}
            predict={'h':X[:,0],'oracle':y,'u':X[:,0]-X[:,4],'inv':X[:,0]+X[:,4],'a':X[:,0]-X[:,3],'au':X[:,0]-X[:,3]-X[:,4]}
            for label,cols in models.items():
                x=X[:,[INDEX[c] for c in cols]]
                z=x[tr];q=z.T@z
                b=np.linalg.solve(q+np.diag(.02*np.diag(q)+.0001),z.T@y[tr])
                predict[label]=x@b
                for key,v in zip(cols,b):weights.append(dict(phase=phase,train=fold,model=label,name=key,weight=v))
            for c in sorted(set(names[te])):
                idx=np.flatnonzero((names==c)&te)
                row=dict(phase=phase,train=fold,case=c,rows=len(idx),positive=(y[idx]>1.e-12).mean(),negative=(y[idx]<-1.e-12).mean())
                for k,z in predict.items():
                    choose=z[idx]<0
                    diff=np.where(choose,-y[idx],0.)
                    row[k]=diff.mean();row[k+'_swaps']=choose.mean()
                    row[k+'_rmse']=np.sqrt(((y[idx]-z[idx])**2).mean())
                out.append(row)
        got=[r for r in out if r['phase']==phase]
        print('phase',phase,'rows',sum(r['rows'] for r in got))
        for k in predict:
            print(k,*(round(statistics.mean(r[a] for r in got),6) for a in [k,k+'_swaps',k+'_rmse']),sum(r[k]>0 for r in got))
        if phase==2:
            print([(q['name'],round(q['weight'],4)) for q in weights if q['phase']==phase and q['model']=='all'])
    writecsv(HERE/'outcomes.csv',out);writecsv(HERE/'slopes.csv',weights)
if __name__=='__main__':
    if len(sys.argv)<2:run()
    assess();print('harness',time.process_time())
