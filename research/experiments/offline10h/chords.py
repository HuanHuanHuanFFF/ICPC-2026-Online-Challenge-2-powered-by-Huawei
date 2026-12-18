"""T45. Independent checks of the hard-budget four-cut query and measurements."""
from junction import *
import triad
BASE=WORK/'chords';BASE.mkdir(exist_ok=True)
def source():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'chords.hpp').read_text()+'\n'+s[j:]
    return s+r'''
    int jobs;rd(&jobs,1);
    using namespace Chords;
    while(jobs--){
        int a,b,mode;rd(&a,1);rd(&b,1);rd(&mode,1);
        Solution v;auto t=tick();warm(order[a].data());
        optimize(b,mode,v);
        printf("%d %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %d %d %d %d %d %d %lld %.14f",
           a,b,tick()-t,calls,leaves,visited,admissible,qualified,profitable,bound0,pivots,loop0,winner[0],winner[1],winner[2],winner[3],v.g,v.e,v.cost,v.val);
        for(int j=1;j<=n;j++)printf(" %d",v.plan[j]);puts("");
    }
}
'''
def make():
    s=source();return compile_cpp('chords',s,('T45',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
FIELDS='i axis ns calls buckets visited allowed rounded pos bound pivots literal a b c d'.split()
def query(z,a,axes,label,check0=False,timeout=300):
    f=BASE/(label+'.bin');binfile(z,a,[],f)
    jobs=[(i,k,int(check0)) for i in range(len(a)) for k in axes]
    with f.open('r+b') as output:
        output.seek(-4,2);np.array([len(jobs)],'i4').tofile(output);np.array(jobs,'i4').tofile(output)
    t,o,e=invoke([BIN/'chords.exe'],f,timeout=timeout)
    assert t['exit']==0,(f,t,e)
    ans=[];d={}
    for (i,k,_),r in zip(jobs,o.decode().splitlines(),strict=True):
        v=r.split();assert [i,k]==list(map(int,v[:2]))
        row=dict(zip(FIELDS,map(int,v[:16]),strict=True))
        y=list(map(int,v[20:]));w=sol(z,y)
        assert w and w[2]<=z.B and w[:3]==tuple(map(int,v[16:19])) and abs(w[-1]-float(v[19]))<1.e-9
        s=sol(z,a[i])[-1];x=a[i];u,l,h,j=[row[k] for k in ['a','b','c','d']]
        assert y==x[:u]+x[h:j]+x[l:h]+x[u:l]+x[j:]
        assert w[-1]+1.e-9>=s
        row.update(root=s,score=w[-1],gain=w[-1]-s,order=y,total=math.comb(z.n+1,4))
        key=(row['pos'],round(row['score'],9))
        if i in d:assert d[i]==key
        d[i]=key;ans.append(row)
    return ans,t
def tiny():
    rng=np.random.default_rng(5139832);r=random.Random(6161366);rows=[]
    for n in [3,4,5,6,7,8,10,12,13,16,20,24,33,45]:
        for k in range(12):
            old=r.sample(range(1,n+1),n);ix=np.argsort(old)
            edges=np.array(old)[np.argwhere(np.triu(rng.random((n,n))<(.036*(k%6)),1))]-1
            z=SimpleNamespace(n=n,Q=1200*n,L=188651,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
               s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=edges,
               windows=np.array([(0,n-1) if k%2==0 else (r.randint(0,t),r.randint(t,n-1)) for t in ix]))
            if k==1:z.o[:]=0
            if k==2:z.p[:]=10000;z.o[:]=50000
            if k==3:
                z.Q=1;z.s[np.array(old[:-1])-1,np.array(old[1:])-1]=0
            if k==4:z.r[:]=0;z.s[:]=900
            if k>=5:z.B=sol(z,old)[2]
            v,t=query(z,[old],[0,1,2],'micro',True)
            d=v[0];rows.append(dict(n=n,trial=k,total=d['total'],legal=d['literal'],valid_pos=d['pos'],gain=d['gain'],**{'leaf'+str(i):x['visited'] for i,x in enumerate(v)}))
        print(n,len(rows),sum(x['total'] for x in rows),flush=True)
    write(HERE/'evidence/chord-tiny.csv',rows)
def runexp(label,group,kind,axes,count):
    rows=[];best=[];times=[]
    for name in group:
        if memory()<2070:print('drain',memory());break
        z,h,a,tags=triad.subset(name,kind,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info('chords')['source_sha'],axes=axes,orders=build.sha(np.array(a,'i4').tobytes()))
        f=BASE/(label+'_'+name+'.json')
        if not f.exists():
            obs,t=query(z,a,axes,label);dump(f,dict(spec=spec,rows=obs,t=t))
        q=json.loads(f.read_text());assert q['spec']==spec
        obs=q['rows'];t=q['t'];times.append(dict(case=name,**t))
        top=max(obs,key=lambda r:r['score'])
        for y in obs:
            k,lag,gain=tags[y['i']]
            rows.append(dict(case=name,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
        if top['gain']>1.e-10:best.append(dict(case=name,input_sha=h,source=kind,key=tags[top['i']][0],score=top['score'],gain=top['gain'],order=' '.join(map(str,top['order']))))
        print(name,len(a),round(t['wall'],3),round(top['gain'],6),flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    for i in axes:
        a=[x for x in rows if x['axis']==i]
        print(i,len(a),sum(x['gain']>1.e-10 for x in a),sum(x['pos']>0 for x in a),sum(x['target']>0 and x['gain']>=x['target']-1.e-9 for x in a),*[round(np.mean([x[k] for x in a]),7) for k in ['gain','ns','visited']],max(x['ns'] for x in a),flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suite');a.add_argument('--label',default='t45');a.add_argument('--dev',default='0,1,2,3');a.add_argument('--axes',default='0');a.add_argument('--count',type=int,default=1000)
    p=a.parse_args()
    if p.make:make()
    if p.test:tiny()
    if p.suite:runexp(p.label,dev(*map(int,p.dev.split(','))),p.suite,list(map(int,p.axes.split(','))),p.count)
