"""T47. Every split and every merge of its two contiguous increasing chains."""
from junction import *
import triad
BASE=WORK/'weave';BASE.mkdir(exist_ok=True)
def make():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'weave.hpp').read_text()+'\n'+s[j:]
    s+=r'''
    int brute;rd(&brute,1);
    using namespace Weave;
    for(int i=0;i<h;i++){
        Solution v;auto t=tick();warm(order[i].data());sweep(v,brute);
        printf("%d %lld %lld %lld %lld %d %d %d %d %d %d %d %d %lld %.14f",
            i,tick()-t,states,brutex,legalx,ups,accepted,wins,deep,choice,cutCount,v.g,v.e,v.cost,v.val);
        for(int k=1;k<=n;k++)printf(" %d",v.plan[k]);puts("");
    }
}
'''
    return compile_cpp('weave',s,('T47',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
FIELDS='i ns visited brute legal positive under wins deep split cuts'.split()
def query(z,a,label,check0=False):
    path=BASE/(label+'.bin');binfile(z,a,[],path)
    with path.open('r+b') as f:f.seek(-4,2);np.array([int(check0)],'i4').tofile(f)
    t,o,e=invoke([BIN/'weave.exe'],path,timeout=180)
    assert t['exit']==0,(t,e)
    ans=[]
    for i,r in zip(range(len(a)),o.decode().splitlines(),strict=True):
        v=r.split();assert int(v[0])==i
        row=dict(zip(FIELDS,map(int,v[:11]),strict=True))
        y=list(map(int,v[15:]));w=sol(z,y)
        assert w and w[2]<=z.B and w[:3]==tuple(map(int,v[11:14])) and abs(w[-1]-float(v[14]))<1.e-9
        x=a[i];s=sol(z,x)[-1];m=row['split'];ix=set(x[:m])
        assert [u for u in y if u in ix]==x[:m] and [u for u in y if u not in ix]==x[m:]
        p,q=arcs(np.stack([x,y]));assert row['cuts']==np.sum(p!=q)
        assert w[-1]>=s-1.e-10
        row.update(root=s,score=w[-1],gain=w[-1]-s,order=y,total=2**z.n-z.n-1)
        ans.append(row)
    return ans,t
def tiny():
    rng=np.random.default_rng(562246);r=random.Random(135377);rows=[]
    for n in [2,3,4,5,6,8,9,12,14,16,18]:
        for k in range(12):
            old=r.sample(range(1,n+1),n);ix=np.argsort(old)
            edges=np.array(old)[np.argwhere(np.triu(rng.random((n,n))<(.046*(k%6)),1))]-1
            z=SimpleNamespace(n=n,Q=270*n,L=8733,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
               s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=edges,
               windows=np.array([(0,n-1) if k%2==0 else (r.randint(0,t),r.randint(t,n-1)) for t in ix]))
            if k==1:z.o[:]=0
            if k==2:z.p[:]=10000;z.o[:]=50000
            if k==3:z.Q=1;z.s[np.array(old[:-1])-1,np.array(old[1:])-1]=0
            if k==4:z.r[:]=0;z.s[:]=10000
            if k>=5:z.B=sol(z,old)[2]
            v,t=query(z,[old],'micro',True);x=v[0];assert x['brute']==2**n-2
            rows.append(dict(n=n,trial=k,**{u:y for u,y in x.items() if u!='order'}))
        print(n,len(rows),sum(x['brute'] for x in rows),flush=True)
    write(HERE/'evidence/weave-tiny.csv',rows)
def real(label,suite,group,count):
    rows=[];best=[];times=[]
    for c in group:
        if memory()<1950:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info('weave')['source_sha'],orders=build.sha(np.array(a,'i4').tobytes()))
        path=BASE/(label+'_'+c+'.json')
        if not path.exists():
            obs,t=query(z,a,label);dump(path,dict(spec=spec,rows=obs,t=t))
        q=json.loads(path.read_text());assert q['spec']==spec
        obs=q['rows'];t=q['t'];times.append(dict(case=c,**t))
        for y in obs:
            k,lag,gain=tags[y['i']]
            rows.append(dict(case=c,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
            if y['gain']>1.e-10:best.append(dict(case=c,input_sha=h,source=suite,key=k,score=y['score'],gain=y['gain'],order=' '.join(map(str,y['order']))))
        print(c,len(a),round(t['wall'],3),round(max(x['gain'] for x in obs),6),flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    print(label,len(rows),sum(x['gain']>1.e-10 for x in rows),sum(x['positive']>0 for x in rows),sum(x['target']>0 and x['gain']>=x['target']-1.e-9 for x in rows),*[round(np.mean([x[k] for x in rows]),7) for k in ['gain','ns','visited']],max(x['ns'] for x in rows),flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suites',default='');a.add_argument('--label',default='t47');a.add_argument('--dev',default='0,1,2,3');a.add_argument('--count',type=int,default=1000)
    p=a.parse_args()
    if p.make:make()
    if p.test:tiny()
    for mode in p.suites.split(','):
        if mode:real(p.label+mode,mode,dev(*map(int,p.dev.split(','))),p.count)
