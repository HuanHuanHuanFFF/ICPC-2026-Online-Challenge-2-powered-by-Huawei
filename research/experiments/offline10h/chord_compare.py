"""Compare the four-cut screening oracle against a separate full enumeration."""
from chords import *
def testsrc():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'chord_slow.hpp').read_text()+'\n'+s[j:]
    return s+r'''
        auto t=tick();warm(order[0].data());Slow::go();
        printf("%lld %lld %lld %lld %.15f\n",tick()-t,Slow::sum,Slow::gated,Slow::positive,Slow::score);
    }
'''
def check0():
    src=testsrc();exe=compile_cpp('chord_slow',src,('T45b',build.sha(src.encode())),['-O3','-std=gnu++23','-march=native'])
    data=read(HERE/'evidence/t45late-records.csv')
    hard=max((r for r in data if int(r['pos'])>0),key=lambda y:float(y['gain']))
    rows=[]
    for c,k in [('dev0-free400','front2'),('dev0-sparse500','front2'),('dev0-tight465','front2'),(hard['case'],'late')]:
        z,h,obs,tags=triad.subset(c,k,300)
        j=0 if k!='late' else next(u for u,x in enumerate(tags) if x[0]==int(hard['key']))
        a=obs[j];f=BASE/'check.bin';binfile(z,[a],[],f)
        old,out,e=invoke([exe],f,timeout=180);assert old['exit']==0,(old,e)
        r=out.decode().split();ns,n,legal,pos=map(int,r[:4])
        result,fresh=query(z,[a],[0],'independent')
        x=result[0];assert int(x['pos'])==pos and x['total']==n and abs(float(r[4])-x['score'])<1.e-9
        row=dict(case=c,suite=k,key=tags[j][0],n=n,direct=legal,visited=x['visited'],pos=pos,gain=x['gain'],score=x['score'],slow_ns=ns,fast_ns=x['ns'],ratio=ns/x['ns'],slow_wall=old['wall'],fast_wall=fresh['wall'],slow_cpu=old['cpu'],fast_cpu=fresh['cpu'])
        print(row,flush=True);rows.append(row)
        write(HERE/'evidence/t45-compare.csv',rows)
if __name__=='__main__':check0()
