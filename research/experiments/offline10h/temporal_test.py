"""T38. Direct enumeration of emitted words and local factor beliefs on tiny inputs."""
from lab import *
def entropy(x):
    x=x[x>0]
    return -float(x@np.log(x))
def make(y):
    n=y.shape[0]-1
    x=y.sum(0);u=y.sum(2).T;v=y.sum(1).T
    assert min(y.ravel())>=0 and np.max(abs(u.sum(1)-1))<1.e-9 and np.max(abs(v.sum(1)-1))<1.e-9
    assert np.max(abs(u[1:,1:]-v[1:,:-1]))<1.e-9
    start,finish=entropy(y[0]),entropy(y[-1])
    local=start+finish
    for i in range(1,n+1):
        for t in range(1,n+1):
            if u[i,t]>0:local+=entropy(np.outer(y[t-1,:,i],y[t,i,:])/u[i,t])
    overlap=entropy(y)+entropy(np.maximum(0.,1.-x))
    path=entropy(y)-entropy(u)
    po=entropy(x)-path
    independent=entropy(x)-entropy(np.maximum(0.,1.-x))
    assert abs(local-overlap-(independent-po))<1.e-8
    info1=info2=gap=cost=0.
    for i,j in zip(*np.nonzero(x>0)):
        probs=y[:,i,j]/x[i,j]
        w=probs>0;pair=np.sqrt(u[i]*v[j]);b=pair.sum()
        assert b>0 and np.all(pair[w]>0)
        kl=lambda x,y:float(x[w]@np.log(x[w]/y[w]))
        info1+=x[i,j]*kl(probs,u[i])
        info2+=x[i,j]*kl(probs,v[j])
        cost-=x[i,j]*math.log(b)
        gap+=x[i,j]*kl(probs,pair/b)
    assert abs(info1-po)<1.e-8 and abs(info2-po)<1.e-8 and abs(cost+gap-po)<1.e-8
    # Enumerate every emitted word, including all duplicates.
    pk=[(1.,(0,))]
    for t in range(n+1):
        out=[]
        for s,a in pk:
            i=a[-1]
            for j in np.flatnonzero(y[t,i]):
                out.append((s*y[t,i,j]/u[i,t],a+(int(j),)))
        pk=out
    mass=np.array([s for s,a in pk]);d=1-sum(s for s,a in pk if len(set(a))==n+1)
    assert abs(mass.sum()-1)<1.e-8 and abs(entropy(mass)-path)<1.e-8
    return dict(n=n,words=len(pk),invalid=d,entropy=path,local_approx=local-overlap,static=independent,lag=po,affinity=cost,excess=gap)
def tiny():
    rng=np.random.default_rng(76129);rows=[]
    for n in range(2,8):
        for k in [1,2,3,5,8]:
            for trial in range(5):
                orders=np.array([rng.permutation(n)+1 for _ in range(k)])
                w=rng.random(k);w/=w.sum()
                s=np.pad(orders,[(0,0),(1,1)])
                y=np.zeros((n+1,n+1,n+1))
                for u,m in zip(s,w):
                    y[np.arange(n+1),u[:-1],u[1:]]+=m
                rec=make(y)
                if k==1:assert abs(rec['lag'])<1.e-8
                if k==2:
                    a,b=s
                    su=lambda x:{i:j for i,j in zip(x[:-1],x[1:])}
                    e,f=su(a),su(b)
                    z=[i for i in e if e[i]!=f[i]]
                    common=sum(list(a).index(i)==list(b).index(i) for i in z)
                    assert abs(rec['local_approx']-(common-len(z))*entropy(w))<1.e-8
                    if z:assert rec['local_approx']<0
                rows.append(dict(trial=trial,k=k,**rec))
    write(HERE/'evidence/temporal-small.csv',rows)
    print('small',len(rows),sum(x['words'] for x in rows),max(abs(x['lag']-x['affinity']-x['excess']) for x in rows))
if __name__=='__main__':tiny()
