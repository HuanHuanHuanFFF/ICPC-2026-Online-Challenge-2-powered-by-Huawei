"""T43. Long runs from a frozen frontier. Not valid for submission."""
from bench10 import *
import elite,odds,check
def source():
    s=elite.source()
    s=one(s,'mode==2?.57:','(mode==2||mode==8)?.57:')
    trace=r'''
namespace Rich{
FILE *out;
int count;
void emit(){
    if(!out){
        char file[512];
        if(snprintf(file,sizeof file,"%s-%s.txt",getenv("RICH_DUMP"),getenv("OFF_VARIANT"))>=int(sizeof file))abort();
        out=fopen(file,"w");if(!out)abort();
    }
    ++count;
    fprintf(out,"%.6f %lld %d %d",cpu(),best.c,best.g,best.e);
    for(int t=1;t<=n;t++)fprintf(out," %d",best.a[t]);
    fputc('\n',out);if(count%8==1)fflush(out);
}
}
'''
    s=one(s,'void retain(){',trace+'\nvoid retain(){')
    s=one(s,'best=cur;bestVal=v;','best=cur;bestVal=v;Rich::emit();')
    s=one(s,'best=trial;bestVal=trial.value();','best=trial;bestVal=trial.value();Rich::emit();')
    s=one(s,'void chained(double end){',odds.calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\nvoid chained(double end){')
    s=one(s,'fluxCredit();Learn::init();','fluxCredit();if(Motion::mode==8){Odds::mode=4;Odds::patch();}Learn::init();')
    s=one(s,'read();Motion::root();','read();Motion::root();Rich::emit();')
    return one(s,'auto& res=feasible?best:cheap;',r'''if(fclose(Rich::out))abort();
    fprintf(stderr,"RICH %d %.7f\n",Rich::count,Odds::sec);
    auto& res=feasible?best:cheap;''')
def start(group,label):
    p=HERE/'evidence/front2-valid.csv'
    fixed=read(p)
    roots={r['case']:list(map(int,r['order'].split())) for r in fixed}
    assert all(x['verdict']=='valid' and x['input_sha']==sha(check.loc(x['case'])) for x in fixed)
    return elite.material(group,roots,label)
def verify(label,ref):
    rows=[];all0=[];meta=[];path=elite.DIR/label
    for j in load(label):
        c=j['case'];z,h=run.readcase(c);assert h==j['input_sha']
        log=path/(c+'-'+j['version']+'.txt')
        tr=np.loadtxt(log,dtype=float,ndmin=2)
        t=tr[:,0];orders=tr[:,4:].astype(int)
        assert np.all(np.diff(t)>=0) and len(orders)>0 and orders[-1].tolist()==j['order']
        r=orders-1
        assert np.all(np.sort(r,axis=1)==np.arange(z.n))
        rank=np.argsort(r)
        assert np.all(rank>=z.windows[:,0]) and np.all(rank<=z.windows[:,1])
        for u,v in z.edges:assert np.all(rank[:,u]<rank[:,v])
        C=((z.L+z.o[r].cumsum(1)-z.o[r])*z.p[r]+z.o[r]*z.q[r]).sum(1)
        G=z.Q+z.s[r[:,:-1],r[:,1:]].sum(1);E0=z.r[r[:,:-1],r[:,1:]].sum(1)
        assert np.all(C<=z.B) and np.all(tr[:,1:4]==np.column_stack((C,G,E0)))
        F=100*G/(z.Q+100000.*(z.n-1))*np.exp(-C/z.B-2.e-6*E0)
        assert abs(F[0]-ref[c])<1.e-8 and abs(F[-1]-j['score'])<1.e-8 and np.all(np.diff(F)>-1.e-10)
        r0=dict(case=c,version=j['version'],seconds=j['seconds'],seed=j['seed'],root=ref[c],score=j['score'],gain=j['score']-ref[c],
                events=len(tr)-1,first=t[1] if len(t)>1 else None,last=t[-1],max_wait=max(np.diff(t),default=0.),
                cpu=j['cpu'],wall=j['wall'],peak_ws=j['peak_ws'],order=' '.join(map(str,j['order'])),input_sha=h,source_sha=j['source_sha'],trace_sha=sha(log))
        rows.append(r0)
        for i in range(1,len(t)):
            all0.append(dict(case=c,version=j['version'],i=i,time=t[i],gap=t[i]-t[i-1],score=F[i],delta=F[i]-F[i-1],g=G[i],risk=E0[i],cost=C[i]))
    if rows:write(HERE/'evidence'/(label+'-final.csv'),rows)
    if all0:write(WORK/(label+'-changes.csv'),all0)
    for k in sorted({x['version'] for x in rows}):
        d=[x for x in rows if x['version']==k]
        print(k,len(d),sum(x['gain']>1.e-9 for x in d),sum(x['gain'] for x in d),sum(x['events'] for x in d),max(x['max_wait'] for x in d))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--dev',default='3');p.add_argument('--label',default='t43');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=120);p.add_argument('--seed',type=int,default=734819641341)
    p.add_argument('--variants',default='2,8');p.add_argument('--count',type=int,default=64)
    a=p.parse_args()
    if a.make:modes('T43',source(),[2,8])
    group=dev(*map(int,a.dev.split(',')))[:a.count]
    ref=start(group,a.label)
    if a.run:
        names=['T43_'+v for v in a.variants.split(',')]
        jobs=panel(names,group,a.seconds,[a.seed])
        tag='build/cf2291/offline10h/elite/'+a.label+'/%CASE%'
        execute(a.label,jobs,a.slots,extra=dict(ELITE=tag+'.txt',RICH_DUMP=tag))
    verify(a.label,ref)
