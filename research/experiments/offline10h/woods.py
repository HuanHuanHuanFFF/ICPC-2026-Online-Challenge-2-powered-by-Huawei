"""T13. Exactly one connected start, an outward arborescence and one final leaf."""
from lab import *
import calibration,moments,grouping,argparse
DEST=WORK/'woods'
DEST.mkdir(exist_ok=True)
def tree(w,u,details=False):
    """w shape (n+1,n+1). Last row start, last column finish. u is log row price."""
    n=len(u)
    x=w.copy()
    x[:n]*=np.exp(u[:,None])
    scale=x.sum(0)
    if np.any(scale<=0):raise ValueError('empty column')
    x/=scale
    b=x[:-1,:-1];a=x[-1,:-1]
    M=np.diag(b.sum(0))-b+a[None,:]/n
    N=np.linalg.inv(M)
    tau=N.mean(1)
    d=N.diagonal()
    g=d[None,:]-N.T
    arc=b*g
    root=a*tau
    leaf=x[:-1,-1]
    m=np.zeros_like(x);m[:-1,:-1]=arc;m[-1,:-1]=root;m[:-1,-1]=leaf
    if not details:return m
    det,lz=np.linalg.slogdet(M)
    assert det>0
    # Weight of all two-root forests with j the extra root (first root chosen via a).
    D=tau*(a@d-1)+d-N@root
    frac=np.divide(g,D[None,:],out=np.zeros_like(g),where=D[None,:]>1.e-8)
    return m,lz+np.log(scale).sum(),g/scale[None,:-1],D/scale[:-1],frac,N
def solve(w,steps=9,damp=.75,method='tree'):
    n=len(w)-1;u=np.zeros(n);log=[]
    for i in range(steps+1):
        if method=='tree':
            m=tree(w,u)
        else:
            v=w.copy();v[:n]*=np.exp(u[:,None]);m=v/v.sum(0)[None,:]
        sums=m.sum(1);log.append(np.abs(sums-1).mean())
        if i==steps:break
        if method=='tree':
            u-=damp*np.clip(np.log(sums[:-1].clip(1.e-12)),-2.5,2.5);u-=u.mean()
        else:u-=damp*np.clip(np.log(sums[:-1].clip(1.e-12)/max(1.e-12,sums[-1])),-2.5,2.5)
    return m,u,np.array(log)
def brute(w,enumerate_forest=True):
    n=len(w)-1;norm=0.;m=np.zeros_like(w);deg=np.zeros_like(w)
    forest=np.zeros(n);out=np.zeros((n,n));ham=0.;trees=0
    def rec(roots,start,j=-1):
        rest=[v for v in range(n) if v not in roots]
        for a in itertools.product(*[[i for i in range(n) if i!=v and w[i,v]>0] for v in rest]):
            edges=list(zip(a,rest));p=dict(zip(rest,a));ends={}
            for v in range(n):
                x=v;seen=set()
                while x in p and x not in seen:seen.add(x);x=p[x]
                if x not in roots:break
                ends[v]=x
            else:
                weight=w[n,start]*math.prod(w[i,v] for i,v in edges)
                yield edges,weight,ends
    for r in range(n):
        for edges,v,ends in rec({r},r):
            for leaf in range(n):
                z=v*w[leaf,n]
                par=[(n,r),*edges,(leaf,n)]
                norm+=z;trees+=1
                for i,j in par:m[i,j]+=z
                if len(set(x for x,_ in par))==n+1:ham+=z
        for j in range(n):
            if r==j:continue
            for edges,v,ends in rec({r,j},r,j):
                x=v*w[:-1,n].sum()
                forest[j]+=x
                for i in range(n):
                    if ends[i]==r:out[i,j]+=x
    perm=0.
    for p in itertools.permutations(range(n)):perm+=math.prod(w[i,j] for i,j in zip((n,)+p,p+(n,)))
    assert abs(perm-ham)<max(1.e-9,abs(perm)*1.e-10)
    return m/norm,math.log(norm),out/norm,forest/norm,trees
def verify():
    rng=np.random.default_rng(3899765);rows=[]
    for n in [1,2,3,4,5,6]:
        for k in range(6 if n<6 else 2):
            w=np.exp(rng.normal(size=(n+1,n+1))*.8);np.fill_diagonal(w,0.)
            if k%3==1:w*=rng.random(w.shape)>.37
            if k%3==2:w[np.tril_indices(n,0)]=0.
            w[[n,*range(n)],list(range(n+1))]=1
            u=rng.normal(size=n)
            m,v,g,d,x,N=tree(w,u,True)
            z=w.copy();z[:n]*=np.exp(u[:,None])
            h,a,b,c,t=brute(z)
            assert np.allclose(h,m) and abs(a-v)<1e-8 and np.allclose(g,b) and np.allclose(d,c)
            assert x.min()>=-1e-8 and x.max()<=1+1e-8
            # Directional derivative of the log capacity.
            coeff=rng.normal(size=n);eps=1.e-5
            diff=(tree(w,u+eps*coeff,True)[1]-tree(w,u-eps*coeff,True)[1])/(2*eps)
            err=abs(diff-coeff@m.sum(1)[:n]);assert err<1e-7
            rows.append(dict(n=n,k=k,trees=t,arc=np.abs(h-m).max(),logz=abs(v-a),pair=np.abs(g-b).max(),forest=np.abs(d-c).max(),gradient=err))
    write(HERE/'evidence'/'tree-small.csv',rows)
    print('tree checks',len(rows),sum(r['trees'] for r in rows),max(max(list(r.values())[3:]) for r in rows),flush=True)
