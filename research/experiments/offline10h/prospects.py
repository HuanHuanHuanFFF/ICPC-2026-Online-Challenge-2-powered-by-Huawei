"""T70. Selection features with a strict history/label boundary."""
from junction import *
import odds
FD=WORK/'prospects';FD.mkdir(exist_ok=True)
FIELDS='raw mark old rare odds cone when distance pair moveX moveY hist last stable recent risk rank'.split()
FIELDS+=['%s%d'%(name,i) for i in range(3) for name in ['valid','mass','credit','bill','sigma']]
assert len(FIELDS)==32
def src():
    s=al();s=s[:s.index('int main(){')]
    h=odds.calendar()+'\n'+(HERE/'odds.hpp').read_text()+'\n'+(HERE/'switch_field.hpp').read_text()+'\n'+(HERE/'prospects.hpp').read_text()
    return s+h+r'''
int main(){
    read();double t=cpu();FILE* f=fopen(getenv("HISTORY"),"rb");assert(f);
    using namespace Prospect;
    auto rd=[&](int* a,int n){if(fread(a,4,n,f)!=size_t(n))abort();};
    rd(&Prospect::runs,1);int p[N]={};
    rd(cur.a+1,n);cur.assess();best=cheap=cur;bestVal=cur.value();feasible=true;
    for(int i=0;i<Prospect::runs;i++){rd(p+1,n);Prospect::add(i,p);}
    assert(fgetc(f)==EOF);fclose(f);Trim::run();reset();lists(Q+n*85000.);initW();
    auto t0=cpu();
    Prospect::init();auto t1=cpu();printf("%.7f %.7f",t0-t,t1-t0);
    for(int h=0;h<3;h++){
        auto t2=cpu();chart(h);printf(" %.7f %d",cpu()-t2,field.k);
    }
    auto tt=cpu();output();printf(" %.7f %d %.7f %d %d %lld\n",cpu()-tt,int(choices.size()),edgeScale,cur.g,cur.e,cur.c);
}
'''
def make():
    s=src();compile_cpp('prospects',s,('T70',build.sha(s.encode())),['-O2','-std=gnu++23'])
def base(c,z,point):
    k=3
    r=loadraw(c,5,k,z.n)
    if point=='root':idx=len(r)-1
    elif point=='first':idx=int(np.searchsorted(r['t'],1.40,side='right')-1)
    else:raise KeyError(point)
    assert idx>=0
    q=r['a'][:idx+1].astype(int)
    recent=q[max(0,len(q)-33):-1][::-1].tolist()
    return q[-1].tolist(),recent,float(r['t'][idx])
def loadrow(c,point):
    path=FD/(point+'-'+c+'.npz')
    d=np.load(path)
    return d['x'],d['y'],d['v'].astype(np.float64)
def extract(c,z,sha0,point):
    t=FD/(point+'-'+c);p=t.with_suffix('.npz');meta=t.with_suffix('.json')
    a,r,v=base(c,z,point)
    signature=dict(input=sha0,order=build.sha(np.asarray([a]+r,'i4').tobytes()),source=exe_info('prospects')['source_sha'])
    if not meta.exists():
        raw=t.with_suffix('.bin');hist=t.with_suffix('.old')
        with hist.open('wb') as file:
            np.array([len(r)],'i4').tofile(file);np.asarray([a]+r,'i4').tofile(file)
        t0,out,e=invoke([BIN/'prospects.exe'],run.inputfile(c),dict(HISTORY=str(hist),PROPOSALS=str(raw)),timeout=12)
        assert t0['exit']==0,(c,t0,e)
        b=out.decode().split()
        assert [int(z0) for z0 in b[-3:]]==list(sol(z,a)[:3])
        f=np.fromfile(raw,dtype=[('x','<i4'),('y','<i4'),('v','<f4',32)])
        x=f['x'];y=f['y'];F=f['v']
        assert np.isfinite(F).all() and np.all(x!=y)
        u=arcs(np.array([a]))[0];assert not np.any(u[x]==y)
        np.savez_compressed(p,x=x,y=y,v=F)
        stats=dict(zip('setup base chart0 m0 chart1 m1 chart2 m2 rank total scale'.split(),map(float,b[:-3]),strict=True))
        dump(meta,dict(token=signature,t=t0,stats=stats,saved=sha(p),n=len(f)))
    m=json.loads(meta.read_text());assert m['token']==signature and sha(p)==m['saved']
    return dict(case=c,point=point,obs=v,n=m['n'],old=len(r),**signature,**m['stats'],**m['t'])
