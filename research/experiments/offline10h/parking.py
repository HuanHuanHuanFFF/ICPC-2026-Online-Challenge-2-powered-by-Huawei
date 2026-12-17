"""T88. Exact feasible translations of a set of consecutive old tasks."""
from laminar import *
WORK2=WORK/'parking';WORK2.mkdir(exist_ok=True)
fields='i ns intervals placement permutations flexible anchored larger larger2 added added2 total clear strict fixed unfixed upper hyp old_bad fix_bad'.split()
def build_box():
    tail=r'''
    int cases;rd(&cases,1);
    for(int i=0;i<h;i++){
        warm(order[i].data());auto st=tick();
        ShiftBox::make();L ns=tick()-st;
        TestShift::inspect(cases);
        auto &a=TestShift::count;
        printf("%d %lld",i,ns);
        for(auto v:{a.intervals,a.placement,a.perms,a.relaxed,a.anchored,a.larger,a.larger2,a.options,a.options2,a.total,a.clear,a.strict,a.fixed,a.unfixed,a.upper,a.hyp,a.old_bad,a.fix_bad})printf(" %lld",v);
        puts("");fflush(stdout);
    }
}
'''
    s='#include <numeric>\n'+glue((HERE/'parking.hpp').read_text()+'\n'+(HERE/'parking_test.cpp').read_text(),tail)
    return compile_cpp('parking',s,('T88',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def trial(z,a,micro):
    key='micro' if micro else 'front'
    inp=WORK2/(key+'.bin');binfile(z,a,[],inp)
    if micro:
        with inp.open('r+b') as f:f.seek(-4,2);np.array([1],'<i4').tofile(f)
    t,out,e=invoke([BIN/'parking.exe'],inp,timeout=60);assert not t['exit'],(t,e)
    ret=[]
    for j,line in enumerate(out.splitlines()):
        x=dict(zip(fields,map(int,line.split()),strict=True))
        assert x['i']==j and x['intervals']==z.n*(z.n+1)//2
        assert x['total']>=x['clear']>=x['hyp']>=x['upper']>=x['fixed']>=x['strict']
        assert x['hyp']>=x['unfixed']>=x['fixed']
        ret.append(x)
    assert len(ret)==len(a)
    return ret,t
def run_micro():
    g=np.random.default_rng(3141309);stats=[]
    for n in range(2,11):
        for i in range(12):
            z,a=cases_micro(n,g)
            z.edges=a[np.argwhere(np.triu(g.random((n,n))<(i%4)*.10,1))]
            if i<8:
                for k,x in enumerate(a):z.windows[x]=[g.integers(k+1),g.integers(k,n)]
            if i>=8:
                for k,x in enumerate(a):
                    if g.random()<.22:z.windows[x]=[k,k]
            obs,t=trial(z,[(a+1).tolist()],True)
            stats.append(dict(n=n,index=i,**obs[0]))
    write(HERE/'evidence/t88-small.csv',stats)
    print('micro',len(stats),*[sum(x[k] for x in stats) for k in ('intervals','placement','permutations','larger','larger2')])
def run_real():
    rows=[]
    for c in dev():
        z,h,a,tags=triad.subset(c,'front4',1)
        obs,t=trial(z,a,False)
        x=obs[0]
        rows.append(dict(case=c,root=build.sha(np.array(a,'i4').tobytes()),**x,**t))
        print(c,x['clear'],x['strict'],x['fixed'],x['upper'],flush=True)
    write(HERE/'evidence/t88-front.csv',rows)
    print(len(rows),*[sum(x[k] for x in rows)for k in fields[1:]],sum(x['cpu'] for x in rows))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--run',action='store_true')
    p=a.parse_args()
    if p.make:build_box()
    if p.test:run_micro()
    if p.run:run_real()
