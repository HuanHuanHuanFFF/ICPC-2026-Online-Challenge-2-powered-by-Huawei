"""Independent discrete verification of temporal tariff certificates. Never calls a GPU."""
from trials import *
import itertools,math
from types import SimpleNamespace
Z=10**12
DATA=WORK/'lifts';DATA.mkdir(exist_ok=True)
class Instance:
    def __init__(self,z,order,name):
        self.z=z;self.order=order;self.name=name
        self.n=n=z.n;self.B=int(z.B)
        self.g=np.pad(z.s,((0,1),(0,1))).astype('i4')
        self.e=np.pad(z.r,((0,1),(0,1))).astype('i4')
        x=np.asarray(order)
        self.G=int(self.g[x[:-1],x[1:]].sum())
        self.E=int(self.e[x[:-1],x[1:]].sum())
        self.H=self.G+int(z.Q)
        self.C0=int(z.L*z.p.sum()+z.q@z.o)
        self.C=self.C0+int(z.o[x].cumsum()[:-1]@z.p[x[1:]])
        assert 0<self.H<=100000*(n+n-1) and self.C<=self.B
        self.U=int(z.Q+100000*(n-1))
        self.score=100.*self.H/self.U*np.exp(-self.C/self.B-self.E/500000.)
        self.w=self.e.astype('i8')*(Z//500000)+(-self.g.astype('i8')*Z)//self.H
        lo=z.windows[:,0].copy().astype(int)+1
        hi=z.windows[:,1].copy().astype(int)+1
        post=np.zeros((n,n),bool)
        if len(z.edges):
            i,j=z.edges.T;post[i,j]=True
        def closure():
            for k in range(n-1,-1,-1):
                x=post[:,k]
                post[x,:]|=post[k,:]
            assert not post.diagonal().any()
        closure()
        lo=np.maximum(lo,post.sum(0)+1)
        hi=np.minimum(hi,n-post.sum(1))
        for k in range(n):
            old=lo.copy(),hi.copy()
            for i,j in z.edges:lo[j]=max(lo[j],lo[i]+1);hi[i]=min(hi[i],hi[j]-1)
            if np.array_equal(old[0],lo) and np.array_equal(old[1],hi):break
        post|=hi[:,None]<=lo[None,:];np.fill_diagonal(post,False);closure()
        ok=np.zeros((n+1,n+1),bool)
        local=(lo[:,None]+1<=hi[None,:])&(hi[:,None]+1>=lo[None,:])&~post.T
        np.fill_diagonal(local,False)
        for i in range(n):
            if post[:,i].any() and post[i].any():local[post[:,i],:]&=~post[i,:]
        ok[:n,:n]=local;ok[:n,n]=hi==n;ok[n,:n]=lo==1
        self.ok=ok
        self.lo=np.r_[lo,0].astype('i4');self.hi=np.r_[hi,0].astype('i4')
        self.post=np.pad(post,((0,1),(0,1)))
        self.witness=(np.r_[n,x],np.r_[x,n])
        assert self.ok[self.witness].all()
    def grid(self):
        n=self.n
        for i in range(n+1):
            ids=np.flatnonzero(self.ok[i])
            assert len(ids)
            k=np.arange(n)[None,:]
            left=self.post[:n,i]|self.post[:n,ids].T|(k==i)|(ids[:,None]==n)
            right=self.post[i,:n]|self.post[ids,:n]|(k==ids[:,None])|(i==n)
            if i==n:left[:]=False
            right[ids==n,:]=False
            assert not (left&right).any()
            d=self.R[i,:n]+self.L[ids,:n]
            p=self.eta[i,ids]
            value=d+p[:,None]
            cheap=np.where(left,value,np.where(right,0,np.minimum(value,0))).sum(axis=1)
            lower=np.maximum(self.lo[i],self.lo[ids]-1)
            upper=np.minimum(self.hi[i],self.hi[ids]-1)
            lower[ids==n]=n;upper[ids==n]=n
            cheap-=np.maximum(p*lower,p*upper)
            yield i,ids,left,right,d,cheap
    def setup(self,L,R,u=None,v=None,eta=None):
        n=self.n
        assert L.shape==R.shape==(n+1,n+1) and np.abs(L).max()<10**12 and np.abs(R).max()<10**12
        assert not any(x[-1].any() or x[:,-1].any() or x.diagonal().any() for x in (L,R))
        self.L,self.R=L,R
        self.eta=np.zeros_like(L) if eta is None else eta
        assert self.eta.shape==L.shape and self.eta.dtype==np.int64 and np.abs(self.eta).max()<=10**12
        Q=self.z.p[:,None]*self.z.o[None,:]-L[:n,:n]-R[:n,:n]
        unknown=~(self.post[:n,:n]|self.post[:n,:n].T)
        assert ((Q==Q.T)|~unknown).all()
        a,b=np.triu_indices(n,1)
        self.base=self.C0+int(np.where(self.post[a,b],Q[b,a],Q[a,b]).sum())
        if u is None:
            u=np.zeros(n+1,'i8');v=np.zeros(n+1,'i8')
            for i,ids,left,right,d,cheap in self.grid():
                u[i]=min(int(t)*Z//self.B+int(self.w[i,j]) for j,t in zip(ids,cheap))
        self.u=u;self.v=v
        self.proof=self.base*Z//self.B+int(u.sum()+v.sum())
        assert self.gap(0)>=-1e-10
    def gap(self,saved):
        return self.score*math.expm1(self.C/self.B+self.E/500000.-self.G/self.H-(self.proof+saved)/Z)
    def price_needed(self,k):
        # ceil(k*B/Z), exact in signed 64-bit vectors. Split the radix Z into two 10^6 digits.
        assert int(np.abs(k).max())*self.B < 8*10**18*Z
        million=1000000
        x,r=np.divmod(k,Z)
        a,b=np.divmod(r,million)
        y,s=divmod(self.B,Z)
        c,d=divmod(s,million)
        return x*self.B+r*y+a*c+((a*d+b*c)*million+b*d+Z-1)//Z
    def verify(self,P,Q,z,y,adjust=None):
        n=self.n
        times=np.arange(n+1)
        domain=(self.lo[:,None]<=times)&(times<=self.hi[:,None])
        if adjust is None:adjust=np.zeros((n+1,n+1,3),'i8')
        incoming,outgoing,discount=adjust.transpose(2,0,1)
        assert (discount>=0).all()
        for i,t in np.argwhere(discount):
            a=incoming[i,t];b=outgoing[i,t]
            assert n>1 and 0<=a<=n and 0<=b<=n
            assert a==b or (self.post[a,b] if i==n else self.post[b,a])
        assert np.array_equal((P+Q-discount)[domain],(z[:,None]+y[None,:])[domain])
        assert np.abs(P).max()<10**15 and np.abs(Q).max()<10**15 and np.abs(self.u).max()<10**16 and np.abs(self.v).max()<10**16
        hi=P.max(1);hj=Q.max(1)
        count=exact=total=0
        pin=np.full(n+1,-1,'i4')
        for x in range(n+1):
            if self.lo[x]==self.hi[x]:pin[self.lo[x]]=x
        for i,js,left,right,c,cheap in self.grid():
            k=self.u[i]+self.v[js]-self.w[i,js]
            assert (cheap>=self.price_needed(k)).all()
            active=np.flatnonzero(cheap<self.price_needed(k+hi[i]+hj[js]))
            count+=len(js);exact+=len(active)
            for row in active:
                j=js[row]
                t=np.arange(self.lo[i],self.hi[i]+1)
                nxt=(t+1)%(n+1)
                h=(self.lo[j]<=nxt)&(nxt<=self.hi[j])
                h&=((pin[t]<0)|(pin[t]==i))&((pin[nxt]<0)|(pin[nxt]==j))
                t=t[h];nxt=nxt[h]
                if not len(t):continue
                reduction=discount[i,t]*(outgoing[i,t]==j)+discount[j,nxt]*(incoming[j,nxt]==i)
                need=self.price_needed(k[row]+P[i,t]+Q[j,nxt]-reduction)
                use=need>cheap[row]
                if not use.any():continue
                req=need[use];t=t[use,None]
                order=np.argsort(c[row])
                third=(order!=i)&(order!=j)
                a=left[row,order]|((self.hi[order]<=t+1)&third)
                b=right[row,order]|((self.lo[order]>=t)&third)
                rem=t[:,0]-a.sum(axis=1)
                free=~(a|b)
                ok=~(a&b).any(axis=1)&(rem>=0)&(rem<=free.sum(axis=1))
                pick=a|(free&(np.cumsum(free,axis=1,dtype=np.int16)<=rem[:,None]))
                got=pick@c[row,order]
                assert np.all(got[ok]>=req[ok]),(self.name,i,j,int((got-req)[ok].min()))
                total+=int(ok.sum())
        gain=int(z.sum()+y.sum())
        assert self.gap(gain)>=-1e-9
        return dict(arcs=count,active=exact,times=total,extra=gain,gap=self.gap(gain))
    def emit(self,cap,rounds,passes,flags):
        p=DATA/'temp.in'
        with p.open('wb') as f:
            np.array([self.n,cap,rounds,passes,flags],'i4').tofile(f)
            np.array([self.H,self.B],'i8').tofile(f)
            for a in (self.lo,self.hi,self.post,self.ok,self.g,self.e,self.L,self.R,self.u,self.v,self.eta):a.tofile(f)
        return p
def parent_data(c,label='p600'):
    assert c.startswith('dev')
    p=WORK.parent/'ports'/(label+'_'+c+'.npz')
    if label.startswith('priced'):
        m=json.loads(p.with_suffix('.json').read_text())['out']
    else:
        m=next(r for r in readcsv(HERE.parent/'evidence'/(label+'-best.csv')) if r['case']==c)
    assert sha(p)==m['sha']
    seq=next(json.loads(s) for s in (PUBLIC/'best_plus.jsonl').read_text().splitlines() if json.loads(s)['case']==c)
    d=Instance(bench.parse(fn(c)),np.array(seq['order'])-1,c)
    with np.load(p) as x:d.setup(**x)
    assert d.proof==int(m['integer']) and abs(d.gap(0)-float(m['gap']))<1.e-8
    return d
def build():
    source=(HERE/'lift.cpp').read_text().replace('#include "through.hpp"',(HERE/'through.hpp').read_text())
    return compile_program('lift',source)[0]
def solve(exe,obj,cap,rounds,passes,flags,keep=True):
    p=obj.emit(cap,rounds,passes,flags)
    out=DATA/'temp.bin'
    start=time.perf_counter()
    sub=subprocess.Popen([str(exe),str(p),str(out)],stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO)
    try:raw,err=sub.communicate(timeout=45.)
    except subprocess.TimeoutExpired:
        sub.kill();sub.communicate();raise
    assert not sub.returncode and not err,(obj.name,sub.returncode,err)
    seconds=time.perf_counter()-start
    cpu,rss=telemetry(sub)
    rows=[]
    for line in raw.splitlines():
        a=line.split()
        keys='pass_id sweep edges cells inherited earned ap extra'.split()
        r=dict(case=obj.name,cap=cap,flags=flags,**dict(zip(keys,map(int,a[:-1]))))
        r.update(gap=obj.gap(r['extra']),internal=float(a[-1]))
        rows.append(r)
    n=obj.n
    buf=np.fromfile(out,'i8')
    size=(2*n+4)*(n+1)
    x=buf[:size].reshape(2*n+4,n+1)
    cert=dict(P=x[:n+1],Q=x[n+1:2*n+2],z=x[-2],y=x[-1])
    if flags&8:cert['adjust']=buf[size:].reshape(n+1,n+1,3)
    else:assert len(buf)==size
    t=time.process_time()
    verification=obj.verify(**cert)
    best=max(rows,key=lambda r:r['extra'])
    assert verification['extra']==best['extra']
    report=dict(case=obj.name,cap=cap,rounds=rounds,passes=passes,flags=flags,old=obj.gap(0),timed=rows[0]['gap'],**verification,
       best_pass=best['pass_id'],best_sweep=best['sweep'],wall=seconds,cpu=cpu,peak=rss,audit=time.process_time()-t)
    if keep:
        file=DATA/(obj.name+f'_{cap}_{rounds}_{passes}_{flags}.npz')
        np.savez_compressed(file,**cert)
        report.update(sha=sha(file))
    return rows,report

def small(index,n,rng,with_eta=False):
    o=rng.integers(1,1000,n);p=rng.integers(1,100,n)
    q=rng.integers(1,300,n)
    a=rng.integers(1000,1200,(n,n));e=rng.integers(0,180,(n,n))
    x=np.array([(rng.integers(i+1),rng.integers(i,n)) for i in range(n)],'i8')
    if index%3==0:x[:]=[0,n-1]
    arcs=np.argwhere(np.triu(rng.random((n,n))<.06*(index%4),1))
    z=SimpleNamespace(n=n,L=1300,Q=85000*n,B=10**9,o=o,p=p,q=q,s=a,r=e,edges=arcs,windows=x)
    d=Instance(z,np.arange(n),f'tiny{n:02d}-{index}')
    M=np.pad(p[:,None]*o[None,:],[(0,1),(0,1)])
    mask=~(d.post|d.post.T)
    mask[n,:]=False;mask[:,n]=False;np.fill_diagonal(mask,False)
    A=rng.integers(-30000,30001,(n+1,n+1))*mask
    C=(M-(M+M.T)//2)*mask
    charge=np.random.default_rng(n*1079+index).integers(-9000,9000,(n+1,n+1)) if with_eta else None
    d.setup(A,C-A,eta=charge);return d
def enumerate_small(d,extra):
    valid=0;maximum=-1.
    n=d.n;z=d.z
    for seq in itertools.permutations(range(n)):
        pos=[0]*n
        for k,i in enumerate(seq):pos[i]=k
        if any(p<z.windows[i,0] or p>z.windows[i,1] for i,p in enumerate(pos)):continue
        if any(pos[i]>pos[j] for i,j in z.edges):continue
        valid+=1
        use=np.array(seq)
        assert d.ok[np.r_[n,use],np.r_[use,n]].all()
        c=d.C0+int(z.o[use].cumsum()[:-1]@z.p[use[1:]])
        assert c<=z.B
        pay=0
        for t,(i,j) in enumerate(zip((n,)+seq,seq+(n,))):
            pay+=sum(int(d.R[i,x]+d.L[j,x]) for x in seq[:t])
        assert pay+d.base==c
        g=int(d.g[use[:-1],use[1:]].sum());e=int(d.e[use[:-1],use[1:]].sum())
        assert (d.proof+extra)*d.B*d.H*500000<=Z*(c*d.H*500000+e*d.H*d.B-g*d.B*500000)
        score=100.*(g+z.Q)/d.U*math.exp(-e/500000.-c/z.B)
        maximum=max(maximum,score)
    assert maximum<=d.gap(extra)+d.score+1e-9
    return dict(feasible=valid,optimum=maximum)
def alternating():
    p=fn('structA197117-camouflage');z=bench.parse(p)
    route=np.fromstring(p.with_suffix('.witness').read_text(),sep=' ',dtype=int)-1
    z.s=np.where(z.s>0,3200,0);z.Q=100000*z.n
    q=Instance(z,route,'striped')
    zero=np.zeros((z.n+1,z.n+1),'i8')
    q.setup(zero,zero)
    return q
def tiny(with_eta=False):
    rng=np.random.default_rng(76190091)
    exe=build();rows=[]
    for n in range(2,9):
        for ix in range(5):
            d=small(ix,n,rng,with_eta)
            logs,report=solve(exe,d,180000000,7,2,[1,3,7,15,31][ix%5],False)
            report.update(enumerate_small(d,report['extra']))
            rows.append(report)
    writecsv(HERE/('lift-eta.csv' if with_eta else 'lift-tiny.csv'),rows)
    print('small',len(rows),sum(r['feasible'] for r in rows),'stronger',sum(r['gap']+1e-9<r['timed'] for r in rows),'cpu',sum(r['cpu'] for r in rows),'harness',time.process_time(),flush=True)
def suite(names,params,label,steps=10,passes=2,tag='p600'):
    exe=build();allrows=[];reports=[]
    for case in names:
        if memory()<2100 or (WORK/'stop.flag').exists():raise SystemExit('resource stop')
        obj=alternating() if case=='striped' else parent_data(case,tag)
        for cap,flags in params:
            log,r=solve(exe,obj,cap,steps,passes,flags)
            allrows+=log;reports.append(r)
            writecsv(HERE/(label+'-track.csv'),allrows)
            writecsv(HERE/(label+'.csv'),reports)
            print(r,flush=True)
    print('solver',sum(r['cpu'] for r in reports),'harness',time.process_time(),flush=True)
if __name__=='__main__':
    names=['dev0-dense480','dev0-chains8480','dev0-risk410','dev0-sparse500']
    if sys.argv[1]=='tiny':tiny()
    if sys.argv[1]=='eta':tiny(True)
    if sys.argv[1]=='pilot':suite(names,[(45000000,6)],'priced-pilot',steps=8,passes=1,tag='priced64')
    if sys.argv[1]=='base':suite(names,[(95000000,1),(95000000,7)],'lift')
    if sys.argv[1]=='cross':suite(names,[(95000000,15),(95000000,31)],'through')
    if sys.argv[1]=='stripe':suite(['striped'],[(70000000,1),(70000000,7)],'stripe',steps=5,passes=1)
    if sys.argv[1]=='test':suite(names[:1],[(95000000,7)],'lift-test')
