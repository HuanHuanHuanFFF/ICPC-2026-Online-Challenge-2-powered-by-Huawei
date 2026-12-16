"""Offline decomposition of directed position hints and pure step-length friction."""
from oracle_guidance import *
SUB=WORK/'guide_mean'
def material(start,count):
    SUB.mkdir(exist_ok=True)
    by={(r['case'],r['version'],r['seed']):r for r in load('ref')}
    for case,*_ in list(spec('dev'))[start:start+count]:
        def ranks(r,at=None):
            if at is None:order=r['order']
            else:
                arr=records(r);idx=arr['t'].searchsorted(at,side='right')-1;assert idx>=0
                order=arr['a'][idx]
            return 1+np.argsort(order)
        short=[by[case,'AL262',SEED[i]] for i in [0,1,3,4,5]]
        long=[by[case,v,L0] for v in BASE]
        average=lambda rs,t=None:np.rint(np.mean([ranks(r,t) for r in rs],axis=0)).astype(int)
        matrix=[ranks(long[0]),average(long),ranks(short[0]),average(short),average(short,1.),average(short,.44),ranks(short[0],.44)]
        f=SUB/(case+'.rank')
        raw=('\n'.join(' '.join(map(str,a)) for a in matrix)+'\n').encode()
        if f.exists():assert f.read_bytes()==raw
        else:f.write_bytes(raw)
def source_b():
    s=oracle_src()
    s=s[:s.index('void read0(){')]+r'''
void read0(){
    auto file=fopen(getenv("OFF_GUIDE"),"r");if(!file)abort();
    for(int k=1;k<=7;k++)for(int i=1;i<=n;i++){
        int a=-1;if(fscanf(file,"%d",&a)!=1||a<1||a>n)abort();
        if(mode==k||(mode==10&&k==1))guide[i]=a;
    }
    fclose(file);
}
''' +s[s.index('inline double tilt'):]
    s=one(s,'return clamp(scale*t,-.95*edgeScale,.95*edgeScale);',r'''
    double loss=.5*((b-a)*(d-b)*(d-b)+(c-b)*(d-c-b+a)*(d-c-b+a)+(d-c)*(c-a)*(c-a));
    double v=mode==9?-loss:mode==10?t+loss:mode==11?loss:t;
    return clamp(scale*v,-.95*edgeScale,.95*edgeScale);''')
    s=one(s,'if(mode==9){','if(mode==8){')
    s=one(s,'if(mode>=1&&mode<=4){bonus=int((mode<=2?.22:.45)*edgeScale);bias(bonus);}','')
    s=one(s,'if(mode>=5)scale=edgeScale*(mode==8?.0006:.00016)','if(mode)scale=edgeScale*.0006')
    return s
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--label',default='r15b');p.add_argument('--until');p.add_argument('--save',type=Path)
    p.add_argument('--slots',type=int,default=3)
    a=p.parse_args()
    if a.make:aliases('R15B',source_b(),range(12))
    if a.run:
        material(16,16)
        jobs=design([f'R15B_{i}' for i in range(12)],'dev',16,16,2.2,[6,7])
        execute(a.label,jobs,a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,False,dict(OFF_GUIDE='build/cf2291/offline5h/guide_mean/%CASE%.rank'))
    analyze(a.label,a.save)
