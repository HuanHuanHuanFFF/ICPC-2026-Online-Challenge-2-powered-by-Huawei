"""T57 offline early stopping. The trajectory after a change of state is not modeled."""
from recover import *
D57=WORK/'earlier';D57.mkdir(exist_ok=True)
FIELDS0='base constant temp wait best site logstep phase inverse credit'.split()
UNIT=16384
def rows(c):
    f=view(DEST/(c+'.raw'));st=np.where(f['step']==0)[0]
    end=np.r_[st[1:],len(f['step'])];L=end-st
    assert st[0]==0 and (L==f['used'][st]+1).all() and L.max()<=64
    loss=f['loss'].astype(float);credit=np.maximum(0.,f['pivot'].astype(float));n=len(credit)
    X=np.column_stack([credit-loss,np.ones(n),f['temp'],f['pending'],np.maximum(f['peak']-loss,0.),
                      f['site'],np.log1p(f['step']),f['progress'],1./(f['remain']+1),credit])
    assert np.max(np.abs(X))<800
    x=np.zeros((n,13),np.int32);x[:,:10]=np.rint(X*4096)
    best=np.full(len(st),-1.e9);record=np.zeros(len(st))
    for k in range(L.max()):
        a=np.flatnonzero(L>k);i=st[a]+k
        best[a]=np.maximum(best[a],-loss[i]);record[a]=np.maximum(record[a],-f['gap'][i])
        accept=np.exp(np.minimum(0.,best[a]/f['temp'][i]));accept[np.abs(best[a])<1.e-11]=0.
        x[i,10:]=np.rint(UNIT*np.stack([np.maximum(best[a],0.),record[a],accept],axis=1))
    assert np.all(x[:,10:]>=0)
    assert np.max(x[end-1,10:].sum(axis=0))<2**31 and len(st)*UNIT<2**31 and n*179<2**31
    return x,st
def rules(n):
    # Dimensions use sixteenth units. First cell keeps all samples.
    rng=np.random.default_rng(190835006)
    z=np.zeros((n,10),np.int32);z[:,0]=16
    z[0,1]=12000
    for j,a in enumerate([[-12,-9,-6,-4,-2,0,2,4,5,8,12],[0,8,16,24,32,37,48,64,96],[0,4,8,12,16,20,24,32],
                    [-16,-8,-4,0,0,0],[0,0,3,6,10,16],[-5,-3,-2,-1,0,0,0,1,3],[-8,-4,0,0,0,4,8],
                    [-16,-8,-4,0,0,0,4,8],[-4,-2,0,0,0,1,2]],1):
        z[1:,j]=rng.choice(a,size=n-1)
    z[::7,4:]=0;z[::13,5:]=0;z[::5,6:]=0
    z[1:12,1]=[5,0,-3,-6,-9,-12,2,4,-2,-4,8]
    z[1:12,2:]=[37,16,0,0,0,0,0,0]
    assert np.abs(z[1:]).max()<=96
    return z
def prepare(name,split,w,full,limit=16):
    f=D57/(name+'.bin')
    data=[];part=[0];ptr=[];count=0
    for c in sorted(dev(split))[:limit]:
        x,i=rows(c);data.append(x);ptr.append(i+count);part.append(part[-1]+len(i));count+=len(x)
    end=np.r_[np.concatenate(ptr),count].astype('i4')
    assert (np.diff(end)>0).all()
    with f.open('wb') as fp:
        np.array([count,part[-1],len(data),len(w),int(full)],'i4').tofile(fp)
        for x in data:x.tofile(fp)
        w.tofile(fp);end.tofile(fp);np.array(part,'i4').tofile(fp)
    return f,np.array([len(x) for x in data]),np.diff(part)
