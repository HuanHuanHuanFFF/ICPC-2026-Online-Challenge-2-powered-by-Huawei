"""Offline information experiment only. No path or hints from here enter a release."""
from trial import *
DIR=WORK/'guides'
S0=SEED[0];L0=SEED[7]
def refs():
    return {(r['case'],r['seed']):r for r in load('ref') if r['version']=='AL262'}
def materialize(start,count):
    DIR.mkdir(exist_ok=True,parents=True)
    data=refs()
    for c,*_ in list(spec('dev'))[start:start+count]:
        a=data[c,S0];b=data[c,L0]
        assert a['input_sha']==b['input_sha']==sha(casefile(c))
        support=arc_counts([data[c,j]['order'] for j in [SEED[k] for k in [0,1,3,4,5]]])
        short=a['order'];long=b['order']
        freq=[support[i-1,j-1] for i,j in zip(long,long[1:])]
        bits=[0]*(len(long)-1)
        for k in random.Random(871967).sample(range(len(bits)),len(bits)//4):bits[k]=1
        sequence=[short,long,freq,bits]
        dest=DIR/(c+'.guide')
        payload=('\n'.join(' '.join(map(str,q)) for q in sequence)+'\n').encode()
        if dest.exists():assert dest.read_bytes()==payload
        else:dest.write_bytes(payload)
def oracle_src():
    s=one(al(),'int ix[N],po[N]',r'''
namespace ExternalGuide {
int mode,guide[N],pref[N],adj[N];
int bonus;
double scale;
void read0(){
    int a[2][N],f[N],b[N];auto fp=fopen(getenv("OFF_GUIDE"),"r");if(!fp)abort();
    for(int j=0;j<=1;j++)for(int i=1;i<=n;i++)if(fscanf(fp,"%d",&a[j][i])!=1)abort();
    for(int i=1;i<n;i++)if(fscanf(fp,"%d",f+i)!=1)abort();
    for(int i=1;i<n;i++)if(fscanf(fp,"%d",b+i)!=1)abort();
    fclose(fp);
    int *z=a[(mode==2||mode==7)?0:1];
    for(int i=1;i<=n;i++){
        int x=z[i];
        if(mode>=5&&mode<=8)guide[x]=mode==5?((i-1)/32)*32+16:i;
        if(i<n&&mode>=1&&mode<=4&&(mode!=3||b[i])&&(mode!=4||!f[i]))adj[x]=z[i+1];
    }
}
inline double tilt(int a,int b,int c,int d){
    if(scale==0)return 0;
    int t=(pref[b]-pref[a])*(d-b)+(pref[c]-pref[b])*(d-c-b+a)-(pref[d]-pref[c])*(c-a);
    return clamp(scale*t,-.95*edgeScale,.95*edgeScale);
}
}
int ix[N],po[N]'''.replace('namespace ExternalGuide {','extern double edgeScale;\nnamespace ExternalGuide {'))
    s=one(s,'ix[x]=i;po[i]=','ix[x]=i;ExternalGuide::pref[i]=ExternalGuide::pref[i-1]+ExternalGuide::guide[x];po[i]=')
    s=one(s,'int u=po[b],v=pp[b];','int u=po[b],v=pp[b],g0=ExternalGuide::pref[b];')
    s=one(s,'po[k]+=u;pp[k]+=v;','po[k]+=u;pp[k]+=v;ExternalGuide::pref[k]+=ExternalGuide::pref[b]-g0;')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);',
            'h+=ExternalGuide::tilt(a,b,b,d);if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);')
    s=one(s,'if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);',
            'h+=ExternalGuide::tilt(i-1,i,j-1,j);if(paid>=0)h-=Ledger::toll[paid]*edgeScale;if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);')
    s=one(s,'if(rescue){++rok;',r'''z+=D>0?ExternalGuide::tilt(a,b,c,d):ExternalGuide::tilt(n-d,n-c,n-b,n-a);
       if(rescue){++rok;''')
    s=one(s,'void chained(double end){',r'''namespace ExternalGuide {
void bias(int d){
    for(int x=1;x<=n;x++)if(int y=adj[x]){W[x][y]+=d;Learn::prior[x][y]+=d;}
    for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
}
void enter(){
    if(mode==9){
        for(int i=1;i<=n;i++)guide[cur.a[i]]=i;
        reset();
    }
    if(mode>=1&&mode<=4){bonus=int((mode<=2?.22:.45)*edgeScale);bias(bonus);}
}
void tick(double f){
    if(bonus&&f>.78){bias(-bonus);bonus=0;}
    if(mode>=5)scale=edgeScale*(mode==8?.0006:.00016)*clamp((.78-f)*4.,0.,1.);
}
}
void chained(double end){''')
    s=one(s,'initW();Learn::init();','initW();Learn::init();ExternalGuide::enter();')
    s=one(s,'Flux::capture(progress);','ExternalGuide::tick(progress);Flux::capture(progress);')
    s=one(s,'read();cheap.c=1LL<<62;','read();ExternalGuide::read0();cheap.c=1LL<<62;')
    return add_mode(s,'ExternalGuide')
def analyze(label,save=None):
    by=refs()
    data=load(label)
    base={(r['case'],r['seed']):r for r in data if r['version'].endswith('_0')}
    out=[]
    for r in data:
        c=r['case'];k=c,r['seed']
        if k not in base:continue
        a=base[k];b=by[c,L0];s=by[c,S0]
        assert b['input_sha']==s['input_sha']==a['input_sha']==r['input_sha']
        q=shape(r['order'],b['order']);p0=shape(a['order'],b['order'])
        t=shape(r['order'],s['order'])
        out.append(dict(case=c,seed=r['seed'],version=r['version'],base=a['score'],score=r['score'],gain=r['score']-a['score'],
                        long_gap=b['score']-a['score'],short_gap=s['score']-a['score'],short_common=t['common'],
                        long_common=q['common'],extra=q['common']-p0['common'],foot=q['foot'],foot_delta=q['foot']-p0['foot'],
                        work=r['steps']/a['steps']))
    for v in sorted(set(x['version'] for x in out)):
        h=[r for r in out if r['version']==v];x=graph_means(h,'gain')
        print(v,len(h),float(x.mean()).__round__(5),np.round(bootstrap(x),5),sum(x>0),
              ' '.join(f'{k} {np.mean([r[k] for r in h]):.4f}' for k in ['short_common','long_common','extra','foot_delta','work']))
    if save:table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--until');p.add_argument('--label',default='r15');p.add_argument('--start',type=int,default=0)
    p.add_argument('--count',type=int,default=16);p.add_argument('--slots',type=int,default=3);p.add_argument('--time',type=float,default=2.2)
    p.add_argument('--save',type=Path);p.add_argument('--indices',default='4,5')
    opt=p.parse_args()
    if opt.make:aliases('R15',oracle_src(),range(10))
    if opt.run:
        materialize(opt.start,opt.count)
        jobs=design([f'R15_{i}' for i in range(10)],'dev',opt.start,opt.count,opt.time,list(map(int,opt.indices.split(','))))
        execute(opt.label,jobs,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,False,
                dict(OFF_GUIDE='build/cf2291/offline5h/guides/%CASE%.guide'))
    analyze(opt.label,opt.save)
