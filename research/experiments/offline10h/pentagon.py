"""T48. Exact positive-tangent five-port scan on a fixed admissible root."""
from junction import *
import triad
BASE=WORK/'pentagon';BASE.mkdir(exist_ok=True)
SHAPE=[2143,2413,2431,3142,3241,4132,4213,4321]
def make():
    s='#include <bitset>\n'+program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'pentagon.hpp').read_text()+'\n\n'+s[j:]
    s+=r'''
    int checks,mask;rd(&checks,1);rd(&mask,1);
    using namespace Pentagon;
    for(int i=0;i<h;i++){
        auto st=tick();warm(order[i].data());sweep(mask,checks);L ns=tick()-st;
        for(int s=0;s<8;s++)if(mask>>s&1){
            auto &r=result[s];
            printf("%d %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",i,s,ns,r.anchors,r.pass,r.nodes,r.leaves,r.checked,r.admitted,r.profitable,r.bruteForce,r.allowed);
            for(int j:r.cuts)printf(" %d",j);
            printf(" %.14f\n",r.score);fflush(stdout);
        }
    }
}
'''
    return compile_cpp('pentagon',s,('T48',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
FIELDS='i s ns anchors pass0 nodes leaves checked admitted pos brute allowed a b c d e'.split()
def query(z,a,label,brute=False,mask=255):
    path=BASE/(label+'.bin');binfile(z,a,[],path)
    with path.open('r+b') as f:f.seek(-4,2);np.array([int(brute),mask],'i4').tofile(f)
    t,o,e=invoke([BIN/'pentagon.exe'],path,timeout=300)
    assert t['exit']==0,(t,e)
    rows=[];ref=[sol(z,x) for x in a]
    jobs=[(i,j) for i in range(len(a)) for j in range(8) if mask>>j&1]
    for (i,j),r in zip(jobs,o.decode().splitlines(),strict=True):
        k=r.split();v=dict(zip(FIELDS,map(int,k[:-1]),strict=True))
        assert v['s']==j and v['i']==i
        cuts=[v[b] for b in 'abcde'];x=a[i]
        perm=list(map(int,str(SHAPE[j])))
        y=x[:cuts[0]]+sum([x[cuts[h-1]:cuts[h]] for h in perm],[])+x[cuts[4]:]
        w=sol(z,y);assert w and w[2]<=z.B and abs(w[3]-float(k[-1]))<1.e-9 and w[3]>=ref[i][3]-1.e-10
        d=w[3]-ref[i][3]
        if cuts[4]:
            assert tangent(z,ref[i],w)>0 and v['pos']>0
            p,q=arcs(np.stack([x,y]));assert np.sum(p!=q)==5
        v.update(shape=SHAPE[j],root=ref[i][3],score=w[3],gain=d,total=math.comb(z.n+1,5),order=y if cuts[4] else [])
        rows.append(v)
    return rows,t
def micro():
    rng=np.random.default_rng(814301);r=random.Random(613641);rows=[]
    for n in [3,4,5,6,8,10,12,14,20,26]:
        for k in range(10):
            old=r.sample(range(1,n+1),n);ix=np.argsort(old)
            edges=np.array(old)[np.argwhere(np.triu(rng.random((n,n))<(.045*(k%6)),1))]-1
            z=SimpleNamespace(n=n,Q=603*n,L=295,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
               s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=edges,
               windows=np.array([(0,n-1) if k%2==0 else (r.randint(0,t),r.randint(t,n-1)) for t in ix]))
            if k==1:z.o[:]=0
            if k==2:z.p[:]=10000;z.o[:]=50000
            if k==3:z.Q=1;z.s[np.array(old[:-1])-1,np.array(old[1:])-1]=0
            if k==4:z.r[:]=0;z.s[:]=10000
            if k==6:z.p[:]=1
            if k>=5:z.B=sol(z,old)[2]
            a,t=query(z,[old],'micro',True)
            assert all(y['brute']==y['total'] for y in a)
            for v in a:rows.append(dict(n=n,trial=k,**{u:w for u,w in v.items() if u!='order'}))
        print(n,len(rows),sum(x['total'] for x in rows),sum(x['pos'] for x in rows),flush=True)
    write(HERE/'evidence/t48-micro.csv',rows)
def real(label,suite,group,count,mask):
    rows=[];best=[];times=[]
    for c in group:
        if memory()<1880:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info('pentagon')['source_sha'],orders=build.sha(np.array(a,'i4').tobytes()),mask=mask)
        path=BASE/(label+'_'+c+'.json')
        if not path.exists():
            obs,t=query(z,a,label,mask=mask);dump(path,dict(spec=spec,rows=obs,t=t))
        q=json.loads(path.read_text());assert q['spec']==spec
        obs=q['rows'];t=q['t'];times.append(dict(case=c,**t))
        for y in obs:
            k,lag,gain=tags[y['i']]
            rows.append(dict(case=c,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
            if y['gain']>1.e-10:best.append(dict(case=c,input_sha=h,source=suite,key=k,shape=y['shape'],score=y['score'],gain=y['gain'],order=' '.join(map(str,y['order']))))
        print(c,len(a),round(t['wall'],3),round(max(x['gain'] for x in obs),7),sum(x['pos'] for x in obs),[x['nodes'] for x in obs[:8]],flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    for s in SHAPE:
        x=[r for r in rows if r['shape']==s]
        if x:print(label,s,len(x),sum(v['gain']>1.e-10 for v in x),sum(v['pos']>0 for v in x),sum(v['target']>0 and v['gain']>=v['target']-1.e-9 for v in x),*[sum(v[k] for v in x) for k in ['total','checked','pos','gain']],flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suite');a.add_argument('--label',default='t48');a.add_argument('--dev',default='0,1,2,3');a.add_argument('--count',type=int,default=1000);a.add_argument('--mask',type=int,default=255);a.add_argument('--cases')
    p=a.parse_args()
    if p.make:make()
    if p.test:micro()
    if p.suite:real(p.label,p.suite,p.cases.split(',') if p.cases else dev(*map(int,p.dev.split(','))),p.count,p.mask)
