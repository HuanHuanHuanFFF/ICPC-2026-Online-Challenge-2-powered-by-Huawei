"""T73. Convex inverse assignment with explicit cheap missing-edge mass.
All transforms and slopes are calibrated on full source graphs only.
"""
from prospects import *
C73=WORK/'inverse';C73.mkdir(exist_ok=True)
CHEAP=['mark','old','rare','distance','rank','moveX','moveY']
EXPERIMENTS={'base':['mark','old','distance'],'cheap':CHEAP,
 'history':CHEAP+['hist','last','stable','recent'],
 'clock':CHEAP+['hist','last','stable','recent','odds','cone','when','risk'],
 'field':CHEAP+['hist','last','stable','recent','odds','cone','when','risk']+FIELDS[17:]}
def clean(v):
    z=np.clip(v,-4.,4.)
    z[:,7]=np.sqrt(np.maximum(0.,z[:,7]))
    z[:,6]=np.minimum(4.,np.sqrt(np.maximum(0.,v[:,6])))
    return z
def datum(c,pt):
    x,y,X=loadrow(c,pt);old,teachers=lab(c,pt)
    v=X[:,16]>.345 # rank 9 has 1/2.8, rank 10 has 1/3
    x=x[v].astype(np.int64);y=y[v].astype(np.int64);X=clean(X[v])
    inv=np.argsort(old);col=inv[y];n=len(old);assert not np.any(col==x)
    assert np.max(np.bincount(x))<=10
    return dict(case=c,x=x,y=y,n=n,old=old,col=col,v=X,teacher=teachers)
class Corpus:
    def __init__(self,cases,version,target):
        fields=EXPERIMENTS[version];h=[FIELDS.index(j) for j in fields]
        self.fields=fields
        self.n=sum(x['n'] for x in cases)
        self.g=len(cases)
        lens=np.array([x['n'] for x in cases])
        self.ids=np.repeat(np.arange(self.g),lens)
        self.eps=.05/lens[self.ids]
        self.weights=1./(self.g*lens[self.ids])
        off=np.r_[0,np.cumsum(lens)[:-1]]
        self.x=np.concatenate([v['x']+i for v,i in zip(cases,off)])
        self.y=np.concatenate([v['col']+i for v,i in zip(cases,off)])
        U=np.vstack([t['v'][:,h] for t in cases])
        self.mean=U.mean(axis=0);self.scale=np.maximum(U.std(axis=0),.1)
        self.X=np.column_stack([np.ones(len(U)),(U-self.mean)/self.scale])
        y=np.concatenate([(v['teacher'][target][v['x']]==v['y']).astype(float) for v in cases])
        self.y0=y;self.rec=self.weights[self.x]
        self.label=self.X.T@(y*self.rec)
        self.k=self.X.shape[1]
        self.step=math.sqrt(self.n)
        known=0
        for v in cases:
            lab=v['teacher'][target];same=np.sum(lab==v['old']);seen=np.sum(lab[v['x']]==v['y'])
            missing=v['n']-same-seen
            assert missing>=0
            known+=missing*math.log(.05/v['n'])/(self.g*v['n'])
        self.fixed=known
    def evaluate(self,x,kind='joint',lam=.001):
        a=x[:self.k];ell=self.X@a
        penalty=lam*np.ones(self.k);penalty[0]=lam*.1
        grad=penalty*a-self.label
        val=.5*dotv(a,penalty*a)-dotv(self.label,a)
        if kind=='independent':
            val+=dotv(self.rec,np.logaddexp(0.,ell))
            d=1./(1.+np.exp(-np.clip(ell,-90,90)))
            return val,grad+self.X.T@(self.rec*d)
        z=x[self.k:]*self.step if kind=='joint' else np.zeros(self.n)
        if np.max(np.abs(ell))>80 or np.max(np.abs(z))>80:
            return float('inf'),np.zeros_like(x)
        c=np.exp(z);u=np.exp(ell);r=self.x;t=self.y
        # old arc now has row=column; all non-candidate scores log(eps)
        diff=u-self.eps[r]
        f=self.eps*np.bincount(self.ids,c,minlength=self.g)[self.ids]+(1.-self.eps)*c
        f+=np.bincount(r,diff*c[t],minlength=self.n)
        if np.any(f<=0):return float('inf'),np.zeros_like(x)
        val+=dotv(self.weights,np.log(f)-z)-self.fixed
        h=self.weights/f;grad+=self.X.T@(h[r]*u*c[t])
        if kind!='joint':return val,grad
        g=self.eps*np.bincount(self.ids,h,minlength=self.g)[self.ids]+(1.-self.eps)*h
        g+=np.bincount(t,diff*h[r],minlength=self.n)
        return val,np.r_[grad,(g*c-self.weights)*self.step]
