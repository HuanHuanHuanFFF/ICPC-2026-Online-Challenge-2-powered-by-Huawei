"""T62. Pin upper/lower certificates for a unique maximum-weight assignment."""
from thread_hint import *
DIR62=WORK/'force';DIR62.mkdir(exist_ok=True)
NEG=-(1<<56)
def make():
    s=(HERE/'force.cpp').read_text()
    return compile_cpp('force',s,('T62',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def table(z,p,cuts,alt,allow=False):
    k=len(cuts);n=z.n;ii=np.array([0]+p+[0]);C=np.array(cuts)
    w=np.r_[0,np.diff(C),0]
    lo=np.full(k+1,cuts[0],dtype=np.int64);hi=cuts[-1]-w
    lo[k]=cuts[-1];hi[0]=cuts[0]
    ord0=np.argsort(p)+1
    block=np.searchsorted(C,ord0)
    for j,x in enumerate(block):
        if 0<x<k:
            off=ord0[j]-C[x-1]-1
            lo[x]=max(lo[x],int(z.windows[j,0])-off)
            hi[x]=min(hi[x],int(z.windows[j,1])-off)
    parent=np.zeros((k+1,k+1),bool)
    if len(z.edges):
        u,v=block[z.edges].T;parent[v,u]=True
    np.fill_diagonal(parent,False);parent[1:,0]=True;parent[k,:k]=True
    assert not np.triu(parent).any()
    for i in range(1,k+1):
        parent[i]|=parent[parent[i]].any(axis=0)
    lo=np.maximum(lo,cuts[0]+parent@w)
    hi=np.minimum(hi,cuts[-1]-w-parent.T@w)
    for i in range(1,k+1):
        lo[i]=max(lo[i],np.max(lo[parent[i]]+w[parent[i]]))
    for i in reversed(range(k)):
        hi[i]=min(hi[i],np.min(hi[parent[:,i]])-w[i])
    assert np.all(lo<=hi)
    begin=lo[:k]+w[:k];end=hi[:k]+w[:k]
    valid=(begin[:,None]<=hi[1:])&(end[:,None]>=lo[1:])
    valid&=~parent[:-1,1:]
    valid&=~(parent@parent)[1:,:-1].T
    valid&=np.arange(k)[:,None]!=1+np.arange(k)[None,:]
    if not allow:np.fill_diagonal(valid,False)
    a,b=ii[C],ii[C+1]
    # A missing task is the sentinel, never the last row of the input matrices.
    s=np.pad(z.s.astype(np.int64),((1,0),(1,0)))[a[:,None],b[None,:]]
    e=np.pad(z.r.astype(np.int64),((1,0),(1,0)))[a[:,None],b[None,:]]
    d=sol(z,p)[0];score=500000*s-d*e
    if alt==1:score-=300000*np.minimum(10000,(C[:,None]-C[None,:])**2)
    if alt==2:score-=20000000*abs(C[:,None]-C[None,:])
    score[~valid]=NEG
    return score
def truth(p,q):
    a,b=arcs(np.stack([p,q]))
    order=np.array([0]+p)
    drops=np.flatnonzero((a!=b)[order])
    loc={a[order[i]]:t for t,i in enumerate(drops)}
    f=[loc[b[order[i]]] for i in drops]
    assert sorted(f)==list(range(len(f))) and all(j!=i for i,j in enumerate(f))
    return drops.tolist(),f
def material(p,cuts,f):
    n=len(cuts);ans=p[:cuts[0]];u=0
    for i in range(n):
        x=f[u]
        if x==n-1:
            if i+1<n:return None
            ans+=p[cuts[-1]:];return ans
        ans+=p[cuts[x]:cuts[x+1]]
        u=x+1
    return None
def invoke0(jobs,mode,tag):
    p=DIR62/(tag+str(mode)+'.bin')
    with p.open('wb') as fp:
        def put(v):np.array(v,'i4').tofile(fp)
        put(len(jobs))
        for w,f in jobs:
            put([len(w),mode]);w.astype('i8').tofile(fp)
            if mode:put(len(f));put(f)
            else:put(f)
    t,o,e=invoke([BIN/'force.exe'],p,timeout=240)
    assert t['exit']==0,(t,e,o[-150:])
    out=o.decode().splitlines();assert len(out)==len(jobs)
    return out,t
def certificate(w,f,text):
    v=iter(map(int,text.split()));n=len(f)
    err,size,low,t0,t1=[next(v) for _ in range(5)]
    pin=[next(v) for _ in range(size)];assert len(set(pin))==size
    potential=np.array([next(v) for _ in range(n)],dtype=np.int64)
    cert=[[next(v) for _ in range(next(v))] for _ in range(low)]
    assert next(v,None)==None
    assert all(0<=i<n for i in pin) and low<=size
    # Scale only allowed arcs. The sentinel is outside the domain.
    h=w[:,f];allowed=h>NEG
    assert np.all(np.diag(allowed))
    a=(np.where(allowed,h,0)-np.diag(h)[:,None])*(n+1)+1
    np.fill_diagonal(allowed,False)
    used=[]
    for c in cert:
        assert len(c)>=2
        q=list(zip(c,c[1:]+c[:1]))
        assert all(allowed[i,j] for i,j in q) and sum(int(a[i,j]) for i,j in q)>0
        used+=c
    assert len(set(used))==len(used)
    allowed[pin,:]=False;allowed[:,pin]=False
    assert np.all(((potential[None,:]-potential[:,None]>=a)|~allowed))
    return dict(n=n,err=err,upper=size,lower=low,match_ns=t0,infer_ns=t1),dict(pin=pin,cycles=cert,pot=potential.tolist())
def process(jobs,label,tiny=False):
    res,t=invoke0(jobs,0,label)
    sparse=[];proof=[];summary=[]
    for (w,f),s in zip(jobs,res):
        row,pr=certificate(w,f,s)
        sparse.append((w,[(i,f[i]) for i in pr['pin']]))
        proof.append(pr);summary.append(row)
    decoded,speed=invoke0(sparse,1,label)
    for (w,f),d,y,cert in zip(jobs,decoded,summary,proof):
        a=list(map(int,d.split()));assert a[1:]==list(f)
        y['decode_ns']=a[0]
        if tiny:
            n=len(f);i=np.arange(n);q=np.array(list(itertools.permutations(range(n))))
            good=np.all(w[i[None,:],q]!=NEG,axis=1)
            q=q[good];b=w[i[None,:],q].sum(1)
            g=int(w[i,f].sum());changes=q[(b>=g)&(q!=f).any(axis=1)]!=f
            opt=next(k for k in range(n+1) if any(np.all(changes[:,c].any(axis=1)) for c in itertools.combinations(i,k)))
            assert y['lower']<=opt<=y['upper'] and np.all(changes[:,cert['pin']].any(axis=1))
            y.update(size=len(q),alternative=int(len(changes)),opt=opt)
    return summary,proof,t,speed
def test():
    rng=np.random.default_rng(831952);cases=[]
    for n in range(1,9):
        for j in range(24):
            w=rng.integers(-100,100,(n,n),dtype=np.int64)
            if j%3==0:w=w//60
            if j==1:w*=0
            if j==2:w*=10**9
            f=rng.permutation(n).tolist()
            ok=rng.random((n,n))<.08*(j%11);ok[np.arange(n),f]=False;w[ok]=NEG
            cases.append((w,f))
    rows,_,_,_=process(cases,'test',True)
    print(len(rows),sum(x['size'] for x in rows),sum(x['opt']==x['lower']==x['upper'] for x in rows),flush=True)
    write(HERE/'evidence/t62-tiny.csv',rows)
def real(label,late,full=False):
    rows=[];proofs=[];wall=[]
    for c,tag,tm,p,q in transitions(late):
        if memory()<1900:break
        z,h=run.readcase(c);cuts,f=truth(p,q)
        if full:
            cuts=list(range(z.n+1));a,b=arcs(np.stack([p,q]))
            order=np.array([0]+p);f=np.argsort(a[order])[b[order]].tolist()
        assert material(p,cuts,f)==q
        jobs=[];meta=[]
        for alt in [0,1,2]:
            t=time.perf_counter_ns();w=table(z,p,cuts,alt,full)
            assert np.all(w[np.arange(len(w)),f]>NEG),(c,tag)
            meta.append(dict(case=c,tag=tag,lag=tm,model=alt,full=int(full),edges=int((w!=NEG).sum()),setup_ns=time.perf_counter_ns()-t))
            jobs.append((w,f))
        res,pr,t1,t2=process(jobs,label)
        wall.extend([dict(case=c,tag=tag,task='pin',**t1),dict(case=c,tag=tag,task='decode',**t2)])
        for a,b in zip(meta,res):rows.append(dict(**a,**b))
        proofs.append(dict(case=c,input=h,tag=tag,cuts=cuts,f=f,checks=pr))
        print(c,tag,len(f),[(x['err'],x['lower'],x['upper']) for x in res],flush=True)
    if rows:
        write(HERE/'evidence'/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-usage.csv'),wall)
        if not late:(HERE/'evidence'/(label+'-proof.jsonl')).write_text(''.join(json.dumps(x,separators=(',',':'))+'\n' for x in proofs),newline='\n')
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','test','rich','late','full']:a.add_argument('--'+k,action='store_true')
    o=a.parse_args()
    if o.make:make()
    if o.test:test()
    if o.rich:real('t62',False)
    if o.late:real('t62late',True)
    if o.full:real('t62full',False,True)
