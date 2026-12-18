"""T71. Soft new-connection hints from independent historical answers, no future target."""
from junction import *
from bench10 import *
import elite
PATH=WORK/'bundles';PATH.mkdir(exist_ok=True)
FILE='build/cf2291/offline10h/bundles/%CASE%.txt'
def source():
    s=elite.source()
    s=one(s,'read();Motion::root();','read();Motion::root();Motion::offset=.57;')
    s=one(s,'Motion::tick(progress);Flux::capture(progress);','Flux::capture(progress);')
    h=(HERE/'circulation.hpp').read_text()+r'''
namespace StartBundle {
int votes[N][N],total,unique,distinct;
void apply(){
    using namespace Bundle;
    int m=Motion::mode;if(!m)return;
    int hist[K][N],k,seq[N]={},which[96];
    FILE *f=fopen(getenv("ELITE"),"r");if(!f)abort();
    for(int r=0;r<2;r++)for(int j=1;j<=n;j++)if(fscanf(f,"%d",&seq[j])!=1)abort();
    if(fscanf(f,"%d",&k)!=1||k>K)abort();
    for(int r=0;r<k;r++){
        for(int j=1;j<=n;j++)if(fscanf(f,"%d",&seq[j])!=1)abort();
        packet(hist[r],seq);
    }
    fclose(f);
    pool.stream=seed^0x533834c3fc5f60b3ULL;
    pool.make(cur.a,m==14?1:m==13?5:k,hist);
    total=pool.count;
    int form=m<=12?(m-1)%4+1:m==14?3:4;
    int used=pool.draw(which,64,m==15?16:8,form);
    double bonus=m<=4?.15:m<=8?.34:m<=12?.5:m==16?-.15:m==17?0.:.34;
    int unit=lround(bonus*edgeScale);uint64_t bitset0[N]={};
    for(int j=0;j<used;j++){
        auto &e=pool.item[which[j]];
        ++distinct;
        int prior=votes[e.x][e.y]++;
        unique+=!prior;
        if(m>=9&&m<=12&&prior)continue;
        W[e.x][e.y]+=unit;
    }
}
}
'''
    s=one(s,'void chained(double end){',h+'\nvoid chained(double end){')
    s=one(s,'fluxCredit();Learn::init();','fluxCredit();StartBundle::apply();Learn::init();')
    return one(s,'fprintf(stderr,"Seed ',r'''fprintf(stderr,"Bundle %d %d %d\n",StartBundle::total,StartBundle::unique,StartBundle::distinct);
    fprintf(stderr,"Seed ''')
def prepare():
    root={x['case']:x for x in read(HERE/'evidence/front2-valid.csv')}
    data=list(map(json.loads,(HERE/'evidence/t59-proof.jsonl').read_text().splitlines()))
    references={};pairs=[]
    for c in sorted({x['case'] for x in data}):
        z,h=run.readcase(c);a=list(map(int,root[c]['order'].split()))
        q=[y['target'] for y in data if y['case']==c]
        old=sol(z,a)[-1];goal=max(sol(z,u)[-1] for u in q)
        others=[]
        for i in [3,1,4,0,5,7]:
            file=CACHE/'runs/ref'/(run.key(('AL262',c,100 if i==7 else 5,run.SEED[i]))+'.json')
            r=json.loads(file.read_text());assert r['input_sha']==h
            b=r['order'];v=sol(z,b);assert v[2]<=z.B and abs(v[-1]-r['score'])<1.e-9
            others.append(b)
        text=' '.join(map(str,a+a+[len(others)]+sum(others,[])))+'\n'
        f=PATH/(c+'.txt')
        if f.exists():assert f.read_text()==text
        else:f.write_text(text,newline='\n')
        A=arcs(np.array([a]))[0];B=arcs(np.array(others))
        references[c]=(old,goal)
        for y in data:
            if y['case']!=c:continue
            C=arcs(np.array([y['target']]))[0];move=(A!=C)
            assert y['input']==h and a==y['root']
            pairs.append(dict(case=c,tag=y['tag'],input_sha=h,pool_sha=sha(f),goal=sol(z,y['target'])[-1],old=old,new=int(move.sum()),
                alternatives=int(np.sum(B!=A)),covered=int(np.sum(np.any(B==C,axis=0)&move)),count=int(np.sum((B==C)&move))))
    write(HERE/'evidence/t71-cover.csv',pairs)
    return references
def summary(label,ref):
    a=load(label);out=[]
    for v in sorted({x['version'] for x in a}):
        g=[x for x in a if x['version']==v];wins=hits=0;delta=0.
        for x in g:
            old,goal=ref[x['case']];assert x['status']=='ok' and x['score']>=old-1.e-8
            wins+=x['score']>old+1.e-9;hits+=x['score']>=goal-1.e-9;delta+=max(0.,x['score']-old)
        out.append(dict(v=v,n=len(g),wins=wins,hits=hits,delta=delta,avg=delta/len(g)))
    write(HERE/'evidence'/(label+'-summary.csv'),out)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','run','prepare']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--variants',default=','.join(map(str,range(18))));a.add_argument('--label',default='t71')
    a.add_argument('--slots',type=int,default=1);a.add_argument('--seconds',type=float,default=2.)
    p=a.parse_args()
    if p.make:modes('T71',source(),range(18))
    if p.prepare or p.run:ref=prepare()
    if p.run:
        names=['T71_'+k for k in p.variants.split(',')];jobs=panel(names,list(ref),p.seconds,[48245981,414643331])
        execute(p.label,jobs,p.slots,extra=dict(ELITE=FILE))
        report(p.label,'T71_0',True);summary(p.label,ref)
