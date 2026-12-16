"""T03. Sparse decision rules. Train on full-graph groups and retain branch statistics."""
from lab import *
import fork_report as fr
import argparse
DIR=WORK/'pol'
DIR.mkdir(exist_ok=True)
def features(a,b):
    f,x,d,_=fr.design_all(a,b)
    output={'h':d['h']}
    for key in ['val','perturb','credit','credit2','fee','risk','split','swap','unit','site','samex','samey','dummy','det','loss','width','drift','area']:
        output[key]=d[key]
    for key in ['credit','credit2','loss','val','fee']:
        v=x[key]
        for c in [.1,.35,.75,1.5]:
            y=np.clip(v,-c,c);output[key+'@'+str(c)]=y[:,0]-y[:,1]
    for key in ['val','credit','perturb','fee']:
        for name,cond in [('first',f['k']==0),('root',f['k']<3),('early',f['f']<.4),('late',f['f']>.7),('close',f['remaining']<=4)]:
            output[key+'_'+name]=d[key]*cond
    output['bias']=np.ones(len(a))
    return output
def matrix(c,a,b,y):
    f,x,d,_=fr.design_all(a,b)
    v=fr.H(np.maximum(f['incumbent'][:,None,None,None],y+f['cur'][:,None,None,None]),f['temp'][:,None,None,None])
    z=np.diff(v,axis=1)[:,0,:,-1].mean(axis=1)
    cols=features(a,b)
    design=np.stack(list(cols.values()))
    assert np.isfinite(design).all() and np.isfinite(z).all()
    design=np.rint(np.clip(design,-8,8)*4096).astype('<i4')
    y=np.rint(np.clip(z,-4,4)*65536).astype('<i4')
    cases,counts=np.unique(c,return_counts=True)
    assert np.array_equal(c,np.repeat(cases,counts)) and max(counts)*len(c)<2**31 and max(counts)*4*65536<2**31
    return cases.tolist(),list(cols),design,y,np.r_[0,counts.cumsum()].astype('<i4')
def grid(labels,r):
    rng=np.random.default_rng(796656)
    scale=[-40,-32,-24,-16,-12,-8,-6,-4,-3,-2,-1,1,2,3,4,6,8,12,16,24,32,40]
    arr=np.zeros((r,6),dtype='<i4')
    arr[:,:3]=rng.integers(1,len(labels),size=(r,3));arr[:,3:]=rng.choice(scale,size=(r,3))
    arr[::4,5]=0;arr[1,3:]=0
    all1=np.array([[k,0,0,i,0,0] for k in range(1,len(labels)) for i in scale],dtype='<i4')
    s=min(r-2,len(all1));arr[2:2+s]=all1[:s]
    arr[0]=[1,0,0,5,0,0]
    return arr
def prepare(label,n,full,ds=None):
    t=time.perf_counter()
    c,keys,f,y,end=matrix(*(ds or fr.dataset()))
    g=grid(keys,n)
    p=DIR/(label+'.in')
    with p.open('wb') as file:
        for a in [np.array([len(y),len(keys),len(c),len(g),full],dtype='<i4'),f,y,end,g]:a.tofile(file)
    meta=dict(label=label,graphs=c,fields=keys,n=len(y),rules=n,full=full,input_sha=sha(p),prep=time.perf_counter()-t)
    dump(p.with_suffix('.json'),meta)
    return meta,keys,f,y,end,g
def trials(label,n,full=False,reps=1):
    t0=time.perf_counter()
    m,keys,f,y,end,g=prepare(label,n,full)
    p=DIR/(label+'.in')
    print('prep',m['prep'],m['n'],n,flush=True)
    groups=len(end)-1
    cmds={'gpu':[sys.executable,'-B',HERE/'score_gpu.py'],'cpu':[BIN/'policy.exe']}
    reports=[];data=None
    for kind,cmd in cmds.items():
        target=DIR/(label+'.'+kind)
        st,out,err=invoke(cmd+[p,target,str(reps)],p,timeout=180)
        if st['exit']:raise RuntimeError((st,err))
        raw=np.fromfile(target,'<i4');assert len(raw)==3*n*groups+full*n*len(y)
        if data is not None:assert np.array_equal(data,raw)
        data=raw
        times=list(map(float,out.split()));assert len(times)==reps
        reports.append(dict(case=label,kind=kind,pairs=len(y),groups=groups,rules=n,full=full,reps=reps,prep=m['prep'],kern1=times[0],kernavg=np.mean(times),input_sha=m['input_sha'],sha=sha(target),**st))
        print(kind,st,times,sha(target)[:16],flush=True)
    if full:
        actions=data[3*n*groups:].reshape(n,len(y))
        for i,a in enumerate(g):
            dec=32*f[0]+a[3:]@f[a[:3]]<0
            assert np.array_equal(actions[i],dec)
    write(HERE/'evidence'/(label+'.csv'),reports)
    return data[:3*n*groups].reshape(n,groups,3),g,m,keys,end
def inspect(a,g,m,names,end):
    score=a[:,:,0].astype(float)/65536/np.diff(end)
    def fmt(k):return ' '.join(names[c]+'*'+str(w) for c,w in zip(g[k,:3],g[k,3:]) if w)
    avg=score.mean(axis=1)
    top=np.argsort(-avg)[:10]
    for k in [0,1,*top]:print(int(k),fmt(k),round(avg[k]*1e4,3),int((score[k]>0).sum()),round(a[k,:,1].sum()/end[-1],4))
    results=[]
    for i in range(len(end)-1):
        k=(score.sum(axis=1)-score[:,i]).argmax()
        results.append(dict(case=m['graphs'][i],policy=k,text=fmt(k),prediction=score[k,i],rate=a[k,i,1]/np.diff(end)[i],base=score[0,i]))
    print('out of graph',np.mean([r['prediction'] for r in results])*1.e4)
    write(HERE/'evidence'/(m['label']+'-folds.csv'),results)
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true')
    arg.add_argument('--label',default='t03smoke');arg.add_argument('--rules',type=int,default=128);arg.add_argument('--full',action='store_true')
    arg.add_argument('--reps',type=int,default=1)
    opt=arg.parse_args()
    if opt.make:compile_cpp('policy',(HERE/'policy.cpp').read_text(),('policy',sha(HERE/'policy.cpp')),['-march=native','-O3','-std=gnu++23'])
    inspect(*trials(opt.label,opt.rules,opt.full,opt.reps))
