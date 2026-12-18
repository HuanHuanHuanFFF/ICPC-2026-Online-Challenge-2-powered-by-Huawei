"""Use the actual target as a log tangent after each blind discovery, to bracket the least possible width."""
from demo_limits import *
from junction_exact import compare
def bracket():
    out=[];summary=[]
    src=driver()
    exe=compile_cpp('limit52',src,('T30',build.sha(src.encode())),['-O3','-std=gnu++23','-march=native'])
    for c in dev():
        group=[q for q in read(HERE/'evidence/novelty.csv') if q['case']==c and float(q['interval'])>=10]
        if not group:continue
        z,h=run.readcase(c);a=loadraw(c,100,7,z.n)['a']
        for q in group:
            i=int(q['index']);orders=[a[i-1].tolist(),a[i].tolist()]
            ref=sol(z,orders[1]);p=DATA/'limitall.bin'
            jobs=[(0,[0]*k,0) for k in range(2,10)]
            binfile(z,orders,jobs,p)
            t0,r,e=invoke([exe],p);assert t0['exit']==0,e
            lo=2;hi=min(span(*orders),10);prev=None;post=0
            for line,(_,cut,_) in zip(r.decode().splitlines(),jobs,strict=True):
                k=len(cut);w=line.split();u=list(map(int,w[11:]));v=sol(z,u)
                assert v[:3]==tuple(map(int,w[7:10])) and span(orders[0],u)<=k
                d=tangent(z,ref,v);assert prev is None or prev<=d
                prev=d
                if d<0:lo=max(lo,k+1)
                ok=int(v[2]<=z.B and compare(z,v,ref)>=0)
                if ok:hi=min(hi,k)
                if d>=0 and not ok:post+=1
                out.append(dict(case=c,index=i,k=k,delta=d,valid=int(v[2]<=z.B),confirmed=ok,exact=int(orders[1]==u),ns=w[5]))
            assert lo<=hi
            summary.append(dict(case=c,index=i,interval=q['interval'],goal=float(q['gain']),span=span(*orders),lo=lo,hi=hi,minimum=lo if lo==hi and hi<10 else 0,unresolved=post,wall=t0['wall'],cpu=t0['cpu']))
    print('minimum',collections.Counter(x['minimum'] for x in summary),'outside',sum(x['lo']==10 for x in summary),'unresolved',sum(x['lo']<x['hi'] for x in summary))
    assert len(summary)==98
    write(HERE/'evidence/wait-limits.csv',summary);write(HERE/'evidence/wait-tangent.csv',out)
if __name__=='__main__':bracket()
