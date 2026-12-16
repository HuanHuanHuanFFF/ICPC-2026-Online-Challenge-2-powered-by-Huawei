"""Rank estimation from public input fields and calendar contact moments."""
from calibration import *
CACHE=WORK/'moments'
def similarity(z,p,w,allowed,t,gamma,kappa,mat,loc):
    n=len(p)
    C=np.where(allowed,np.exp(np.clip(w/t+gamma*np.log(np.maximum(n*mat,1.e-12)),-30.,30.)),0.)
    # One dummy row/column for each end. Their ranks are known by definition.
    dummy0=np.maximum(1.e-8,p[:,0]*n)**gamma;dummy1=np.maximum(1.e-8,p[:,-1]*n)**gamma
    row=np.ones(n);col=np.ones(n);u=v=1.
    for _ in range(18):
        r=C@col+dummy1*v
        c=C.T@row+dummy0*u
        u=math.sqrt(u/max(1.e-20,dummy0@col));v=math.sqrt(v/max(1.e-20,dummy1@row))
        row=np.sqrt(row/np.maximum(r,1.e-20))
        col=np.sqrt(col/np.maximum(c,1.e-20))
    T=C*row[:,None]*col
    mu=p@np.arange(1,n+1)
    b0=dummy0*col*u;b1=dummy1*row*v
    mout=T.sum(1)+b1;minc=T.sum(0)+b0
    q1=((T*loc).sum(1)+n*b1)/np.maximum(1.e-8,mout)
    q2=((T*loc).sum(0)+minc)/np.maximum(1.e-8,minc)
    dr=q1-mu;dl=q2-mu
    z0=mu.copy()
    for _ in range(4):
        z0=(mu+kappa*((T@z0-T.sum(1)+n*b1)+(T.T@z0+minc)))/(1.+kappa*(mout+minc))
    return dict(m1=dr+dl,m2=dr-dl,spring=z0-mu)
def make_features(case):
    z,scale,P,W,mask,greedy=readprob(case)
    n=z.n;x=np.arange(1,n+1,dtype=float)
    L=z.windows[:,0]+1;R=z.windows[:,1]+1
    u=P@x;sd0=np.sqrt(np.maximum(0.,P@(x*x)-u*u))
    G=np.argsort(greedy)+1
    comp=np.array([np.bincount(z.edges[:,i],minlength=n) for i in range(2)])
    cumulative=P.cumsum(axis=0)
    mass=P.sum(axis=0)
    dens=(z.o+1.)/(z.o+5.*z.p+1.)
    mean_rank=P@(np.cumsum(mass)-.5*mass+.5)
    lo=np.array([np.flatnonzero(v>0)[0]+1 for v in P])
    hi=np.array([np.flatnonzero(v>0)[-1]+1 for v in P])
    rank=np.argsort(np.argsort(u))+1
    f=dict(greedy=G-u,mid=(L+R)*.5-u,support=(lo+hi)*.5-u,rank=rank-u,load=mean_rank-u,
           slot=u-(n+1)*.5,sd=sd0,dens=dens-.5,density2=(dens-.5)**2,cost=(z.p/1.e4-z.o/5.e4),
           balance=z.p/1.e4+z.o/5.e4,deg=np.log1p(comp[0])-np.log1p(comp[1]),
           left=np.log1p(u-lo+1.e-8),right=np.log1p(hi-u+1.e-8))
    # Conditional contact given two independent slot distributions at t,t+1.
    P=P.copy()
    mat=P[:,:-1]@P[:,1:].T
    loc=(P[:,:-1]*x[:-1])@P[:,1:].T/np.maximum(mat,1.e-70)
    loc=np.where(mat>1.e-60,loc,(u[:,None]+u[None,:]-1.)*.5)
    for k,t,g in [(0,.19,.8),(1,.10,1.),(2,.14,2.5),(3,.25,.33)]:
        for tag,feat in similarity(z,P,W,mask,t,g,.72,mat,loc).items():f[tag+str(k)]=feat
    for k,a in list(f.items()):
        if k in ['left','right','balance','sd']:continue
        f[k+'@sd']=a*np.minimum(2.,sd0/45.)
        f[k+'@deg']=a/(1.+comp.sum(axis=0))
    return u,np.column_stack([x for x in f.values()]),list(f.keys())
def cache(case):
    p=CACHE/(case+'.npz')
    CACHE.mkdir(exist_ok=True)
    h=sha(Path(__file__))
    if p.exists():
        with np.load(p,allow_pickle=False) as q:
            if str(q['sha'])==h and str(q['inp'])==sha(casefile(case)):
                return q['u'],q['x'],q['keys'].tolist()
    u,x,keys=make_features(case)
    assert np.isfinite(x).all()
    np.savez(p,sha=h,inp=sha(casefile(case)),u=u,x=x,keys=np.array(keys))
    return u,x,keys
def normative(x,y,lam):
    shift=np.mean(x,axis=0);s=np.std(x,axis=0)+1.e-8
    a=(x-shift)/s
    w=np.linalg.solve(a.T@a+lam*len(a)*np.eye(len(s)),a.T@y)/s
    return w,-shift@w
def formula(cases,targets,show=False):
    allx=[];ally=[]
    for c in cases:
        u,x,keys=cache(c)
        allx.append(x);ally.append(targets[c].mean(axis=0)-u)
    co={}
    for name,sel in [('basic',range(14)),('pair',range(26)),('rich',range(len(keys))),('lean',[0,2,3,4,7,9,11,12,13,14,16,18])]:
        indices=list(sel);w,b=normative(np.vstack(allx)[:,indices],np.concatenate(ally),.025)
        co[name]=dict(weights={keys[k]:float(v) for k,v in zip(indices,w)},intercept=float(b))
        if show:print(name,' '.join(f'{keys[k]}={v:.3f}' for k,v in zip(indices,w[:15])))
    return co
def predict_m(case,co):
    u,x,keys=cache(case)
    take=lambda name:x[:,keys.index(name)]
    model=dict(cal=u,spring=u+take('spring0'),contact=u+.65*take('m10'),one=u+take('m11'),
               mixed=u+.5*take('m10')+.2*take('spring0'))
    for k,coef in co.items():
        y=u+sum(take(tag)*v for tag,v in coef['weights'].items())+coef['intercept']
        model[k]=np.clip(y,1.,len(u))
    return model
def targets():
    data=collections.defaultdict(list)
    for r in load('ref'):
        if r['seconds']==100:data[r['case']].append(np.argsort(r['order'])+1)
    return {c:np.stack(v) for c,v in data.items()}
def assess(save=None):
    target=targets()
    cases=[c[0] for c in spec('dev')]
    co=formula(cases[:32],target,True)
    (CACHE/'weights.json').write_text(json.dumps(co,indent=2))
    out=[]
    for case in cases[32:]:
        y=target[case]
        for k,u in predict_m(case,co).items():
            diff=np.abs(np.diff(u[np.argsort(y)],axis=1))
            out.append(dict(case=case,model=k,mae=np.mean(abs(u-y)),rmse=np.sqrt(np.mean((u-y)**2)),
                            center=np.sqrt(np.mean((u-y.mean(axis=0))**2)),adj=np.mean(diff),sq=np.sqrt(np.mean(diff**2))))
    for k in sorted(set(r['model'] for r in out)):
        h=[r for r in out if r['model']==k]
        print(k,*(round(float(np.mean([q[n] for q in h])),5) for n in list(h[0])[2:]))
    if save:table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',type=Path)
    assess(p.parse_args().save)