def dotv(a,b):return float(np.dot(a,b))
def minimize(data,kind,iters=105):
    w=np.zeros(data.k+data.n*(kind=='joint'))
    w[0]=-1.9
    f,g=data.evaluate(w,kind);initial=f;cache=[];calls=1
    for i in range(iters):
        if np.linalg.norm(g)<1.e-6:break
        z=g.copy();steps=[]
        for s,y,r in reversed(cache):
            a=dotv(z,s)*r;steps.append(a);z-=a*y
        if cache:
            s,y,r=cache[-1];z*=dotv(s,y)/dotv(y,y)
        for (s,y,r),a in zip(cache,reversed(steps)):
            z+=s*(a-dotv(y,z)*r)
        if dotv(z,g)<=1.e-23:z=g.copy()
        step=1.
        for _ in range(34):
            candidate=w-step*z;v,d=data.evaluate(candidate,kind);calls+=1
            if v<=f-1.e-4*step*dotv(z,g):break
            step*=.5
        else:break
        s=candidate-w;y=d-g;xy=dotv(y,s)
        if xy>1.e-14:cache.append((s,y,1./xy));cache=cache[-12:]
        w=candidate;f,g=v,d
    a=w[:data.k];theta=a[1:]/data.scale
    result=dict(bias=float(a[0]-dotv(theta,data.mean)),**dict(zip(data.fields,theta.tolist())))
    return result,dict(start=initial,end=f,iters=i+1,calls=calls,grad=float(np.linalg.norm(g)))
def algebra():
    rng=np.random.default_rng(893092)
    rows=[]
    for n in range(4,13):
        cases=[]
        for c in range(3):
            old=rng.permutation(n)
            other=rng.permutation(n)
            i,j=np.where((rng.random((n,n))<.49)&~np.eye(n,dtype=bool))
            cases.append(dict(n=n,x=i,y=old[j],col=j,v=clean(rng.normal(size=(len(i),len(FIELDS)))),old=old,teacher={'long':other}))
        data=Corpus(cases,'cheap','long')
        for kind in ['row','joint','independent']:
            k=data.k+data.n*(kind=='joint');theta=rng.normal(size=k)*.1
            f,g=data.evaluate(theta,kind)
            err=0.
            for _ in range(7):
                a=rng.normal(size=k);a/=np.linalg.norm(a)
                e=(data.evaluate(theta+1.e-5*a,kind)[0]-data.evaluate(theta-1.e-5*a,kind)[0])/2.e-5
                err=max(err,abs(dotv(a,g)-e))
            assert err<1.e-7
            if kind!='independent':
                dense=np.zeros((data.n,data.n));indices=np.arange(data.n)
                dense[data.ids[:,None]==data.ids[None,:]]=.05/n;dense[indices,indices]=1.
                ell=data.X@theta[:data.k]
                dense[data.x,data.y]=np.exp(ell)
                u=theta[data.k:]*data.step if kind=='joint' else np.zeros(data.n)
                q=dense*np.exp(u[None,:]);p=q/q.sum(axis=1)[:,None]
                assert abs(f-(-np.mean([np.log(p[t*n+np.arange(n),t*n+np.argsort(y['old'])[y['teacher']['long']]]).sum()/n for t,y in enumerate(cases)])+.0005*(dotv(theta[:data.k],theta[:data.k])-.9*theta[0]**2)))<1.e-8
                if kind=='joint':assert np.max(abs(g[data.k:]-(p.sum(axis=0)-1.)*data.step/data.n))<1.e-10
            coef,m=minimize(data,kind)
            assert m['end']<=m['start']
            rows.append(dict(n=n,model=kind,error=err,**m))
    write(HERE/'evidence/t73-check.csv',rows)
    print('difference',max(x['error'] for x in rows))