def raw(c):
    z,scale,p,W,mask,order=calibration.readprob(c)
    n=z.n
    rich=moments.predict_m(c,json.loads((CACHE/'moments'/'weights.json').read_text()))['rich']
    pos=p@np.arange(1,n+1)
    var=np.maximum(16.,p@(np.arange(1,n+1)**2)-pos**2)
    edge=np.zeros((n+1,n+1))
    edge[:-1,:-1]=W
    ok=np.zeros_like(edge,dtype=bool)
    ok[:-1,:-1]=mask;ok[-1,:-1]=p[:,0]>0;ok[:-1,-1]=p[:,-1]>0
    a=(np.r_[rich,0][:,None]+1-np.r_[rich,n+1][None,:])**2
    b=np.r_[var,0]
    den=100+b[:,None]+b[None,:]
    gap=a/den
    contact=np.zeros_like(edge)
    contact[:-1,:-1]=p[:,:-1]@p[:,1:].T
    contact[-1,:-1]=p[:,0];contact[:-1,-1]=p[:,-1]
    natural=np.log(np.maximum(n*contact,1e-20))
    return z,scale,rich,edge,ok,gap,natural,pos
def matrix(a,t,pen,coef):
    z,scale,rich,edge,ok,gap,natural,pos=a
    return np.where(ok,np.exp(np.clip((edge-pen*np.minimum(gap,12)+coef*np.clip(natural,-6,3))/t,-23,16)),0.)
def quality(x,path):
    n=len(path);l=np.r_[n,path];r=np.r_[path,n]
    rank=(x>x[l,r][np.argsort(l),None]).sum(1)
    return int((rank==0).sum())/len(l),float(x[l,r].mean()),float(np.log(np.maximum(1.e-15,x[l,r])).mean())
def analyze(c):
    t=time.perf_counter();a=raw(c);n=a[0].n;pos=a[-1];rich=a[2]
    ref=grouping.archived(c,100,7);goal=np.argsort(ref)+1
    prep=time.perf_counter()-t
    outputs=[];rows=[]
    for k,(tmp,pen,fee) in enumerate([(.24,0.,0.),(.24,.24,0.),(.18,.08,.12),(.16,.30,0.)]):
        mat=matrix(a,tmp,pen,fee)
        for ori in [0,1]:
            for mode in ['sink','tree']:
                v=mat if not ori else mat.T
                t=time.perf_counter()
                m,u,dev=solve(v,steps=9,method=mode)
                estimates=[];range_error=0;cond=0.
                if mode=='tree':
                    _,h,g,d,f,N=tree(v,u,True)
                    range_error=max(0.,float(f.max()-1),float(-f.min()))
                    cond=np.max(np.abs(N))
                    # Fraction of usable parents on the root side, independent of arc support.
                    y=f.clip(0.,1.)
                    estimates=[1+y.sum(0),n-y.sum(1),.5*(1+n+y.sum(0)-y.sum(1))]
                    if ori:estimates=[n+1-u for u in estimates]
                    outputs.append((k,ori,m,u,f))
                if ori:m=m.T
                elapsed=time.perf_counter()-t
                assert np.isfinite(m).all() and np.isfinite(range_error)
                A=m[:-1,:-1];mass=A.sum(1)+A.sum(0)+m[:-1,-1]+m[-1,:-1]
                # Shift by the appropriate one-step direction.
                dest=(A@(rich-1)+A.T@(rich+1)+n*m[:-1,-1]+m[-1,:-1])/np.maximum(mass,1e-8)
                x=.35*rich+.65*dest
                top,mean,logp=quality(m,ref)
                errs=[np.abs(y-goal).mean() for y in estimates] if estimates else [-1]*3
                rows.append(dict(case=c,k=k,rev=ori,method=mode,elapsed=elapsed,prep=prep,minval=float(m.min()),maxval=float(m.max()),startdev=dev[0],dev=dev[-1],top1=top,mean=mean,logp=logp,maerich=np.abs(rich-goal).mean(),maex=np.abs(x-goal).mean(),mae1=errs[0],mae2=errs[1],mae3=errs[2],forest_error=range_error,condition=cond))
    return rows
def main():
    arg=argparse.ArgumentParser();arg.add_argument('--test',action='store_true');arg.add_argument('--dev',default='');arg.add_argument('--out',default='trees')
    a=arg.parse_args()
    if a.test:verify()
    if a.dev:
        rows=[]
        for c in dev(*map(int,a.dev.split(','))):
            b=analyze(c);rows+=b;print(c,round(sum(t['elapsed'] for t in b),3),max(t['forest_error'] for t in b),flush=True)
            write(HERE/'evidence'/(a.out+'.csv'),rows)
        for k in range(4):
            for v in ['sink','tree']:
                r=[z for z in rows if z['k']==k and z['method']==v]
                print(k,v,*(round(np.mean([s[z] for s in r]).item(),5) for z in ['elapsed','dev','top1','mean','logp','maerich','maex','mae1','mae2','mae3']))
if __name__=='__main__':main()
