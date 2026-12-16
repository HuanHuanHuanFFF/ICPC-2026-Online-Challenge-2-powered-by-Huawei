"""T08. How much of rank advice is just group membership? All arms are probes."""
from bench10 import *
import motion,moments
GUIDE=WORK/'groups'
def archived(c,seconds,index):
    f=CACHE/'runs'/'ref'/(run.key(('AL262',c,seconds,run.SEED[index]))+'.json')
    j=json.loads(f.read_text());assert j['input_sha']==sha(CACHE/'cases'/(c+'.in')) and j['status']=='ok'
    return np.array(j['order'])-1
def grouped(order,mu,b,med=False):
    # The group number is never encoded; only the set it identifies determines this mean.
    y=mu.copy()
    for i in range(0,len(mu),b):
        x=order[i:i+b];y[x]=np.median(mu[x]) if med else np.mean(mu[x])
    return y
def vectors(c):
    import calibration
    w=json.loads((CACHE/'moments'/'weights.json').read_text())
    mu=moments.predict_m(c,w)['rich']
    order=archived(c,100,7);short=archived(c,5,0);n=len(order)
    goal=np.argsort(order)+1
    rand=np.random.default_rng(2718329+n)
    p=rand.random(n)
    z=rand.integers(-16,17,size=n)
    warm=run.loadtrace((CACHE/'runs'/'ref'/(run.key(('AL262',c,5,run.SEED[0]))+'.trz')).read_bytes(),n)
    s=warm['a'][warm['t'].searchsorted(.44,side='right')-1].astype(int)-1
    assert sorted(s)==list(range(n))
    guides=[
        np.zeros(n),goal,mu,
        grouped(order,mu,2),grouped(order,mu,4),grouped(order,mu,8),
        grouped(order,mu,16),grouped(order,mu,32),grouped(order,mu,16,True),
        grouped(short,mu,16),grouped(s,mu,16),grouped(np.argsort(mu),mu,16),
        (goal-1)//16*16+8,np.where(p<.25,goal,mu),np.where(p<.5,goal,mu),.5*goal+.5*mu,mu+z
    ]
    return order,np.rint(guides).astype(int)
def prep(group,label):
    GUIDE.mkdir(exist_ok=True)
    diag=[]
    for c in group:
        order,v=vectors(c)
        f=GUIDE/(c+'.tsv')
        text='\n'.join(' '.join(map(str,x)) for x in v)+'\n'
        if f.exists():assert f.read_text()==text
        else:f.write_text(text)
        for i,mu in enumerate(v):
            q=mu[order];d=q-np.arange(1,len(order)+1)
            diag.append(dict(case=c,mode=i,mae=np.abs(d).mean(),rmse=np.sqrt(np.mean(d*d)),edge=np.abs(np.diff(q)).mean(),noise=np.std(np.diff(q)),sha=sha(f)))
    write(HERE/'evidence'/(label+'-hints.csv'),diag)
def source():
    x=r'''
namespace Motion{
int mode,guide[N],pref[N];
double scale;
inline double tilt(int a,int b,int c,int d){
    if(!scale)return 0.;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(scale*t,-.95*edgeScale,.95*edgeScale);
}
inline void tick(double f){
   scale=mode?.0006*edgeScale*clamp((.78-f)*4.,0.,1.):0.;
}
void read(){
  auto file=fopen(getenv("GROUPS"),"r");if(!file)abort();
  for(int k=0;k<=mode;k++)for(int i=1;i<=n;i++)if(fscanf(file,"%d",&guide[i])!=1)abort();
  fclose(file);
}
}'''
    s=motion.add_motion(al(),x)
    s=one(s,'read();cheap.c=1LL<<62;','read();Motion::read();cheap.c=1LL<<62;')
    return harness(s,'Motion')
if __name__=='__main__':
    arg=argparse.ArgumentParser()
    arg.add_argument('--make',action='store_true');arg.add_argument('--run',action='store_true')
    arg.add_argument('--slots',type=int,default=3);arg.add_argument('--label',default='t08')
    arg.add_argument('--dev',default='3');arg.add_argument('--variants',default=','.join(map(str,range(17))))
    arg.add_argument('--seconds',type=float,default=2.2)
    opt=arg.parse_args()
    if opt.make:modes('T08',source(),range(17))
    if opt.run:
        group=dev(*map(int,opt.dev.split(',')));prep(group,opt.label)
        jobs=panel(['T08_'+v for v in opt.variants.split(',')],group,opt.seconds,[742672729,232174183])
        execute(opt.label,jobs,opt.slots,extra=dict(GROUPS='build/cf2291/offline10h/groups/%CASE%.tsv'))
        report(opt.label,'T08_0',True)