def train(split=0):
    data=[datum(c,'first') for c in dev(split)]
    out=[];weights=[]
    for target in ['long','self']:
        for version in (list(EXPERIMENTS) if target=='long' else ['cheap','clock']):
            c=Corpus(data,version,target)
            for kind in (['joint','row','independent'] if version in ['cheap','clock'] else ['joint']):
                name=version+'_'+kind+'_'+target
                t=time.perf_counter();j,info=minimize(c,kind);elapsed=time.perf_counter()-t
                print(name,info,round(elapsed,3),flush=True)
                out.append(dict(name=name,model=version,loss=kind,target=target,nrows=c.n,edges=len(c.x),positive=c.y0.sum(),wall=elapsed,**info))
                weights.append(dict(name=name,**{k:j.get(k,0.) for k in ['bias']+FIELDS}))
    write(HERE/'evidence/t73-fit.csv',out);write(HERE/'evidence/t73-beta.csv',weights)
def predict(a,coef,it=14):
    # Return direct scores, row-only normalization and a finite balanced pass.
    x=a['x'];y=a['col'];n=a['n'];eps=.05/n
    e=np.clip(a['v']@coef[1:]+coef[0],-32.,24.)
    v=np.exp(e);u=v-eps;col=np.ones(n)
    for k in range(it):
        row=1./((1.-eps)*col+eps*col.sum()+np.bincount(x,u*col[y],minlength=n))
        if not k:s0=row[x]*v
        col=1./((1.-eps)*row+eps*row.sum()+np.bincount(y,u*row[x],minlength=n))
    bal=row[x]*v*col[y]
    assert np.isfinite(bal).all() and bal.min()>=0
    residual=row*((1.-eps)*col+eps*col.sum()+np.bincount(x,u*col[y],minlength=n))
    return [e,s0,bal],float(np.mean(np.abs(residual-1.)))
def evaluate(split,pt):
    data=read(HERE/'evidence/t73-beta.csv')
    rows=[];stats=[]
    for c in dev(split):
        a=datum(c,pt);x=a['x'];y=a['y'];names=['raw','row','balanced']
        table=scores(a['v']);base=['raw','mark','blend','odds','rare']
        all0={(k,'base'): (table[k],0.) for k in base}
        for d in data:
            v=np.array([float(d[k]) for k in ['bias']+FIELDS])
            z,err=predict(a,v);assert len(z)==3
            for i,q in enumerate(z):all0[d['name'],names[i]]=q,err
        for (name,how),(q,err) in all0.items():
            take=min(64,len(q));idx=np.argpartition(-q,take-1)[:take]
            for key,lab0 in a['teacher'].items():
                b=(lab0[x]==y)
                rows.append(dict(case=c,version=name,infer=how,target=key,available=b.sum(),count=take,found=b[idx].sum(),heads=len(set(y[idx].tolist())),tails=len(set(x[idx].tolist())),residual=err))
    for name,method,tx in sorted({(x['version'],x['infer'],x['target']) for x in rows}):
        a=[x for x in rows if x['version']==name and x['infer']==method and x['target']==tx]
        stats.append(dict(dev=split,point=pt,method=name,variant=method,label=tx,n=len(a),
              hits=sum(x['found'] for x in a),count=sum(x['count'] for x in a),available=sum(x['available'] for x in a),
              heads=statistics.mean(x['heads'] for x in a),tails=statistics.mean(x['tails'] for x in a),mean_error=statistics.mean(x['residual'] for x in a)))
    tag=f't73-dev{split}-{pt}'
    write(C73/(tag+'-records.csv'),rows);write(HERE/'evidence'/(tag+'.csv'),stats)
    for z in ['long','self','elite']:
        a=sorted([x for x in stats if x['label']==z],key=lambda x:-x['hits'])
        if a:print(tag,z,[(x['method']+'/'+x['variant'],x['hits']) for x in a[:5]],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--check',action='store_true');p.add_argument('--train',action='store_true');p.add_argument('--eval')
    p.add_argument('--points',default='first,root')
    q=p.parse_args()
    if q.check:algebra()
    if q.train:train()
    if q.eval:
        for s in map(int,q.eval.split(',')):
            for pt in q.points.split(','):evaluate(s,pt)
