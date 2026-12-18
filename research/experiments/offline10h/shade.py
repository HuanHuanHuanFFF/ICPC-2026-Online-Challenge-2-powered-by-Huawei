"""T13b. Paired path/assignment and anti-cycle terms, on an offline external table only."""
from bench10 import *
import woods
DEST=WORK/'shade';DEST.mkdir(exist_ok=True)
def table(c,spec=(.16,.30,0.)):
    t=time.perf_counter()
    a=woods.raw(c);n=a[0].n;w=woods.matrix(a,*spec);temp=spec[0]
    s,u,sd=woods.solve(w,steps=12,method='sink')
    # One normalized inverse in each direction from the same dual price.
    N=n+1
    def onetree(m):
        z,v,g,d,r,_=woods.tree(m,np.zeros(n),True)
        anti=np.zeros_like(m)
        # Extract the conditional no-cycle term independent of receiver scale.
        anti[:-1,:-1]=temp*np.log(np.clip(r,.002,1.))
        anti=np.where(m>0,anti,0.)
        return z,anti
    tr,ar=onetree(s);tc,ac=onetree(s.T)
    tc=tc.T;ac=ac.T
    def lp(x):return temp*np.log(x.clip(1e-13))
    valid=w>0
    # Remove the average constant on strong ports, to keep existing credit scale.
    def zero(x):
        return np.where(valid,x-np.sum(x*s)/s.sum(),0.)
    term=zero(lp(s)-lp(w))
    full=zero(lp(s)-a[3])
    forest=zero(.5*(lp(tr)+lp(tc))-lp(s))
    hazard=zero(.5*(ar+ac))
    odds=zero(-temp*np.log((1.-s).clip(.01)))
    over=zero(.5*(lp(tr)+lp(tc))-a[3])
    fmt=[np.zeros_like(w),term,full,forest,hazard,hazard+term,over,odds,forest,-forest,term]
    order=np.r_[n,0:n]
    if not np.isfinite(fmt).all():raise ValueError(c)
    mat=np.rint(np.clip(fmt,-2.,2.)*8192).astype('<i2')[:,order][:,:,order]
    # No precomputed schedule or reference outputs are read by the solver.
    tag=DEST/(c+'.bin');mat.tofile(tag)
    return dict(case=c,elapsed=time.perf_counter()-t,deg=sd[-1],tree=np.mean(abs(tr.sum(1)-1)),marginal=np.mean(abs(s-tr))*n,term=np.sum(s*abs(term))/s.sum(),forest=np.sum(s*abs(forest))/s.sum(),hazard=np.sum(s*abs(hazard))/s.sum(),sha=sha(tag))
def src():
    s=one(al(),'void chained(double end){',r'''
namespace Shadow{
 int mode;
 void patch(){
    auto fd=fopen(getenv("SHADOW"),"rb");if(!fd)abort();
    if(fseek(fd,long(2*mode*(n+1)*(n+1)),SEEK_SET))abort();
    double alpha=mode==10?-.7:mode==3?.7:mode>=8?2.4:mode==4?1.5:mode==7?1.:.7;
    for(int i=0;i<=n;i++){
        short row[N];
        if(fread(row,2,n+1,fd)!=size_t(n+1))abort();
        for(int j=0;j<=n;j++)W[i][j]+=int(round(alpha*edgeScale/8192*row[j]));
    }
    fclose(fd);
 }
}
void chained(double end){''')
    s=one(s,'initW();Learn::init();','initW();Shadow::patch();Learn::init();')
    return harness(s,'Shadow')
def main():
    arg=argparse.ArgumentParser()
    for flag in ['make','table','run']:arg.add_argument('--'+flag,action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--dev',default='0');arg.add_argument('--label',default='t13b')
    arg.add_argument('--seconds',type=float,default=2.2);arg.add_argument('--variants',default=','.join(map(str,range(11))))
    opt=arg.parse_args()
    group=dev(*map(int,opt.dev.split(',')))
    if opt.make:modes('T13B',src(),range(11))
    if opt.table:
        rr=[table(c) for c in group]
        write(HERE/'evidence'/(opt.label+'-tables.csv'),rr)
        print({k:statistics.mean(r[k] for r in rr) for k in list(rr[0])[1:-1]},flush=True)
    if opt.run:
        jobs=panel(['T13B_'+v for v in opt.variants.split(',')],group,opt.seconds,[715144127,14966591] if opt.label=='t13b' else [197593337,433509739])
        execute(opt.label,jobs,opt.slots,extra=dict(SHADOW='build/cf2291/offline10h/shade/%CASE%.bin'))
        report(opt.label,'T13B_0',True)
if __name__=='__main__':main()
