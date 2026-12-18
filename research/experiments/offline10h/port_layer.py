"""T15b. Price the number of jobs to one side of each candidate arc."""
from port_model import *
import port_check
def kernel():
    s=(HERE/'ports.cu').read_text()
    s=one(s,'float *val,float eps','float *val,const float *q,float *cnt,float eps')
    s=one(s,'if(!k)val[e]=0;','if(!k)val[e]=cnt[e]=0;')
    s=one(s,'float a=0,b=.5f/eps;','float a=0,b=.5f/eps,off=q[e],num=0;')
    s=one(s,'float c=lf[j*n+z]+rt[i*n+z];','float c=lf[j*n+z]+rt[i*n+z]+off;')
    s=one(s,'a+=u*(c+eps*(u-1));','a+=u*(c+eps*(u-1));num+=u;')
    s=one(s,'if(!k)val[e]=a;','for(int s=16;s>0;s>>=1)num+=__shfl_down_sync(0xffffffff,num,s);\n    if(!k){val[e]=a;cnt[e]=num;}')
    s=one(s,'float *dl,float *dr,float eps','float *dl,float *dr,const float* q,const float* qt,float eps')
    s=one(s,'v+lf[j*n+k],y','v+lf[j*n+k]+q[i*n+j],y')
    return one(s,'u+rt[j*n+k],y','u+rt[j*n+k]+qt[i*n+j],y')
