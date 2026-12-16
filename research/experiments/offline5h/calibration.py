"""Binwise position and adjacency estimates. The model uses only the original instance."""
from trial import *
CAL=WORK/'calendar'
def compile_calendar():
    s=build.original('A299').read_text().split('int main(){')[0]+'\n'+(HERE/'calendar_driver.cpp').read_text()
    s=one(s,'}}combine();}}','}}}}')
    p=build.SRC/'calendar.cpp';p.write_bytes(s.encode())
    build.compile_solver('calendar',p,build.PARENTS['A299'])
def readprob(case):
    CAL.mkdir(parents=True,exist_ok=True)
    z,h=readcase(case)
    f=CAL/(case+'.dat');meta=f.with_suffix('.json')
    exe=BIN/'calendar.exe'
    if not meta.exists():
        with inputfile(case).open('rb') as inp:
            p=subprocess.run([str(exe),str(f)],stdin=inp,capture_output=True,timeout=10,creationflags=PRIO)
        assert p.returncode==0,(p.returncode,p.stderr[:1000])
        dump(meta,dict(input_sha=h,exe_sha=sha(exe),data_sha=sha(f),seconds=float(p.stderr)))
    identity=json.loads(meta.read_text())
    assert identity['input_sha']==h and identity['data_sha']==sha(f) and identity['exe_sha']==sha(exe)
    n=z.n;d=n*n
    with f.open('rb') as b:
        scale=np.fromfile(b,'<f8',1)[0]
        prob=np.fromfile(b,'<f8',d).reshape(n,n)
        W=np.fromfile(b,'<i4',d).reshape(n,n)/scale
        mask=np.fromfile(b,'u1',d).reshape(n,n).astype(bool)
        start=np.fromfile(b,'<i4',n)
        assert not b.read(1)
    assert np.isfinite(prob).all() and np.allclose(prob.sum(axis=1),1.) and prob.min()>=0
    return z,scale,prob,W,mask,start
def coarse(P,g):
    n=len(P);bounds=np.arange(0,n,g)
    mass=np.add.reduceat(P,bounds,axis=1);pos=np.arange(1,n+1)
    loc=np.add.reduceat(P*pos,bounds,axis=1)/np.maximum(1.e-100,mass)
    count=np.diff(np.r_[bounds,n])
    return mass,loc,count
def balance(x,count,steps):
    z=x.copy()
    for i in range(steps):
        z*=count/np.maximum(z.sum(axis=0),1.e-100)
        z/=np.maximum(z.sum(axis=1),1.e-100)[:,None]
    return z
def coupled(prior,W,mask,count,temp=.19,lam=1.,iterations=20,identity=.01):
    # Alternating KL projections. Matrix slices A_b=diag(U_b) K diag(V_b).
    K=np.exp(np.clip(W/temp,-32.,25.))*mask
    np.fill_diagonal(K,identity)
    P=np.maximum(prior,1.e-20);P/=P.sum(1)[:,None]
    U=P**.5;V=U.copy()
    alpha=1./(1+lam)
    for i in range(iterations):
        r=U*(K@V)
        t=r**alpha*P**(1-alpha)
        U*=t/np.maximum(r,1.e-200);P=t
        c=V*(K.T@U)
        t=c**alpha*P**(1-alpha)
        V*=t/np.maximum(c,1.e-200);P=t
        P=balance(P,count,1)
    residual=np.abs(U*(K@V)-P).sum()/len(P)+np.abs(V*(K.T@U)-P).sum()/len(P)
    assert np.all(np.isfinite(P)) and np.isfinite(residual)
    return P,residual
def predict(case):
    z,scale,P,W,mask,order=readprob(case)
    x=np.arange(1,z.n+1)
    starts=np.argsort(order)+1
    pred={'greedy':starts,'calendar':P@x,'capacity':balance(P,np.ones(z.n),24)@x}
    prior,loc,cnt=coarse(P,16)
    for key,t,lam,steps in [('weak',.23,3.,16),('core',.18,1.,20),('tight',.15,.5,25),('flat',.22,.3,16)]:
        p,err=coupled(prior,W,mask,cnt,t,lam,steps)
        pred[key]=(p*loc).sum(axis=1)
    return pred
def evaluate(ncases,save=None):
    by={(r['case'],r['version'],r['seed']):r for r in load('ref')}
    out=[]
    for case,*_ in list(spec('dev'))[:ncases]:
        pred=predict(case)
        a=by[case,'AL262',SEED[0]];arr=records(a)
        pred['warm']=np.argsort(arr['a'][arr['t'].searchsorted(.44,side='right')-1])+1
        pred['5s']=np.argsort(a['order'])+1
        target=np.array([np.argsort(by[case,v,SEED[7]]['order'])+1 for v in BASE])
        pred['5mean']=np.mean([np.argsort(by[case,'AL262',SEED[i]]['order'])+1 for i in [0,1,3,4,5]],axis=0)
        n=len(target[0])
        for name,t in pred.items():
            a=target.mean(axis=0)
            idx=np.argsort(t)
            dist=np.diff(target[:,idx],axis=1)
            out.append(dict(case=case,name=name,mae=np.mean(abs(t-target)),rmse=np.sqrt(np.mean((t-target)**2)),
                     center_rmse=np.sqrt(np.mean((t-a)**2)),smooth=np.mean(np.abs(dist)),
                     near=np.mean(np.abs(np.diff(t[np.argsort(target)],axis=1))),
                     bias=float(np.mean(t)-(n+1)/2)))
    for name in sorted(set(r['name'] for r in out)):
        rows=[r for r in out if r['name']==name]
        print(name,len(rows),*(k+' %.4f'%np.mean([r[k] for r in rows]) for k in ['mae','rmse','center_rmse','smooth','near']),flush=True)
    if save:table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--count',type=int,default=32)
    p.add_argument('--save',type=Path);a=p.parse_args()
    if a.make:compile_calendar()
    evaluate(a.count,a.save)
