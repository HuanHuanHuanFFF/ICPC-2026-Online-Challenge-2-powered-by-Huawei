"""Decompose the two known generated block families. No feature from this script goes to a solver."""
import hashlib
from analyze import *
def categories(z,kind,seed):
    n=z.n
    rng=np.random.default_rng(seed+int(hashlib.sha256(kind.encode()).hexdigest()[:7],16)+n*238)
    assert rng.integers(1,200001)==z.L
    o=rng.integers(0,50001,n);p=rng.integers(1,10001,n);q=rng.integers(1,10001,n)
    Q=rng.integers(0,100001,n);S=rng.integers(0,100001,(n,n));R=rng.integers(0,1001,(n,n))
    ids=rng.permutation(n);iv=np.argsort(ids)
    assert np.array_equal(o[iv],z.o) and np.array_equal(p[iv],z.p)
    if kind=='cluster':
        cl=rng.integers(12,size=n);same=cl[None,:]==cl[:,None]
        S=S//2+same*50000;R=R//2+(~same)*500
    elif kind=='blocky':
        cl=rng.integers(0,8,n);same=(cl[:,None]+1)%8==cl[None,:]
        S=S//4+same*70000;R=R//3+(~same)*350
    else:raise ValueError(kind)
    np.fill_diagonal(S,0);np.fill_diagonal(R,0)
    assert np.array_equal(z.s,S[np.ix_(iv,iv)]) and np.array_equal(z.r,R[np.ix_(iv,iv)])
    return same[np.ix_(iv,iv)]
def terms(z,mask,a,b):
    P=[];means=[]
    loggap=math.log(b['score']/a['score'])
    f=a['score']*(math.expm1(loggap)/loggap if loggap else 1.)
    x=1000*a['quality'];y=1000*b['quality']
    scale=(math.log(y/x)/(y-x) if x!=y else 1/x)*f
    for r in [a,b]:
        q=np.array(r['order'])-1
        k=q[:-1],q[1:]
        m=mask[k];val=z.s[k]*scale-z.r[k]*(2.e-6*f)
        assert m.any() and not m.all()
        P.append(int(m.sum()));means.append([float(val[m].mean()),float(val[~m].mean())])
    strong,weak=np.array(means).T
    count=(P[1]-P[0])*(strong.mean()-weak.mean())
    within=(strong[1]-strong[0])*np.mean(P)
    outside=(weak[1]-weak[0])*(z.n-1-np.mean(P))
    fee=f*(a['cost']-b['cost'])/a['B']
    diff=b['score']-a['score']
    assert abs(count+within+outside+fee-diff)<1.e-8
    return dict(first=P[0],last=P[1],links=P[1]-P[0],mix=count,inside=within,other=outside,fee=fee,diff=diff)
def run(save=None):
    by=collections.defaultdict(dict)
    for r in load('ref'):by[r['case'],r['version']][r['seed']]=r
    out=[]
    for case,kind,n,seed in spec('dev'):
        if kind not in ('cluster','blocky'):continue
        z,h=readcase(case);mask=categories(z,kind,seed)
        for v in BASE:
            rr=by[case,v]
            if len(rr)!=8:continue
            for i in [0,1,3,4,5]:
                out.append(dict(case=case,kind=kind,version=v,seed=SEED[i],**terms(z,mask,rr[SEED[i]],rr[SEED[7]])))
    for s in ['cluster','blocky']:
        for tag in BASE+['ALL']:
            group=[r for r in out if r['kind']==s and (r['version']==tag or tag=='ALL')]
            print(s,tag,len(group),' '.join('%s %.5f'%(k,np.mean([r[k] for r in group])) for k in list(out[0])[4:]))
    if save:
        assert len(out)==120
        table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',type=Path)
    run(p.parse_args().save)