def generate(groups,point,label):
    rows=[]
    for c in groups:
        if memory()<2130:print('drain');break
        z,h=run.readcase(c)
        x=extract(c,z,h,point);rows.append(x)
        print(c,point,x['n'],round(x['wall'],3),*[x['m'+str(i)] for i in range(3)],flush=True)
    if rows:write(HERE/'evidence'/(label+'-features.csv'),rows)
def lab(c,point):
    z,h=run.readcase(c);p,_,_=base(c,z,point)
    end=loadraw(c,5,3,z.n)['a'][-1].tolist()
    late=loadraw(c,100,7,z.n)['a'][-1].tolist()
    best=next(x for x in read(HERE/'evidence/front4-valid.csv') if x['case']==c)
    assert best['input_sha']==h
    last=list(map(int,best['order'].split()))
    words=arcs(np.array([p,end,late,last]))
    labels={k:a for k,a in zip(['self','long','elite'],words[1:]) if not (point=='root' and k=='self')}
    return words[0],labels
def scores(X):
    u=dict(zip(FIELDS,X.T));raw=u['raw'];w=u['mark'];p=u['odds'];h=u['when']
    base={'raw':raw,'mark':w,'over':w-u['old'],'rare':u['rare'],'odds':p,'cone':w+p-u['cone'],
          'blend':w+p-.10*h,'pair':u['pair'],'distance':w-.75*u['distance'],'past':w+.5*u['hist'],
          'move':w-.1*np.abs(u['moveX']-u['moveY']),'visited':u['hist']+.1*w,'rank':u['rank']+.05*w}
    for i in range(3):
        v=[u[k+str(i)] for k in ['valid','mass','credit','bill','sigma']]
        usable=v[0]>0
        base['all'+str(i)]=np.where(usable,v[2]+v[3],-100.)
        base['both'+str(i)]=np.where(usable,v[2]+v[3]+.45*w,-100.)
        base['guide'+str(i)]=w+p-.1*h+.16*v[3]
        base['stable'+str(i)]=w+p-.1*h+.07*(v[2]+v[3])-v[4]*.09
    return base
def report0(groups,point,label):
    rows=[]
    for c in groups:
        x,y,v=loadrow(c,point);old,targets=lab(c,point)
        a=scores(v)
        for key,values in a.items():
            for unseen in [0,1]:
                allowed=(v[:,11]<=0.) if unseen else np.ones(len(x),bool)
                if key.startswith(('all','both')):allowed&=values>-99
                elig=np.where(allowed)[0]
                k=min(len(elig),128)
                if not k:continue
                u=elig[np.argpartition(-values[elig],k-1)[:k]];u=u[np.argsort(-values[u],kind='stable')]
                for tx,goal in targets.items():
                    match=(goal[x]==y);h=match[u]
                    for k in [16,64,128]:
                        if k>len(u):continue
                        rows.append(dict(case=c,point=point,target=tx,method=key,fresh=unseen,k=k,n=int(allowed.sum()),needed=int((old!=goal).sum()),
                                 eligible=int(np.sum(match&allowed)),picked=int(h[:k].sum()),tails=len(set(x[u[:k]].tolist())),heads=len(set(y[u[:k]].tolist()))))
    write(WORK/(label+'-recall.csv'),rows);result=[]
    for idx in sorted({(x['target'],x['fresh'],x['method'],x['k']) for x in rows}):
        b=[x for x in rows if (x['target'],x['fresh'],x['method'],x['k'])==idx]
        result.append(dict(point=point,target=idx[0],fresh=idx[1],method=idx[2],k=idx[3],n=len(b),hits=sum(x['picked'] for x in b),avg=np.mean([x['picked'] for x in b]),eligible=sum(x['eligible'] for x in b),
                 unique_tail=np.mean([x['tails'] for x in b]),unique_head=np.mean([x['heads'] for x in b])))
    write(HERE/'evidence'/(label+'-summary.csv'),result)
    for target in sorted(set(x['target'] for x in result)):
        for f in [0,1]:
            g=sorted([x for x in result if x['fresh']==f and x['target']==target and x['k']==64],key=lambda q:-q['hits'])
            print(target,f,[(x['method'],x['hits']) for x in g[:5]],flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--generate',action='store_true')
    a.add_argument('--report',action='store_true');a.add_argument('--dev',default='0');a.add_argument('--points',default='first,root')
    a.add_argument('--label',default='t70');a.add_argument('--count',type=int,default=64)
    q=a.parse_args()
    if q.make:make()
    for p in q.points.split(','):
        g=dev(*map(int,q.dev.split(',')))[:q.count]
        if q.generate:generate(g,p,q.label+p)
        if q.report:report0(g,p,q.label+p)
