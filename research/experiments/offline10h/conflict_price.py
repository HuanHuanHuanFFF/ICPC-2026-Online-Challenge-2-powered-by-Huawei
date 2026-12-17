"""T65. Information-equivalent relaxations by conflict reweighting."""
from reroute import *
BASE65=WORK/'toll';BASE65.mkdir(exist_ok=True)
def make65():
    s='#include <bitset>\n'+program();i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    raw=(HERE/'reroute.hpp').read_text()
    raw=one(raw,'bool run(int limit,bool verify,Solution &out){',(HERE/'conflict_price.hpp').read_text()+'\nbool run(int limit,bool verify,Solution &out){')
    s=s[:i]+'}\nlong long tick();\n'+raw+'\n'+s[j:]
    s=s[:s.index('    int cases;rd(')]+r'''
    using namespace Rejoin;
    int jobs;rd(&jobs,1);
    while(jobs--){
        int m,mode,cap0,cut[N];rd(&m,1);rd(&mode,1);rd(&cap0,1);rd(cut,m);
        begin0=tick();warm(order[0].data());init(cut,m,mode<3?mode:1);
        strengthen(mode);L after=tick();
        Solution q;bool done=run(cap0,false,q);
        printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %lld %lld %lld %lld %lld %lld %lld %d %d %lld %.14f",m,mode,cap0,done,attempts,pushes,pops,cycles,conflicts,pruned0,feasibles,budget,firstSeen,rounds,violated,firstNs,bestNs,tick()-begin0,after-begin0,initialBound,pricedBound,offset0,q.g,q.e,q.cost,q.val);
        for(int j=1;j<=n;j++)printf(" %d",q.plan[j]);puts("");
    }
}
'''.replace('pruned0','forced')
    return compile_cpp('toll',s,('T65',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def real65(label,group,models,limit):
    rows=[];times=[];best=[]
    for c,tag,lag,p,q in group:
        if memory()<1810:print('drain',memory());break
        z,h=run.readcase(c);cut,f=truth(p,q);old=sol(z,p);goal=sol(z,q)
        name=BASE65/(label+'.bin');binfile(z,[p],[],name)
        j=BASE65/(label+'_'+c+'_'+tag+'.json')
        spec=dict(sha=h,old=build.sha(np.array(p,'i4').tobytes()),cut=cut,models=models,limit=limit,code=exe_info('toll')['source_sha'])
        if not j.exists():
            with name.open('r+b') as out:
                out.seek(-4,2);np.array([len(models)],'i4').tofile(out)
                for m in models:np.array([len(cut),m,limit,*cut],'i4').tofile(out)
            t,o,e=invoke([BIN/'toll.exe'],name,timeout=180)
            assert t['exit']==0,(t,e)
            dump(j,dict(spec=spec,log=o.decode(),usage=t))
        r=json.loads(j.read_text());assert r['spec']==spec
        times.append(dict(case=c,tag=tag,**r['usage']))
        w=table(z,p,cut,1)
        cap0=-sum(int(w[i,j]) for i,j in enumerate(f))
        for m,line in zip(models,r['log'].splitlines(),strict=True):
            k=line.split()
            x=dict(zip('n mode cap done attempts pushes pops cycles conflicts fixes feasible budget first rounds cuts first_ns best_ns ns setup_ns raw bound offset'.split(),map(int,k[:22]),strict=True))
            y=list(map(int,k[26:]));v=sol(z,y)
            assert x['n']==len(cut) and x['mode']==m and v and v[2]<=z.B and v[:3]==tuple(map(int,k[22:25])) and abs(v[3]-float(k[25]))<1.e-9
            if m>=3:
                # A legal intermediate stops the dual loop, even if its price
                # lower bound is weaker than the unconstrained starting bound.
                assert max(x['raw'],x['bound'])<=cap0
                if x['bound']<x['raw']:assert x['feasible']>=1
            if y!=p:assert truth(p,y)[0]==cut
            hit=int(v[3]+1.e-9>=goal[3]);gain=v[3]-old[3]
            rows.append(dict(case=c,tag=tag,wait=lag,goal=goal[3],target=cap0,hit=hit,same=int(y==q),gain=gain,**x))
            if gain>1.e-10:best.append(dict(case=c,tag=tag,input_sha=h,model=m,score=v[3],gain=gain,order=' '.join(map(str,y))))
        print(c,tag,[(x['mode'],x['hit'],x['first'],round(x['ns']/1e6,2)) for x in rows[-len(models):]],flush=True)
    if rows:write(HERE/'evidence'/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-usage.csv'),times)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--late',action='store_true')
    a.add_argument('--models',default='1,3,4,5,6');a.add_argument('--label',default='t65');a.add_argument('--limit',type=int,default=512)
    q=a.parse_args()
    if q.make:make65()
    real65(q.label,transitions(q.late),list(map(int,q.models.split(','))),q.limit)