class Ranked(GPU):
    def __init__(self):
        self.d=Device()
        self.price,self.grad=self.d.build(kernel(),['price','slope'])
        self.buf=[self.d.buf(502*502*4) for _ in range(12)]
    def setup(self,p):
        super().setup(p)
        self.lo,self.hi=(np.array(t,'f4') for t in interval(p))
    def prices(self,l,r,q,eps):
        n=self.p.n;d=self.d
        a=np.empty_like(l);cnt=np.empty_like(l)
        d.upload(l,self.buf[2]);d.upload(r,self.buf[3]);d.upload(q,self.buf[9])
        d.launch(self.price,(n*n+3)//4,128,[n,*self.buf[:5],self.buf[9],self.buf[10],ct.c_float(eps)])
        d.sync();d.download(self.buf[4],a);d.download(self.buf[10],cnt)
        return a-np.maximum(self.lo*q,self.hi*q),cnt
    def grads(self,x,q,eps):
        n=self.p.n;d=self.d;dl=np.empty_like(x);dr=np.empty_like(x)
        d.upload(x,self.buf[5]);d.upload(x.T.copy(),self.buf[6]);d.upload(q.T.copy(),self.buf[11])
        d.launch(self.grad,((n+127)//128,n,1),128,[n,self.buf[0],self.buf[2],self.buf[3],*self.buf[5:10],self.buf[11],ct.c_float(eps)])
        d.sync();d.download(self.buf[7],dl);d.download(self.buf[8],dr)
        return dl,dr
def interval(p):
    lo=np.maximum(np.r_[p.lo,0][:,None],np.r_[p.lo,p.n][None,:]-1)
    hi=np.minimum(np.r_[p.hi,0][:,None],np.r_[p.hi,p.n][None,:]-1)
    assert np.all(lo[p.good]<=hi[p.good])
    return lo*p.valid,hi*p.valid
def proof(p,l,r,q,cpu):
    # C++ hard-arc min with integer rank price for this pair of ports only.
    L,R=p.fix(l,r)
    eta=np.rint(q.astype(float)/p.unit).astype('i8')
    lo,hi=interval(p)
    cost=np.zeros_like(L);z=np.zeros_like(L)
    cpu.dll.ranked.restype=None
    cpu.dll.ranked(p.n,*map(ptr,[p.mask,p.valid,L,R,eta,np.ascontiguousarray(lo,'i8'),np.ascontiguousarray(hi,'i8'),p.g,p.e,cost,z]),ct.c_longlong(int(p.z.B)),ct.c_longlong(p.D))
    _,_,v,_=cpu.match(p,z)
    v=np.rint(v).astype('i8')
    u=np.where(p.good,z-v[None,:],10**17).min(1)
    M=int(u.sum()+v.sum())
    assert np.all((u[:,None]+v[None,:]<=z)|~p.good)
    base2=p.const2-int(L.sum()+R.sum())
    integer=M+base2*Z//(2*int(p.z.B))
    excess=p.c/p.z.B+p.e0/500000.-p.g0/p.D-integer/Z
    assert excess>=-1.e-8
    return dict(dual=M,base2=base2,integer=integer,gap=p.score*math.expm1(excess)),dict(L=L,R=R,u=u,v=v,eta=eta)
def make():
    s=(HERE/'port_cpu.cpp').read_text()
    s=s[s.index('extern "C" __declspec(dllexport) void exact'):]
    s=one(s,'void exact','void ranked')
    s=one(s,'const I *gain','const I *q,const I *lo,const I *hi,const I *gain')
    s=one(s,'I val=0;', 'I val=-max(q[id]*lo[id],q[id]*hi[id]);')
    s=one(s,'I c=r[i*n+k]+l[j*n+k];','I c=r[i*n+k]+l[j*n+k]+q[id];')
    inc=(HERE/'port_cpu.cpp').read_text().replace('#include "../assignment.hpp"',(HERE.parent/'assignment.hpp').read_text().replace('#pragma once',''))
    p=SRC/'ranked.cpp';p.write_text(inc+'\n'+s)
    subprocess.run(['g++','-shared','-O3','-march=native','-std=gnu++23',str(p),'-o',str(BIN/'ranked.dll')],check=True,timeout=100)
class Engine(CPU):
    def __init__(self):
        super().__init__();self.dll=ct.CDLL(str(BIN/'ranked.dll'));self.dll.assignment.restype=ct.c_double
def solve(p,cpu,gpu,reps=200,mul=.09,tau=.08,smooth=.035,momentum=.9,block=40,step=.7):
    gpu.setup(p);lo=gpu.lo;hi=gpu.hi
    n=p.n;l,r=p.init()
    q=np.zeros_like(l);dl0=np.zeros_like(l);dr0=np.zeros_like(l);vec=None
    goal=np.argsort(p.a)+1
    best=1e30;res=[];start=time.perf_counter()
    for k in range(reps+1):
        tail=1.-k/reps;eps=p.mag*smooth*(.12+tail)
        a,num=gpu.prices(l,r,q,eps)
        x,vec=balance(p.W+a,p.good,tau*(.32+tail),vec,12,320)
        dl,dr=gpu.grads(x,q,eps)
        g=.25*(dl+dr);proj=g-g.T
        gradl=(dl-.5-proj)*p.free;gradr=(dr-.5-proj)*p.free
        rnk=1.+np.sum((proj+.5)*p.free+(p.mask>0),axis=1)[:-1]
        if k%block==0 or k==reps:
            hard,_=gpu.prices(l,r,q,1.e-12)
            z=p.stats(l,r,hard,cpu)
            z.update(case=p.case,ref=p.score,step=k,miss=np.mean(abs(x.sum(1)-1)),wall=time.perf_counter()-start,n=n-1,mag=p.mag,
                occupancy=np.mean(x[p.refedge]),orientation=np.mean(abs(rnk-goal)),lnorm=np.mean(abs(gradl)),meanq=np.mean(np.abs(q)))
            res.append(z)
            if z['gap']<best:best=z['gap'];state=(l.copy(),r.copy(),q.copy(),x.copy(),rnk.copy())
        if k==reps:break
        dl0=momentum*dl0+gradl;dr0=momentum*dr0+gradr
        rate=p.mag*mul*(tail+.08)
        l+=rate*dl0;r+=rate*dr0
        # Prox of eta*hi if positive or eta*lo otherwise. Positive weights cancel
        # from the conditional dual problem. The full final vector is rechecked.
        lr=step*p.mag*(.20+tail)/(n-1)
        q+=lr*num
        q-=np.minimum(np.maximum(q,lr*lo),lr*hi)
    report,cert=proof(p,*state[:3],cpu)
    return res,report,cert,state[-2:]
def main():
    pa=argparse.ArgumentParser()
    pa.add_argument('--make',action='store_true')
    pa.add_argument('--dev',default='0');pa.add_argument('--steps',type=int,default=180)
    pa.add_argument('--limit',type=int,default=16);pa.add_argument('--label',default='rank')
    pa.add_argument('--step',type=float,default=.7);pa.add_argument('--mul',type=float,default=.09)
    pa.add_argument('--tau',type=float,default=.08);pa.add_argument('--smooth',type=float,default=.035)
    pa.add_argument('--block',type=int,default=40)
    a=pa.parse_args()
    if a.make:make()
    cpu=Engine();g=Ranked();rows=[];summary=[]
    for c in dev(*map(int,a.dev.split(',')))[:a.limit]:
        if not freed():break
        met=DATA/(a.label+'_'+c+'.json')
        table=dict(case=c,options={k:v for k,v in vars(a).items() if k not in ['make','limit','dev']},driver=sha(HERE/'port_layer.py'))
        if met.exists():
            stored=json.loads(met.read_text());assert table==stored['settings']
            out=stored['out'];t=stored['track']
        else:
            start=time.perf_counter();p=example(c)
            t,o,cs,(x,u)=solve(p,cpu,g,reps=a.steps,step=a.step,mul=a.mul,tau=a.tau,smooth=a.smooth,block=a.block)
            cert=met.with_suffix('.npz');np.savez_compressed(cert,**cs)
            data=met.with_suffix('.stat.npz');np.savez_compressed(data,x=x,mu=u)
            out=dict(case=c,orig=t[0]['gap'],ref=p.score,final=t[-1]['gap'],best=min(r['gap'] for r in t),**o,sha=sha(cert),modelsha=sha(data),wall=time.perf_counter()-start)
            t=[{k:float(v) if isinstance(v,np.generic) else v for k,v in e.items()} for e in t]
            dump(met,dict(settings=table,out=out,track=t))
        print(c,*(round(out[k],5) for k in ['orig','final','gap','wall']),*(round(t[-1][k],5) for k in ['orientation','occupancy']),flush=True)
        rows+=t;summary.append(out)
        write(HERE/'evidence'/(a.label+'-track.csv'),rows)
        write(HERE/'evidence'/(a.label+'-best.csv'),summary)
    g.close()
if __name__=='__main__':main()
