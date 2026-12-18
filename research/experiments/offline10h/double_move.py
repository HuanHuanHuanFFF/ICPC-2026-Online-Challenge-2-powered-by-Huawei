"""T80. Six genuinely broken bonds from two interacting disjoint relocations."""
from junction import *
import triad
BASE=WORK/'double';BASE.mkdir(exist_ok=True)
FIELDS='i ns potential moves all pairs skip alive pass admit pos joint neither coupled z a b c d r s'.split()
CODE='doubleMove'
FAST=False
def make():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    h=(HERE/'double_move.hpp').read_text()
    if FAST:
        h=h[:h.index('    vector<Block> block;')]+'    auto block=contracts(lim);\n'+h[h.index('    if(!audit)return;'):]
        h=h.replace('void scan(int lim,bool audit){',(HERE/'double_split.hpp').read_text()+'\nvoid scan(int lim,bool audit){')
        s='#include <bitset>\n'+s[:i]+'}\n'+h+'\n\n'+s[j:]
    else:s=s[:i]+'}\n'+h+'\n\n'+s[j:]
    s+=r'''
    int checks,lim;rd(&checks,1);rd(&lim,1);
    using namespace Twin;
    for(int i=0;i<h;i++){
        auto st=tick();warm(order[i].data());scan(lim,checks);L ns=tick()-st;
        auto &r=Twin::out;
        printf("%d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %d",i,ns,r.potential,r.moves,r.all,r.pairs,r.skip,r.alive,r.pass,r.admit,r.pos,r.joint,r.neither,r.coupled,r.kind);
        for(int j:r.c)printf(" %d",j);
        printf(" %.14f\n",r.best);fflush(stdout);
    }
}
'''
    return compile_cpp(CODE,s,('T81' if FAST else 'T80',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def query(z,a,label,limit,brute=False):
    path=BASE/(label+'.bin');binfile(z,a,[],path)
    with path.open('r+b') as f:f.seek(-4,2);np.array([int(brute),limit],'i4').tofile(f)
    t,o,e=invoke([BIN/(CODE+'.exe')],path,timeout=480)
    assert t['exit']==0,(t,e)
    rows=[]
    for i,(x,bits) in enumerate(zip(a,o.decode().splitlines(),strict=True)):
        k=bits.split();v=dict(zip(FIELDS,map(int,k[:-1]),strict=True));assert v['i']==i
        j,b,c,d,r,s=[v[u] for u in 'abcdrs'];ref=sol(z,x)
        def join(u,w):
            y=[]
            for h in range(z.n+1):
                if h and not (u and j<h<=b) and not(w and c<h<=d):y.append(x[h-1])
                if h==r and u:y+=x[j:b]
                if h==s and w:y+=x[c:d]
            return y
        y=join(1,1) if b else x
        w=sol(z,y);assert w and w[2]<=z.B and abs(w[3]-float(k[-1]))<1.e-9 and w[3]>=ref[3]-1.e-10
        ds=[]
        if b:
            assert tangent(z,ref,w)>0 and v['pos']>0
            p,q=arcs(np.stack([x,y]));assert np.sum(p!=q)==6
            for U in [join(1,0),join(0,1)]:
                q=sol(z,U)
                ds.append('illegal' if not q or q[2]>z.B else q[3]-ref[3])
        v.update(root=ref[3],score=w[3],gain=w[3]-ref[3],length=limit,first=ds[0] if ds else '',second=ds[1] if ds else '',order=y if b else [])
        rows.append(v)
    return rows,t
def micro():
    rng=np.random.default_rng(15449317);rows=[]
    for n in range(5,18):
        for k in range(10):
            z=SimpleNamespace(n=n,Q=2098*n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=1321,B=10**15,
                    s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),windows=np.array([[0,n-1]]*n))
            a=rng.permutation(n);z.edges=a[np.argwhere(np.triu(rng.random((n,n))<(k%4)*.055,1))]
            old=(a+1).tolist()
            if k==1:z.o[:]=0
            if k==2:z.o[:]=50000;z.p[:]=10000
            if k==3:z.Q=1;z.s[a[:-1],a[1:]]=0
            if k==4:z.r[:]=0;z.s[:]=10000
            if k>=5:
                z.B=sol(z,old)[2]
                for i,u in enumerate(a):z.windows[u]=[rng.integers(0,i+1),rng.integers(i,n)]
            obs,t=query(z,[old],'micro',n if k<=6 else 2,True)
            y=obs[0];rows.append(dict(n=n,trial=k,**{u:v for u,v in y.items() if u!='order'}))
    write(HERE/('evidence/t81-micro.csv' if FAST else 'evidence/t80-micro.csv'),rows)
    print('micro',len(rows),sum(x['all'] for x in rows),sum(x['admit'] for x in rows),sum(x['pos'] for x in rows))
def real(label,suite,group,count,limit):
    rows=[];best=[];times=[]
    for c in group:
        if memory()<1930:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info(CODE)['source_sha'],orders=build.sha(np.array(a,'i4').tobytes()),lim=limit)
        path=BASE/(label+'_'+c+'.json')
        if not path.exists():
            obs,t=query(z,a,label,limit);dump(path,dict(spec=spec,rows=obs,t=t))
        q=json.loads(path.read_text());assert q['spec']==spec
        obs=q['rows'];t=q['t'];times.append(dict(case=c,**t))
        for y in obs:
            k,lag,gain=tags[y['i']]
            rows.append(dict(case=c,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
            if y['gain']>1.e-10:best.append(dict(case=c,input_sha=h,source=suite,key=k,score=y['score'],gain=y['gain'],order=' '.join(map(str,y['order']))))
        print(c,len(a),round(t['wall'],3),round(max(x['gain'] for x in obs),7),sum(x['pos'] for x in obs),flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    print(label,len(rows),sum(x['gain']>1.e-10 for x in rows),*[sum(v[k] for v in rows) for k in ['all','alive','pass','admit','pos','joint','neither','coupled','gain']])
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--fast',action='store_true');a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suite');a.add_argument('--label',default='t80');a.add_argument('--dev',default='0,1,2,3')
    a.add_argument('--count',type=int,default=1000);a.add_argument('--limit',type=int,default=8);a.add_argument('--cases')
    p=a.parse_args()
    if p.fast:FAST=True;CODE='splitMove'
    if p.make:make()
    if p.test:micro()
    if p.suite:real(p.label,p.suite,p.cases.split(',') if p.cases else dev(*map(int,p.dev.split(','))),p.count,p.limit)
