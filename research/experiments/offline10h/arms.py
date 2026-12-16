"""T34. Buy reach in an interval order. Exact flow for the nomination weights."""
from async_order import *
import async_order as ao
HEADER=r'''
namespace Arms{
void price(vector<vector<int>>& data,int i,int j,int method){
    int *a=data[i].data();static int t[N];
    for(int x=1;x<=n;x++)fill(preset[x]+1,preset[x]+n+1,0);
    for(int b=j;b<i;b++){
        for(int k=1;k<=n;k++)t[data[b][k]]=k;
        for(int x=1;x<=n;x++){
            int y=t[a[x]],d=abs(x-y);
            if(x==y)continue;
            int gain=(method==1||method==3||method==6)?100:method==4?max(1,128/(i-b)):int(sqrt(d)*100.);
            preset[x][y]+=gain;
        }
    }
    for(int x=1;x<=n;x++)for(int dir:{-1,1}){
        int v=0,last=0;
        for(int z=x+dir;z>0&&z<=n;z+=dir){
            int g=preset[x][z],d=abs(z-x);v+=g;
            if(method==5||method==6)v+=(d<=7?(8-d)*14:0);
            preset[x][z]=v!=last?v:0;last=v;
        }
    }
}
}
'''
def program2():
    s=ao.source()
    s=one(s,'#include <cstdio>','#include <cstdio>\n#include <queue>')
    s=one(s,'using namespace Junction;\nlong long tick()', (HERE/'arms.hpp').read_text()+'\n'+HEADER+'\nusing namespace Junction;\nlong long tick()')
    i=s.index('        prepare(a,b);')
    s=s[:i]+r'''        int k=method/10;method%=10;
        int best=0;
        if(method==0){
            for(int x=1;x<=n;x++)Arms::left[x]=x,Arms::right[x]=min(n,x+k-1);
        }else{
            Arms::price(order,i,j,method);best=Arms::optimize(k);
        }
        auto z=Arms::alignment(a);assert(z.peak<=k);
        auto t1=tick();
        Solution v;bool ok=solve(z,budget,v);
        auto t2=tick();
        printf("%d %d %d %llu %llu %d %lld %lld %d %d %d",i,j,k*10+method,z.sets,z.labels,z.peak,t1-t0,t2-t1,int(ok),ok?int(pool.size()-2):0,best);
        if(ok){
            printf(" %d %d %lld %.14f",v.g,v.e,v.cost,v.val);
            for(int l=1;l<=n;l++)printf(" %d",v.plan[l]);
        }
        if(show){
          for(int l=1;l<=n+n;l++)printf(" %d",event[l]);
          for(int l=1;l<=n;l++)for(int k=1;k<=n;k++)printf(" %d",Arms::preset[l][k]);
        }
        puts("");
    }
}
'''
    return s
def runq(z,a,pairs,name):
    path=DATA/(name+'.bin');binfile(z,a,[],path)
    with path.open('r+b') as f:
        f.seek(-4,2);np.array([len(pairs)],'<i4').tofile(f);np.array(pairs,'<i4').tofile(f)
    st,out,err=invoke([BIN/'arms.exe'],path,timeout=180);assert st['exit']==0,(err,st)
    rows=[]
    for line,(i,j,method,budget,show) in zip(out.decode().splitlines(),pairs,strict=True):
        part=line.split();v=list(map(int,part[:11]));assert v[:3]==[i,j,method]
        d=dict(zip('a b mode sets bound peak plan_ns solve_ns ok labels flow'.split(),v))
        if d['ok']:
            y=list(map(int,part[15:15+z.n]));w=sol(z,y)
            assert w[:3]==tuple(map(int,part[11:14])) and abs(w[-1]-float(part[14]))<1.e-8
            d.update(order=y,valid=int(w[2]<=z.B),score=w[-1],delta=tangent(z,sol(z,a[i]),w))
        if show:
            n=z.n;d['events']=list(map(int,part[-n*n-2*n:-n*n]))
            d['price']=np.array(part[-n*n:],int).reshape(n,n)
        rows.append(d)
    return rows,st
