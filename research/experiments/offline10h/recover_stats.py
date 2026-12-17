"""T52. Conditional on one realized prefix, predict the best recovery yet to come.
Per-graph sufficient statistics only. Fit independent graph-weighted ridge on dev0.
"""
from recover import *
def previous(tag,c):
    idx=np.argsort(tag,kind='stable');starts=np.empty(len(c),dtype='bool')
    starts[0]=True;starts[1:]=(c[idx[1:]]!=c[idx[:-1]])|(tag[idx[1:]]!=tag[idx[:-1]])
    a=np.maximum.accumulate(np.where(starts,np.arange(len(c)),0))-1
    before=idx[a];a=np.where((a<0)|(tag[before]!=tag[idx]),len(c),before)
    u=np.empty(len(c)+1,dtype=np.int32);u[idx]=a;u[-1]=len(c)
    assert np.all(c[u[:-1][u[:-1]<len(c)]]<c[u[:-1]<len(c)])
    return u
def build(p):
    a=view(p)
    # Keep a real zero when a repair dies, exclude forced end-of-depth censoring.
    mask=(a['remain']>=1)&(a['pivot']>.1)&(a['pivot']<4.)
    f={k:x[mask].astype(float) for k,x in a.items()};d=f['pivot'];c=f['chain'];n=len(d)
    y=f['future']-d
    scale=max(1.,abs(np.percentile(y,[5,95])).max())
    sig=f['site']
    slot=f['slot'];source=f['x'];target=f['y']
    k0=source*511+target
    z=previous(k0,c);seen=z[:-1]<n
    assert seen.any()
    prior=np.r_[y,0.]
    p0=prior[z[:-1]]
    delta=np.maximum(1,c[seen]-c[z[:-1][seen]])
    corr=np.corrcoef(p0[seen],y[seen])[0,1]
    label=dict(name=p.stem,n=n,seen=seen.sum(),rate=seen.mean(),gap=np.median(delta),corr=corr,site=np.corrcoef(sig,y)[0,1],mean=y.mean(),
               mse=(y**2).mean(),close=np.mean(f['used']==0),avg_step=f['step'].mean(),sigma=np.std(y))
    # A causal control for graph and phase without using a future response.
    moment=np.r_[0.,np.cumsum(np.clip(y,-3.,3.))]
    hi=previous(np.zeros(n),c)[:-1];hi=np.where(hi<n,hi+1,0)
    lo=np.maximum(0,hi-384);avg=(moment[hi]-moment[lo])/np.maximum(1,hi-lo)
    hist=np.r_[np.clip(y-avg,-1.8,1.8),0.]
    q=z[:-1];h0=hist[q];h1=h0.copy()
    for k in range(1,6):
        q=z[q];h1+=hist[q]*.78**k
    h1*=.22
    features=dict(bias=np.ones(n),avg=avg,pivot=d,prior=f['prior']-d,lagged=f['expect']-d,
          step=np.log1p(f['step']),remaining=np.log1p(f['remain']),temp=f['temp'],progress=f['progress'],site=sig,
          zero=(source*target==0).astype(float),
          cut=np.log1p(np.minimum(f['left0'],f['right1'])),outer=np.log1p(f['right0']+f['left1']),
          degree=np.log1p(f['deg0']+f['deg1']),slack=np.log1p(f['mob0']+f['mob1']),
          reuse=seen.astype(float),first=h0,smoothed=h1,
          marker=f['pending'],paid=f['raw'],residual=f['peak']-d,incumbent=f['gap']-d,offer=f['offer'])
    x=np.column_stack([*features.values(),y])
    # The richer frame uses only observations available after proposing the move.
    assert np.isfinite(x).all()
    return label,list(features),x.T@x/n
def analyze(splits=(0,1)):
    assert len(FIELDS)==37
    packs=[];results=[];weights=[]
    for s in splits:
        manifest=read(HERE/'evidence'/(f't52-dev{s}.csv'))
        assert len(manifest)==16
        for x in manifest:
            p=DEST/(x['case']+'.raw');assert sha(p)==x['data']
            r,k,m=build(p)
            packs.append((s,r,m))
    write(HERE/'evidence'/'t52-profiles.csv',[dict(split=s,**r) for s,r,m in packs])
    dim=len(k)
    tr=np.mean([m for s,r,m in packs if s==0],axis=0)
    for name,size in [('raw',0),('level',2),('debt',5),('phase',9),('site',10),('mobility',15),('repeated',18),('state',dim)]:
        beta=np.zeros(dim+1);beta[-1]=-1.
        if size:beta[:size]=np.linalg.solve(tr[:size,:size]+np.eye(size)*.0005,tr[:size,-1])
        for l,w in zip(k[:size],beta):weights.append(dict(model=name,variable=l,weight=w))
        for s,r,m in packs:
            error=float(beta@m@beta)
            results.append(dict(model=name,split=s,case=r['name'],n=r['n'],mse=error,ratio=error/r['mse']))
    for s in splits:
        a=[r for i,r,m in packs if s==i]
        print(s,len(a),sum(r['n'] for r in a),*(round(np.mean([r[k] for r in a]),5) for k in ['corr','site','rate','mean','close']),flush=True)
        for k0 in dict.fromkeys(x['model'] for x in results):
            print(k0,round(np.mean([x['mse'] for x in results if x['split']==s and x['model']==k0]),6))
    write(HERE/'evidence'/'t52-mse.csv',results);write(HERE/'evidence'/'t52-weights.csv',weights)
if __name__=='__main__':analyze()
