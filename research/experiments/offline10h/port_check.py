"""Arbitrary signed port prices, local side constraints and rigorous upper-bound checks."""
from port_model import *
from types import SimpleNamespace
def references(x):
    n=x.z.n;D=x.D;B=int(x.z.B)
    return D,B
def tiny():
    seed=518138;rng=np.random.default_rng(seed);cpu=CPU();cases0=valid=0
    rows=[]
    for n in range(2,9):
        for t in range(14):
            p=rng.integers(1,10001,n);o=rng.integers(0,50001,n)
            if t%5==1:o*=0
            if t%5==2:p[:]=1
            r=rng.integers(1,10001,n)
            s=rng.integers(0,100001,(n,n));risk=rng.integers(0,1001,(n,n))
            edges=np.argwhere(np.triu(rng.random((n,n))<(.06*t),1))
            windows=np.array([(rng.integers(i+1),rng.integers(i,n)) for i in range(n)])
            if t in [0,1]:windows[:]=[0,n-1]
            z=SimpleNamespace(n=n,Q=int(rng.integers(1000,100001*n)),p=p,o=o,q=r,L=1000,B=10**15,s=s,r=risk,edges=edges,windows=windows)
            z.B=int((z.L+o.cumsum()-o)@p+o@r)
            obj=Problem(z,np.arange(n),'tiny')
            l0,r0=[rng.uniform(-3,3,(n+1,n+1))*obj.mag for _ in range(2)]
            L,R=obj.fix(l0,r0);cost,a=cpu.raw(obj,L,R)
            ref,proof=obj.certificate(l0,r0,cpu)
            b2=int(obj.const2-(L+R).sum())
            assert b2%2==0 and b2==ref['base2']
            upper=obj.score+ref['gap']
            peak=-1;seen=paid=0
            G,BB=references(obj)
            for u in itertools.permutations(range(n)):
                ind=np.argsort(u)
                if np.any(ind<windows[:,0]) or np.any(ind>windows[:,1]) or len(edges) and np.any(ind[edges[:,0]]>=ind[edges[:,1]]):continue
                idx=np.array(u)
                before=np.r_[n,idx];after=np.r_[idx,n]
                assert np.all(obj.good[before,after])
                true=int((z.L+o[idx].cumsum()-o[idx])@p[idx]+o@r)
                # Charge the literal realized side of all other tasks at every arc.
                assigned=0
                for t1,(i,j) in enumerate(zip(before,after)):
                    t2=sum(int(R[i,x]+L[j,x]) for x in u[:t1])
                    assert t2>=cost[i,j]
                    assigned+=t2
                assert true==b2//2+assigned
                seen+=1
                if true>z.B:continue
                gg=int(obj.g[before,after].sum());ee=int(obj.e[before,after].sum())
                score=100*(z.Q+gg)/obj.U*math.exp(-true/BB-ee/500000.)
                assert score<=upper+1.e-9
                paid+=1;peak=max(peak,score)
            assert paid>0
            cases0+=seen;valid+=paid
            rows.append(dict(n=n,index=t,structural=seen,valid=paid,upper=upper,peak=peak))
    print('tiny',len(rows),cases0,valid)
    write(HERE/'evidence'/'ports-small.csv',rows)
