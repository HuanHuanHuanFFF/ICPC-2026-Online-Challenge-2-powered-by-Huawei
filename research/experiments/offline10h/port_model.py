"""T15. Dual of directed arc packing with agreement on every third task."""
from lab import *
from nv import Device
import argparse
DATA=WORK/'ports';DATA.mkdir(exist_ok=True)
Z=10**12
def compile_cpu():
    dll=BIN/'ports.dll'
    subprocess.run(['g++','-O3','-std=gnu++23','-march=native','-shared',str(HERE/'port_cpu.cpp'),'-o',str(dll)],check=True,timeout=120)
    return sha(dll)
def ptr(x):
    assert x.flags.c_contiguous
    return ct.c_void_p(x.ctypes.data)
class CPU:
    def __init__(self):
        import shutil
        self.path=os.add_dll_directory(str(Path(shutil.which('g++')).parent))
        self.dll=ct.CDLL(str(BIN/'ports.dll'))
        self.dll.assignment.restype=ct.c_double
        self.dll.exact.restype=None;self.dll.port.restype=None
    def both(self,p,l,r,x,eps):
        a=np.zeros_like(l);dl=np.zeros_like(l);dr=np.zeros_like(l)
        self.dll.port(p.n,*map(ptr,[p.mask,p.valid,l,r,a,x,dl,dr]),ct.c_float(eps))
        return a,dl,dr
    def match(self,p,a):
        b=np.ascontiguousarray(a,np.float64);r=np.zeros(p.n);c=r.copy();m=np.zeros(p.n,'i4')
        obj=self.dll.assignment(p.n,*map(ptr,[p.valid,b,r,c,m]))
        assert len(np.unique(m))==p.n and np.all(p.valid[p.ids,m])
        return obj,r,c,m
    def raw(self,p,L,R):
        a=np.zeros_like(L);cost=np.zeros_like(L)
        self.dll.exact(p.n,*map(ptr,[p.mask,p.valid,L,R,p.g,p.e,cost,a]),ct.c_longlong(int(p.z.B)),ct.c_longlong(p.D))
        return cost,a