def compute(name,split,w,full,compare=True,limit=16):
    start=time.perf_counter()
    p,steps,chains=prepare(name,split,w,full,limit)
    digest=sha(p);t0=time.perf_counter()-start
    assert memory()>=1750
    result=[];prev=None
    for dev0 in (['cpu','gpu'] if compare else ['gpu']):
        q=D57/(name+'-'+dev0+'.bin')
        args=[BIN/'earlier.exe'] if dev0=='cpu' else [sys.executable,'-B',HERE/'earlier_gpu.py']
        t,o,e=invoke([*args,p,q],p,timeout=240)
        assert t['exit']==0,(t,e)
        h=sha(q)
        if prev:assert h==prev
        prev=h;obs=np.fromfile(q,'i4',count=len(w)*limit*7).reshape(len(w),limit,7)
        assert q.stat().st_size==4*len(w)*(limit*7+full*chains.sum())
        assert (obs>=0).all() and np.all(obs[:,:,1]<steps) and np.all(obs[0,:,1]==0)
        r=dict(label=name,engine=dev0,n=int(steps.sum()),chains=int(chains.sum()),rules=len(w),full=int(full),setup=t0,kernel=float(o),input=digest,out=h,**t)
        print(dev0,name,len(w),steps.sum(),round(t0,3),round(t['wall'],4),float(o),h,flush=True)
        result.append(r)
    write(HERE/'evidence'/(name+'-speed.csv'),result)
    np.savez_compressed(D57/(name+'.npz'),steps=steps,chains=chains,obs=obs,w=w)
    return obs,steps,chains
def analyze(f,split):
    d=np.load(D57/(f+'.npz'));x=d['obs'].astype(float);w=d['w']
    n=d['steps'];m=d['chains']
    r=np.divide(x,x[0],out=np.ones_like(x),where=x[0]>0)
    save=x[:,:,1]/(n+3*m)
    cost=(1.-save)
    a0=r[:,:,2];r0=r[:,:,3];acc=r[:,:,4];win=r[:,:,5]
    # Normalize all utility rates by each graph. Descriptive metrics only.
    task=(a0*.40+acc*.40+win*.20)/cost
    record_rate=np.mean(r0,axis=1)
    obj=np.mean(task,axis=1)-.22*np.std(task,axis=1)-np.maximum(.94-record_rate,0.)
    return w,dict(fit=obj,saved=np.mean(x[:,:,1]/n,axis=1),work=save.mean(axis=1),gain=a0.mean(axis=1),record=record_rate,accept=acc.mean(axis=1),hit=win.mean(axis=1),
         rat_gain=(a0/cost).mean(axis=1),rat_win=(win/cost).mean(axis=1),rat_accept=(acc/cost).mean(axis=1),best_gain=np.max(a0/cost,axis=1),worst_gain=np.min(a0/cost,axis=1),
         wins=np.sum(a0/cost>1.,axis=1))
def pick(name):
    w,z=analyze(name,0);ids=list(range(12))
    for eligible in [np.all(w[:,4:]==0,axis=1),np.all(w[:,5:]==0,axis=1),np.ones(len(w),bool)]:
        for key in ['fit','rat_gain','rat_accept']:
            ids.append(int(np.argmax(np.where(eligible&(z['record']>.92),z[key],-100.))))
    ids=list(dict.fromkeys(ids));assert ids[:12]==list(range(12))
    rows=[dict(id=i,**dict(zip(FIELDS0,w[i])),**{k:v[i] for k,v in z.items()}) for i in ids]
    write(HERE/'evidence/t57-fit.csv',rows)
    for x in rows:print(x['id'],*[x[k] for k in FIELDS0[1:]],*[round(x[k],3) for k in ['fit','saved','gain','record','accept','rat_gain']])
    return w[ids]
def validate():
    ref=read(HERE/'evidence/t57-fit.csv')
    z=np.array([[int(r[k]) for k in FIELDS0] for r in ref],'i4')
    compute('t57verify',1,z,True)
    w,b=analyze('t57verify',1);assert np.array_equal(w,z)
    rows=[dict(id=int(x['id']),**dict(zip(FIELDS0,w[i])),**{k:v[i] for k,v in b.items()}) for i,x in enumerate(ref)]
    write(HERE/'evidence/t57-transfer.csv',rows)
    for x in rows:print(x['id'],*[round(x[k],4) for k in ['fit','saved','gain','record','accept','rat_gain']])
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','small','large','val','fit']:a.add_argument('--'+k,action='store_true')
    p=a.parse_args()
    if p.make:
        body=(HERE/'earlier.cpp').read_text();compile_cpp('earlier',body,('T57',build.sha(body.encode())),['-O3','-std=gnu++23','-march=native'])
    if p.small:compute('t57small',0,rules(128),True,True,4)
    if p.large:compute('t57large',0,rules(12288),False)
    if p.large or p.fit:pick('t57large')
    if p.val:validate()