def independent(p,L,R,u,v,eta=None):
    # Verify tolerance-free dual inequalities. Build "must-follow" using a different order.
    n=p.z.n
    e=p.z.edges
    post=[set() for _ in range(n)]
    for x,y in e:post[x].add(int(y))
    def finish():
        for k in reversed(range(n)):
            for i in range(n):
                if k in post[i]:post[i].update(post[k])
    finish()
    lo=p.z.windows[:,0].astype(int)+1;hi=p.z.windows[:,1].astype(int)+1
    ant=[set(i for i in range(n) if k in post[i]) for k in range(n)]
    for k in range(n):
        lo[k]=max(lo[k],1+len(ant[k]));hi[k]=min(hi[k],n-len(post[k]))
    while True:
        earlier=lo.copy();later=hi.copy()
        for i,j in e:lo[j]=max(lo[j],lo[i]+1);hi[i]=min(hi[i],hi[j]-1)
        if np.array_equal(earlier,lo) and np.array_equal(later,hi):break
    for i in range(n):post[i].update(j for j in range(n) if j!=i and hi[i]<=lo[j])
    finish()
    ant=[set(i for i in range(n) if k in post[i]) for k in range(n)]
    assert all(q.shape==(n+1,n+1) and q.dtype==np.int64 and np.abs(q).max()<=10**12 for q in [L,R])
    assert max(np.abs(u).max(),np.abs(v).max())<10**16
    assert all(not q[-1,:].any() and not q[:,-1].any() and not q.diagonal().any() for q in [L,R])
    base=p.C0
    h=p.z.o.tolist();q=p.z.p.tolist()
    def price(i,k):return h[k]*q[i]-int(L[i,k])-int(R[i,k])
    for i in range(n):
        for j in range(i):
            if j in post[i]:base+=price(j,i)
            elif i in post[j]:base+=price(i,j)
            else:
                assert price(j,i)==price(i,j)
                base+=price(j,i)
    present=0
    for i in range(n+1):
        earlier=np.zeros(n+1,bool);later=np.zeros(n+1,bool)
        if i<n:
            earlier[list(ant[i])]=True;later[list(post[i])]=True
        needed=[]
        for j in range(n+1):
            if j==i:continue
            if i==n:
                if lo[j]==1:needed.append(j)
            elif j==n:
                if hi[i]==n:needed.append(j)
            elif i not in post[j] and lo[i]<hi[j] and hi[i]+1>=lo[j] and not post[i].intersection(ant[j]):
                needed.append(j)
        if not needed:raise ValueError('empty')
        # For all adjacent allowed heads, check the independently reconstructed domains.
        valid=np.array(needed)
        m=len(valid);present+=m
        start=np.tile(earlier,(m,1));end=np.tile(later,(m,1))
        for t,j in enumerate(valid):
            if i==n:end[t,:]=True
            elif j==n:start[t,:]=True
            else:
                start[t,list(ant[j])+[i]]=True;end[t,list(post[j])+[j]]=True
        if i==n:start[:]=False
        if n in needed:end[valid==n,:]=False
        assert not np.any(start & end)
        a=R[i]+L[valid]
        if eta is not None:
            assert eta.shape==(n+1,n+1) and eta.dtype==np.int64 and np.abs(eta).max()<=10**12
            a=a.copy()
            a[:,:n]+=eta[i,valid,None]
        pay=np.where(start,a,np.where(end,0,np.minimum(a,0))).sum(axis=1)
        if eta is not None:
            left=np.array([0 if i==n else n if j==n else max(lo[i],lo[j]-1) for j in valid])
            right=np.array([0 if i==n else n if j==n else min(hi[i],hi[j]-1) for j in valid])
            pay-=np.maximum(eta[i,valid]*left,eta[i,valid]*right)
        for j,c in zip(valid,pay):
            target=(int(c)*Z//int(p.z.B))+(int(p.e[i,j])*Z//500000)+(-int(p.g[i,j])*Z//p.D)
            assert int(u[i])+int(v[j])<=target,(p.case,i,j,target)
    M=int(u.sum())+int(v.sum())
    proof=M+base*Z//int(p.z.B)
    upper=p.score*math.exp(p.c/p.z.B+p.e0/500000.-p.g0/p.D-proof/Z)
    return dict(case=p.case,arcs=present,integer=proof,upper=upper,gap=upper-p.score)
def verify(label):
    rows=read(HERE/'evidence'/(label+'-best.csv'))
    values=[]
    for r in rows:
        p=example(r['case']);data=DATA/(label+'_'+r['case']+'.npz')
        assert sha(data)==r['sha']
        with np.load(data) as q:v=independent(p,**q)
        assert v['integer']==int(r['integer']) and abs(v['gap']-float(r['gap']))<1.e-8
        values.append(v);print(v,flush=True)
    write(HERE/'evidence'/(label+'-verified.csv'),values)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--tiny',action='store_true');p.add_argument('--verify',nargs='*')
    a=p.parse_args()
    if a.tiny:tiny()
    for k in a.verify or []:verify(k)
