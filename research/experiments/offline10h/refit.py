"""T46. Re-optimize all locations of exceptional tasks before requesting another price vector."""
from lab import *
import factored,publish,check,argparse
def header():
    s=factored.patch(publish.lattice_release.header())
    p=publish.lattice_release.trim((HERE/'refit.hpp').read_bytes()).decode()
    s=one(s,'void run(double end){',p+'void run(double end){')
    s=one(s,'solve();\nif(feasible','passes++;solve();\nif(feasible')
    return one(s,'cut();\nif(!uncovered', 'if(style&&refit()){if(feasible)break;continue;}\ncut();\nif(!uncovered')
def source():
    s=one(publish.full('V209').decode(),publish.lattice_release.header(),header())
    return s[:s.index('int main(){')]+r'''
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    int starts=atoi(getenv("STARTS"));
    for(int i=0;i<starts&&!feasible;i++)construct(uni()*.25);
    Sweep::prepare();
    using namespace Sweep::Lattice;
    style=atoi(getenv("STYLE"));
    run(atof(getenv("STOP")));
    printf("%d %d %d %d %d %d %d %lld %d %lld\n",Sweep::m,r,nstate,ncut,passes,paths,refined,nodes,int(feasible),cheap.c);
    for(int i=1;i<=n;i++)printf("%d%c",cheap.a[i],i==n?'\n':' ');
}
'''
def test(label,focus=False,starts=8,stop=1.4464):
    s=source();exe=compile_cpp('refit',s,('T46',sha(publish.file('V211'))))
    rows=[]
    names=['new42x8-pins']
    if not focus:
        names+=[x['case'] for x in read(HERE/'evidence/factored-locks.csv')]
        names+=[x['case'] for x in read(HERE/'evidence/factored-check.csv')]
    for c in names:
        src=check.loc(c);z=bench.parse(src)
        for mode in [0,1,2]:
            spec={'STYLE':str(mode),'STARTS':str(starts),'STOP':str(stop)}
            t,out,e=invoke([exe],src,spec)
            assert t['exit']==0,(c,mode,t,e)
            line,p=out.decode().splitlines()
            r=dict(zip('m r nstate cuts laps checks steps nodes valid cost'.split(),map(int,line.split()),strict=True))
            q=bench.inspect(z,p)
            assert (q['status']=='ok')==bool(r['valid']) and q['cost']==r['cost']
            d=dict(case=c,mode=mode,n=z.n,initial=starts,budget=z.B,limit=stop,excess=r['cost']-z.B,**r,**t)
            rows.append(d)
            print(c,mode,d['excess'],d['cuts'],d['laps'],d['steps'],round(t['wall'],4),flush=True)
        write(HERE/'evidence'/(label+'.csv'),rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--focus',action='store_true')
    p.add_argument('--label',default='t46');p.add_argument('--starts',type=int,default=8);p.add_argument('--stop',type=float,default=1.4464)
    z=p.parse_args();test(z.label,z.focus,z.starts,z.stop)