def verify_flow(p,cap):
    n=len(p)
    choices=[[(0,0)]+[(sum(1<<h for h in range(j,i) if j<i) if j<i else sum(1<<h for h in range(i+1,j+1)),int(p[i,j])) for j in range(n) if p[i,j]>0 and (j-i)*s>0] for i in range(n) for s in [-1,1]]
    a=[1]*n;best=0;done=0
    def visit(i,v):
        nonlocal best,done
        if i==len(choices):best=max(best,v);done+=1;return
        for mask,w in choices[i]:
            k=[x for x in range(n) if mask>>x&1]
            if any(a[x]>=cap for x in k):continue
            for x in k:a[x]+=1
            visit(i+1,v+w)
            for x in k:a[x]-=1
    visit(0,0)
    return best,done
def tiny():
    r=random.Random(53186711);rng=np.random.default_rng(4932377);rows=[]
    for n in range(2,7):
        for trial in range(6):
            root=list(range(1,n+1));a=[r.sample(root,n) for _ in range(4)]+[root]
            z=SimpleNamespace(n=n,Q=41000*n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=8317,B=10**15,
                    s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),windows=np.array([(0,n-1) if trial<2 else (r.randint(0,j),r.randint(j,n-1)) for j in range(n)]),
                    edges=np.argwhere(np.triu(rng.random((n,n))<trial*.06,1)))
            cases=[(4,0,k*10+mode,100000,1) for mode in [1,4,5] for k in [1,2,3]]
            obs,_=runq(z,a,cases,'arms-micro')
            for q in obs:
                x,size=verify_flow(q['price'],q['mode']//10)
                assert x==q['flow'],(q,x)
                assert direct(z,root,q['events'])==(q['sets'],q['bound'],q['delta'])
                rows.append(dict(n=n,trial=trial,mode=q['mode'],cost=x,configs=size,labels=q['labels']))
        print(n,len(rows),flush=True)
    write(HERE/'evidence/t34-small.csv',rows)
def replay(label,widths,lag):
    rows=[];timings=[];proofs=[]
    for c in dev():
        pack=sections(c,500)
        if not pack:continue
        z,h,perms,neigh,samples=pack
        a=[];jobs=[];spec=[]
        for q,old,new,_ in samples:
            if float(q['interval'])<lag:continue
            t=int(q['index']);i=len(a)
            a.extend(perms[max(0,t-33):t-1].tolist());a.extend([old,new,old])
            parent=len(a)-3;teacher=len(a)-1
            for k in widths:
                for s0 in range(7):
                    if s0 in [1,2]:find=(teacher,teacher-1)
                    else:find=(parent,i)
                    jobs.append((*find,k*10+s0,5000000,0));spec.append(q)
        if not jobs:continue
        ans,st=runq(z,a,jobs,label);timings.append(dict(case=c,**st))
        for x,q in zip(ans,spec,strict=True):
            assert x['ok']
            gain=x['score']-float(q['before']) if x['valid'] else 0.
            rows.append(dict(case=c,index=q['index'],mode=x['mode'],lag=q['interval'],goal=float(q['gain']),actual=max(0.,gain),hit=int(gain>=float(q['gain'])-1.e-9),**{k:x[k] for k in ['labels','bound','peak','flow','plan_ns','solve_ns','valid']}))
        print(c,len(jobs),round(st['wall'],2),flush=True)
    write(WORK/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-time.csv'),timings);agg=[]
    for k in sorted(set(x['mode'] for x in rows)):
        q=[x for x in rows if x['mode']==k]
        d=dict(mode=k,n=len(q),valid=sum(x['valid'] for x in q),hit=sum(x['hit'] for x in q),wins=sum(x['actual']>1.e-9 for x in q),cap=sum(min(x['goal'],x['actual']) for x in q),actual=sum(x['actual'] for x in q),goal=sum(x['goal'] for x in q))
        d.update({j:np.median([x[j] for x in q]) for j in ['labels','plan_ns','solve_ns','peak']})
        agg.append(d);print(k,d['hit'],d['wins'],round(d['cap'],6),round(d['actual'],6))
    write(HERE/'evidence'/(label+'-summary.csv'),agg)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--replay',action='store_true')
    a.add_argument('--label',default='t34');a.add_argument('--widths',default='7,11');a.add_argument('--lag',type=float,default=10)
    p=a.parse_args()
    if p.make:
        s=program2();compile_cpp('arms',s,('T34',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
    if p.test:tiny()
    if p.replay:replay(p.label,list(map(int,p.widths.split(','))),p.lag)