class GPU:
    def __init__(self):
        self.d=Device()
        self.price,self.grad=self.d.build((HERE/'ports.cu').read_text(),['price','slope'])
        self.buf=[self.d.buf(502*502*4) for _ in range(9)]
    def setup(self,p):
        self.p=p
        for i,b in enumerate([p.mask,p.valid]):self.d.upload(b,self.buf[i])
    def prices(self,l,r,eps):
        n=self.p.n;d=self.d
        a=np.empty_like(l)
        d.upload(l,self.buf[2]);d.upload(r,self.buf[3])
        d.launch(self.price,(n*n+3)//4,128,[n,*self.buf[:5],ct.c_float(eps)])
        d.sync();d.download(self.buf[4],a)
        return a
    def grads(self,x,eps):
        n=self.p.n;d=self.d
        dl=np.empty_like(x);dr=np.empty_like(x)
        d.upload(x,self.buf[5]);d.upload(x.T.copy(),self.buf[6])
        d.launch(self.grad,((n+127)//128,n,1),128,[n,self.buf[0],self.buf[2],self.buf[3],*self.buf[5:],ct.c_float(eps)])
        d.sync();d.download(self.buf[7],dl);d.download(self.buf[8],dr)
        return dl,dr
    def close(self):self.d.close()
def closure(z):
    lo=z.windows[:,0].astype(int).copy()+1;hi=z.windows[:,1].astype(int).copy()+1;n=z.n
    post=np.zeros((n,n),bool)
    if len(z.edges):
        src,dst=np.array(z.edges,dtype=int).T;post[src,dst]=True
    for i in range(n):post|=post[:,i,None]&post[i,None,:]
    # A single sweep is enough for validity. Do not assume completeness.
    assert not np.any(post.diagonal())
    lo=np.maximum(lo,post.sum(0)+1)
    hi=np.minimum(hi,n-post.sum(1))
    order=np.argsort(post.sum(0))
    for x in order:lo[post[x]]=np.maximum(lo[post[x]],lo[x]+1)
    for x in order[::-1]:hi[post[:,x]]=np.minimum(hi[post[:,x]],hi[x]-1)
    post|=hi[:,None]<=lo[None,:]
    np.fill_diagonal(post,False)
    for i in range(n):post|=post[:,i,None]&post[i,None,:]
    assert np.all(lo<=hi) and not post.diagonal().any()
    valid=(~post.T)&(lo[:,None]+1<=hi[None,:])&(hi[:,None]+1>=lo[None,:])
    np.fill_diagonal(valid,False)
    for i in range(n):
        if post[:,i].any() and post[i].any():valid[post[:,i],:] &= ~post[i][None,:]
    mask=np.zeros((n+1,n+1),'i1');mask[:n,:n]=post.T.astype('i1')-post
    ok=np.zeros((n+1,n+1),'i1')
    ok[:n,:n]=valid;ok[n,:n]=lo==1;ok[:n,n]=hi==n
    return lo,hi,post,mask,ok
class Problem:
    def __init__(self,z,a,case='mic'):
        self.case=case;self.z=z;self.n=n=z.n+1;self.ids=np.arange(n)
        self.a=np.array(a,int)
        k=self.a
        lo,hi,post,mask,ok=closure(z)
        self.lo=lo;self.hi=hi;self.post=post;self.mask=mask;self.valid=ok;self.good=ok.astype(bool)
        self.refedge=(np.r_[n-1,k],np.r_[k,n-1]);assert np.all(ok[self.refedge])
        self.free=mask==0
        np.fill_diagonal(self.free,False);self.free[-1,:]=False;self.free[:,-1]=False
        M=np.pad(z.p.astype('i8')[:,None]*z.o.astype('i8')[None,:],[(0,1),(0,1)])
        self.delta=(M-M.T)*self.free
        self.g=np.pad(z.s.astype('i8'),[(0,1),(0,1)]);self.e=np.pad(z.r.astype('i8'),[(0,1),(0,1)])
        g=self.g[self.refedge].sum();e=self.e[self.refedge].sum()
        assert isinstance(z.Q,(int,np.integer)) or int(z.Q)==z.Q
        self.D=int(g+z.Q);self.C0=int(z.L*z.p.sum()+z.o@z.q)
        self.const2=int(2*(self.C0+np.sum(M[:-1,:-1]*post.T))+np.sum(M*self.free))
        self.c=int(self.C0+(z.o[k].cumsum()[:-1]@z.p[k[1:]]))
        self.e0=int(e);self.g0=int(g)
        assert self.D>0 and self.c<=z.B
        self.U=int(z.Q+100000*(n-2))
        self.score=100*self.D/self.U*math.exp(-self.c/z.B-2e-6*e)
        F=self.e*self.D*2.e-6-self.g
        sig=self.sig=max(50.,F[self.good].std())
        self.unit=self.D/z.B/sig
        self.base=self.const2*.5*self.unit
        self.W=F/sig
        self.linear=self.W[self.refedge].sum()+self.c*self.unit
        self.diff=np.array(self.delta*self.unit,'f4')
        self.mag=max(.0001,np.mean(np.abs(self.diff[self.free])).item() if self.free.any() else .005)
    def init(self):
        return self.diff*.25,self.diff*.25
    def fix(self,l,r):
        A=np.rint(l.astype(float)/self.unit).astype('i8')*self.free
        B=np.rint(r.astype(float)/self.unit).astype('i8')*self.free
        assert abs(A).max()<10**12 and abs(B).max()<10**12
        e=A+B
        B+=np.tril(self.delta-e+e.T,-1)
        assert np.array_equal((A+B)-(A+B).T,self.delta)
        return A,B
    def stats(self,l,r,a,cpu):
        obj,u,v,match=cpu.match(self,self.W+a)
        b=self.base-.5*(l.sum(dtype=np.float64)+r.sum(dtype=np.float64))
        gap=(self.linear-b-obj)*self.sig/self.D
        assert gap>=-.001
        red=(self.W+a)-u[:,None]-v[None,:]
        support=float(np.mean(match[self.refedge[0]]==self.refedge[1]))
        return dict(gap=float(self.score*math.expm1(gap)),hit=support,loss=red[self.refedge].mean(),maxloss=red[self.refedge].max(),tight=int(np.sum((red<.15)&self.good)))
    def certificate(self,l,r,cpu):
        L,R=self.fix(l,r);cost,a=cpu.raw(self,L,R)
        obj,u,v,match=cpu.match(self,a)
        v=np.rint(v).astype('i8')
        u=np.where(self.good,a-v[None,:],10**17).min(1)
        M=int(u.sum()+v.sum())
        assert np.all((u[:,None]+v[None,:]<=a)|~self.good)
        base2=self.const2-int(L.sum()+R.sum())
        proof=M+(base2*Z)//(2*int(self.z.B))
        excess=(self.c/self.z.B+self.e0/500000.-self.g0/self.D)-proof/Z
        assert excess>=-1e-9
        return dict(dual=M,base2=base2,integer=proof,gap=self.score*math.expm1(excess)),dict(L=L,R=R,u=u,v=v)
def example(c):
    z,h=run.readcase(c)
    j=next(json.loads(s) for s in (OLD/'findings/reference/best_plus.jsonl').read_text().splitlines() if json.loads(s)['case']==c)
    p=Problem(z,np.array(j['order'])-1,c)
    assert abs(p.score-j['score'])<1.e-8
    return p
def balance(a,valid,temp,potential=None,sweeps=12,clip=82.):
    # Vectorized CPU scaling. The prices need not be optimal to be a valid certificate.
    b=np.where(valid,a,np.inf)
    b=b-b.min(1)[:,None]
    b=b-b.min(0)[None,:]
    u=np.exp(np.maximum(-clip,-b/temp))*valid
    y=np.ones(len(a)) if potential is None else potential
    for _ in range(sweeps):
        x=1./np.maximum(u@y,1e-80)
        y=1./np.maximum(x@u,1e-80)
    return np.array(x[:,None]*u*y[None,:],'f4'),y/max(y.mean(),1e-80)
def compare(p,cpu,gpu,count=4):
    n=p.n;gpu.setup(p)
    l,r=p.init();a0=[0.,0.];worst=[0.,0.,0.]
    wmax=0.;ident=0
    for k in range(count):
        rng=np.random.default_rng(810017+k)
        noise=np.asarray(rng.normal(size=(n,n))*p.free*p.mag*.3,dtype='f4')
        l+=noise;r-=noise
        eps=.05*p.mag
        x,_=balance(p.W,p.good,.23)
        t=time.perf_counter();a,u,v=cpu.both(p,l,r,x,eps);a0[0]+=time.perf_counter()-t
        t=time.perf_counter();b=gpu.prices(l,r,eps);y,z=gpu.grads(x,eps);a0[1]+=time.perf_counter()-t
        for i,(h,j) in enumerate([(a,b),(u,y),(v,z)]):
            d=np.max(np.abs(j-h))
            worst[i]=max(worst[i],float(d))
            assert d < (2e-4 if not i else 1.e-5),(k,i,d)
        a1,_,_,i=cpu.match(p,a+p.W);b1,_,_,j=cpu.match(p,b+p.W)
        wmax=max(wmax,abs(a1-b1));ident+=np.array_equal(i,j)
    return dict(case=p.case,n=n-1,rounds=count,cpu=a0[0],gpu=a0[1],maxprice=worst[0],maxin=worst[1],maxout=worst[2],matchsame=ident,matcherr=wmax)
def optimize(p,cpu,gpu,reps=100,mul=.045,tau=.14,smooth=.08,momentum=.87,block=10,clip=82.):
    gpu.setup(p)
    n=p.n;l,r=p.init()
    dl0=np.zeros_like(l);dr0=np.zeros_like(l)
    vec=None
    best=1e30;res=[];start=time.perf_counter()
    for k in range(reps+1):
        tail=1.-k/reps
        eps=p.mag*smooth*(.12+tail)
        a=gpu.prices(l,r,eps)
        b=p.W+a
        x,vec=balance(b,p.good,tau*(.32+tail),vec,12,clip)
        if k%block==0 or k==reps:
            hard=gpu.prices(l,r,1.e-12)
            z=p.stats(l,r,hard,cpu)
            z.update(case=p.case,ref=p.score,step=k,miss=np.mean(abs(x.sum(1)-1)),wall=time.perf_counter()-start,n=n-1,mag=p.mag)
            res.append(z)
            if z['gap']<best:best=z['gap'];state=(l.copy(),r.copy())
        if k==reps:break
        dl,dr=gpu.grads(x,eps)
        g=.25*(dl+dr);proj=g-g.T
        dl=(dl-.5-proj)*p.free;dr=(dr-.5-proj)*p.free
        dl0=momentum*dl0+dl;dr0=momentum*dr0+dr
        rate=p.mag*mul*(tail+.08)
        l+=rate*dl0;r+=rate*dr0
    report,cert=p.certificate(*state,cpu)
    return res,report,cert
def main():
    pa=argparse.ArgumentParser();pa.add_argument('--make',action='store_true');pa.add_argument('--compare',action='store_true')
    pa.add_argument('--label',default='ports');pa.add_argument('--dev',default='0');pa.add_argument('--limit',type=int,default=16)
    pa.add_argument('--skip',type=int,default=0);pa.add_argument('--steps',type=int,default=80)
    pa.add_argument('--mul',type=float,default=.045);pa.add_argument('--tau',type=float,default=.14);pa.add_argument('--eps',type=float,default=.08);pa.add_argument('--mom',type=float,default=.87)
    pa.add_argument('--clip',type=float,default=82.)
    op=pa.parse_args()
    if op.make:print('cpu',compile_cpu(),flush=True)
    group=dev(*map(int,op.dev.split(',')))[op.skip:][:op.limit]
    prep=time.perf_counter();cpu=CPU();gpu=GPU()
    print('prep',time.perf_counter()-prep,flush=True)
    rows=[];numbers=[];speed=[]
    for c in group:
        if not freed():break
        p=example(c)
        if op.compare:
            s=compare(p,cpu,gpu);print(s,flush=True);speed.append(s)
            write(HERE/'evidence'/(op.label+'-check.csv'),speed)
        if not op.steps:continue
        hist,z,cert=optimize(p,cpu,gpu,op.steps,op.mul,op.tau,op.eps,op.mom,clip=op.clip)
        out=DATA/(op.label+'_'+c+'.npz')
        np.savez_compressed(out,**cert)
        numbers.append(dict(case=c,ref=p.score,orig=hist[0]['gap'],final=hist[-1]['gap'],best=min(r['gap'] for r in hist),**z,sha=sha(out)))
        print(c,round(hist[0]['gap'],6),round(hist[-1]['gap'],6),round(z['gap'],6),round(hist[-1]['wall'],2),flush=True)
        rows+=hist
        write(HERE/'evidence'/(op.label+'-track.csv'),rows)
        write(HERE/'evidence'/(op.label+'-best.csv'),numbers)
    gpu.close()
if __name__=='__main__':main()
