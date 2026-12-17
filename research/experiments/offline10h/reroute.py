"""T64. Exact matrix reoptimization with global incompatibility cuts; no target heads."""
from force import *
BASE64=WORK/'rejoin';BASE64.mkdir(exist_ok=True)
def make0():
    s='#include <bitset>\n'+program()
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\nlong long tick();\n'+(HERE/'reroute.hpp').read_text()+'\n'+s[j:]
    s=s[:s.index('    int cases;rd(')]+r'''
    using namespace Rejoin;
    int jobs;rd(&jobs,1);
    while(jobs--){
        int i,m,mode,cap0,check,cut[N];rd(&i,1);rd(&m,1);rd(&mode,1);rd(&cap0,1);rd(&check,1);rd(cut,m);
        begin0=tick();warm(order[i].data());init(cut,m,mode);
        Solution q;bool done=run(cap0,check,q);
        printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %lld %lld %lld %d %d %lld %.14f",i,m,mode,cap0,done,rootOk,attempts,pushes,pops,cycles,conflicts,forced,feasibles,budget,firstSeen,elite,firstNs,bestNs,tick()-begin0,q.g,q.e,q.cost,q.val);
        for(int j=1;j<=n;j++)printf(" %d",q.plan[j]);puts("");
    }
}
'''
    return compile_cpp('rejoin',s,('T64',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
LABELS='i cuts mode limit done root tries pushes pops cycles conflict pruned feasible budget first best first_ns best_ns ns'.split()
def solve(z,orders,jobs,tag,check=False):
    path=BASE64/(tag+'.bin');binfile(z,orders,[],path)
    with path.open('r+b') as f:
        f.seek(-4,2);np.array([len(jobs)],'i4').tofile(f)
        for i,cut,mode,b in jobs:np.array([i,len(cut),mode,b,int(check),*cut],'i4').tofile(f)
    t,o,e=invoke([BIN/'rejoin.exe'],path,timeout=230)
    assert t['exit']==0,(tag,t,e)
    rows=[]
    for (i,c,mode,b),r in zip(jobs,o.decode().splitlines(),strict=True):
        k=r.split();x=dict(zip(LABELS,map(int,k[:19]),strict=True))
        assert [i,len(c),mode,b]==list(map(int,k[:4]))
        q=list(map(int,k[23:]));v=sol(z,q)
        assert v and v[2]<=z.B and v[:3]==tuple(map(int,k[19:22])) and abs(v[3]-float(k[22]))<1.e-9
        p=orders[i];old=sol(z,p)
        if x['first']:assert truth(p,q)[0]==list(c)
        else:assert q==p
        rows.append(dict(**x,score=v[3],gain=v[3]-old[3],order=q))
    return rows,t
def micro():
    r=random.Random(4222889);rng=np.random.default_rng(60017743)
    rows=[]
    for n in range(3,10):
        for j in range(11):
            p=r.sample(range(1,n+1),n);ix=np.argsort(p)
            q=r.sample(p,n)
            while p==q:q=r.sample(p,n)
            iy=np.argsort(q)
            pairs=[(a,b) for a in range(n) for b in range(n) if ix[a]<ix[b] and (j%4==0 or iy[a]<iy[b]) and r.random()<.086*(j%6)]
            z=SimpleNamespace(n=n,Q=50000,L=786,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
               s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=np.array(pairs,dtype=int).reshape(-1,2),
               windows=np.array([(0,n-1) if j%2==0 else (r.randint(0,min(t,u)),r.randint(max(t,u),n-1)) for t,u in zip(ix,iy)]))
            if j%3:z.B=sol(z,p)[2]
            c=truth(p,q)[0]
            if len(c)>8:c=sorted(r.sample(c,8))
            m=len(c);jobs=[(0,c,k,100000) for k in [0,1,2]]
            ans,t=solve(z,[p],jobs,'test',True)
            base=sol(z,p)[-1];best=base;ok=allowed=feasible=0
            for perm in itertools.permutations(range(m-1)):
                if perm[0]==0 or perm[-1]==m-2 or any(b==a+1 for a,b in zip(perm,perm[1:])):continue
                ok+=1
                y=p[:c[0]]+sum([p[c[a]:c[a+1]] for a in perm],[])+p[c[-1]:];v=sol(z,y)
                if not v:continue
                allowed+=1
                if v[2]<=z.B:feasible+=1;best=max(best,v[3])
            assert all(x['done'] and abs(x['score']-best)<1.e-9 and x['feasible']==allowed and x['budget']==feasible for x in ans),(n,j,c,ok,allowed,feasible,best,ans)
            rows.append(dict(n=n,trial=j,k=m,orders=ok,allowed=allowed,legal=feasible,tries=sum(x['tries'] for x in ans),best=best))
        print(n,len(rows),sum(x['orders'] for x in rows),sum(x['tries'] for x in rows),flush=True)
    write(HERE/'evidence/t64-micro.csv',rows)
def real(label,late,limit,models):
    rows=[];usage=[];wins=[]
    for c,tag,lag,p,q in transitions(late):
        if memory()<1900:print('drain');break
        z,h=run.readcase(c);cut,_=truth(p,q);src=sol(z,p);goal=sol(z,q)
        jobs=[(0,cut,mode,limit) for mode in models]
        f=BASE64/(label+'_'+c+'_'+tag+'.json')
        spec=dict(source=exe_info('rejoin')['source_sha'],sha=h,old=build.sha(np.array(p,'i4').tobytes()),jobs=jobs)
        if not f.exists():
            v,t=solve(z,[p],jobs,label);dump(f,dict(meta=spec,results=v,usage=t))
        u=json.loads(f.read_text());assert u['meta']==json.loads(json.dumps(spec))
        v=u['results'];usage.append(dict(case=c,tag=tag,**u['usage']))
        for x in v:
            hit=x['score']+1.e-9>=goal[-1]
            rows.append(dict(case=c,tag=tag,wait=lag,old=src[-1],goal=goal[-1],hit=int(hit),same=int(x['order']==q),**{k:t for k,t in x.items() if k!='order'}))
            if x['gain']>1.e-10:wins.append(dict(case=c,input_sha=h,tag=tag,mode=x['mode'],score=x['score'],gain=x['gain'],order=' '.join(map(str,x['order']))))
        print(c,tag,len(cut),[(x['mode'],x['done'],x['first'],x['hit'],x['same'],round(x['ns']/1e6,2)) for x in rows[-len(jobs):]],flush=True)
    if rows:
        write(HERE/'evidence'/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-usage.csv'),usage)
        if wins:write(HERE/'evidence'/(label+'-winners.csv'),wins)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','test','rich','late']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--label',default='t64');a.add_argument('--limit',type=int,default=2048);a.add_argument('--models',default='0,1,2')
    v=a.parse_args();m=list(map(int,v.models.split(',')))
    if v.make:make0()
    if v.test:micro()
    if v.rich:real(v.label,False,v.limit,m)
    if v.late:real(v.label+'late',True,v.limit,m)
