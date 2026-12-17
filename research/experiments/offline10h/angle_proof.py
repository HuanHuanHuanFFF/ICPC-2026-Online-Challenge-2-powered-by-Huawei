"""T101: bidirectional upper bound on the actual curved objective."""
from coarse import *
HOME=WORK/'angles_proof';HOME.mkdir(exist_ok=True)
FIELDS3='index ns found arm first nodes dead split proved settled witness open blocked edges audit feasible quality risk cost top true_max'.split()
CODE101='trueShape'
def build100():
    h=(HERE/'coarse.hpp').read_text()+'\n'+(HERE/'angle_proof.hpp').read_text()
    if CODE101=='tightShape':
        anchor='        int p=-1,at=-1;'
        h=one(h,anchor,(HERE/'prune_scope.hpp').read_text()+'\n'+anchor)
        h=one(h,'if(r.why==2&&coef[block[r.i]][i])','if(q.x[i]!=S0.p.x[i])scale+=1LL<<56;\n            if(r.why==2&&coef[block[r.i]][i])')
    tail=r'''
    int dummy,arms,passes,width,cap0,audit;rd(&dummy,1);rd(&arms,1);rd(&passes,1);rd(&width,1);rd(&cap0,1);rd(&audit,1);
    auto print=[&](auto &&self,H w)->void{if(w<0)putchar('-'),w=-w;if(w>=10)self(self,w/10);putchar('0'+w%10);};
    for(int z=0;z<h;z++){
        rd(&Coarse::k,1);rd(Coarse::order,Coarse::k+1);rd(Coarse::label,Coarse::k);
        auto st=tick();warm(order[z].data());
        Coarse::w=width;Coarse::index();Coarse::centers();
        ExactCell::evidence(arms,passes,cap0,audit);
        auto &q=ExactCell::S0;
        printf("%d %lld",z,tick()-st);
        for(int u:{q.found,q.arm,q.nstep,q.nodes,q.dead,q.splits,q.proved,q.settled,q.better,q.open,q.blocked,int(q.found?ExactCell::pool.size():0)})printf(" %d",u);
        printf(" %lld %lld %d %d %lld ",ExactCell::auditN,ExactCell::auditLegal,q.ref.g,q.ref.e,q.ref.c);
        print(print,q.max0);putchar(' ');print(print,audit?ExactCell::auditBest:0);
        if(q.found)for(int i=0;i<Coarse::k;i++)printf(" %d",q.p.x[i]);
        puts("");fflush(stdout);
    }
}
'''
    s='#include <queue>\n'+glue(h,tail)
    return compile_cpp(CODE101,s,('T101' if CODE101=='trueShape' else 'T105',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def ask101(z,items,width,steps,arms,cap,name,audit=False):
    path=HOME/(name+'.bin')
    binfile(z,[x for x,o,c in items],[],path)
    with path.open('ab') as f:
        np.array([arms,steps,width,cap,int(audit)],'<i4').tofile(f)
        for x,o,buckets in items:np.array([len(buckets),*o,*buckets],'<i4').tofile(f)
    t,out,e=invoke([BIN/(CODE101+'.exe')],path,timeout=400)
    assert not t['exit'],(t,e)
    rows=[]
    for i,((x,o,b),line) in enumerate(zip(items,out.decode().splitlines(),strict=True)):
        bits=list(map(int,line.split()))
        v=dict(zip(FIELDS3,bits[:len(FIELDS3)],strict=True))
        assert i==v['index']
        q=bits[len(FIELDS3):]
        if v['found']:
            assert [u//width for u in q]==b and all(l<r for l,r in zip(q,q[1:]))
            y=angles.spell(x,o,q)
            r=sol(z,y)
            assert r and r[:3]==(v['quality'],v['risk'],v['cost']) and r[2]<=z.B
            assert bool(v['proved'])==bool(not v['blocked'] and not v['open'])
            if audit:
                lo,hi,m=ranges(b,z.n,width)
                high=0;count=0
                for c in itertools.product(*(range(a,t+1) for a,t in zip(lo,hi))):
                    if any(j>=k for j,k in zip(c,c[1:])):continue
                    w=sol(z,angles.spell(x,o,list(c)))
                    if not w or w[2]>z.B:continue
                    high=max(high,2*tangent(z,r,w));count+=1
                    if v['proved']:assert w[-1]<=r[-1]+1.e-9
                assert v['true_max']==high and v['top']>=high and count
                assert not v['open'] and bool(v['proved'])==(not high)
            v['score']=r[-1]
        else:v['score']=0.;assert not q and not v['proved']
        v['cuts']=q
        rows.append(v)
    return rows,dict(input_sha=sha(path),**t)
def small():
    g=np.random.default_rng(819125);rows=[]
    for n in (4,6,9,12,15):
        for i in range(15):
            z,a=cases_micro(n,g)
            x=(a+1).tolist();y=(g.permutation(a)+1).tolist()
            if y==x:y=y[1:]+y[:1]
            s,c=angles.encode(x,y)
            A=np.argsort(x);B=np.argsort(y)
            if i%2 or i==8:z.windows=np.array([[g.integers(min(i,j)+1),g.integers(max(i,j),n)] for i,j in zip(A,B)])
            z.edges=np.argwhere((A[:,None]<A)&(B[:,None]<B)&(g.random((n,n))<.18))
            if i%3==0:z.B=max(sol(z,x)[2],sol(z,y)[2])
            if i%4==0:z.r[:]=144;z.s[:]=19000
            if i%5==0:z.p[:]=1000
            for w in [2,3,4]:
                packets0=packets(z,[(x,s,c)],w)
                t,_=ask101(z,packets0,w,100000,11,100000,'micro',True)
                assert t[0]['found']
                rows.append(dict(n=n,i=i,width=w,**{k:v for k,v in t[0].items() if k!='cuts'}))
    write(HERE/('evidence/t105-check.csv' if CODE101=='tightShape' else 'evidence/t101-check.csv'),rows)
    print('small',len(rows),*[sum(x[k] for x in rows)for k in ['audit','feasible','proved','blocked','witness','nodes']],flush=True)
def real(label,group,widths,steps,arms,cap):
    rows=[];times=[];plots=[]
    for c in group:
        if memory()<1940:print('drain');break
        z,h=run.readcase(c);jobs,meta=given(c,z)
        if not jobs:continue
        for w in widths:
            items=packets(z,jobs,w)
            spec=dict(code=exe_info(CODE101)['source_sha'],h=h,w=w,budget=steps,arms=arms,cap=cap,packet=build.sha(json.dumps(items).encode()))
            path=HOME/(label+'_'+c+'_'+str(w)+'.json')
            if not path.exists():
                t,s=ask101(z,items,w,steps,arms,cap,label);dump(path,dict(spec=spec,rows=t,time=s))
            q=json.loads(path.read_text());assert q['spec']==spec
            times.append(dict(case=c,width=w,**q['time']))
            for i,d in enumerate(q['rows']):
                tag,key=meta[i];x,o,cuts=jobs[i];goal=angles.spell(x,o,cuts);score=sol(z,goal)[-1]
                if d['proved']:assert d['score']>=score-1.e-9
                row=dict(case=c,key=key,group=tag,width=w,ncuts=len(cuts),target=score,hit=int(d['score']>=score-1.e-9),
                    same=int(d['cuts']==cuts),initial=int(d['found'] and not d['top']),**{k:v for k,v in d.items() if k!='cuts'})
                rows.append(row)
                if tag=='strong' and w in [2,4]:plots.append(dict(case=c,key=key,sha=h,width=w,root=x,order=o,bins=items[i][2],proposed=d['cuts'],proved=d['proved']))
        print(c,len(rows),flush=True)
    out=[]
    for g in ['late','strong']:
        for w in widths:
            a=[x for x in rows if x['group']==g and x['width']==w]
            if not a:continue
            z=dict(group=g,width=w,n=len(a),**{k:sum(q[k] for q in a) for k in ['found','initial','proved','blocked','same','hit','witness']},
                open=sum(x['open']>0 for x in a),ms=np.median([x['ns']*1.e-6 for x in a]))
            out.append(z);print(z)
    for name,a in [('summary',out),('time',times),('events',rows)]:
        if a:write(HERE/'evidence'/(label+'-'+name+'.csv'),a)
    if plots:(HERE/'evidence'/(label+'-packets.jsonl')).write_text(''.join(json.dumps(x,separators=(',',':'))+'\n' for x in plots),encoding='utf8',newline='\n')
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','test','run']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--dev',default='0,1,2,3');a.add_argument('--widths',default='1,2,4,8');a.add_argument('--steps',type=int,default=24)
    a.add_argument('--arms',type=int,default=11);a.add_argument('--cap',type=int,default=16);a.add_argument('--label',default='t101')
    a.add_argument('--tight',action='store_true');p=a.parse_args()
    if p.tight:CODE101='tightShape'
    if p.make:build100()
    if p.test:small()
    if p.run:real(p.label,dev(*map(int,p.dev.split(','))),list(map(int,p.widths.split(','))),p.steps,p.arms,p.cap)
