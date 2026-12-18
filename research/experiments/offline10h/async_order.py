"""T33. Optimize event alignment, solve a single tangent, compare with independently enumerated domains."""
from junction import *
def source():
    s=program()
    s=one(s,'using namespace Junction;', (HERE/'schedule.hpp').read_text()+'\n'+(HERE/'calendar_dp.hpp').read_text()+'\nusing namespace Junction;')
    return s[:s.index('    int cases;rd(')]+r'''
    int cases;rd(&cases,1);
    using namespace Schedule;
    while(cases--){
        int q[5];rd(q,5);int i=q[0],j=q[1],method=q[2],budget=q[3],show=q[4];
        auto a=order[i].data(),b=order[j].data();
        auto t0=tick();warm(a);
        prepare(a,b);
        auto z=choose(a,b,method);
        auto t1=tick();
        Solution v;bool ok=solve(z,budget,v);
        auto t2=tick();
        printf("%d %d %d %llu %llu %d %lld %lld %d %d",i,j,method,z.sets,z.labels,z.peak,t1-t0,t2-t1,int(ok),ok?int(pool.size()-2):0);
        if(ok){
            printf(" %d %d %lld %.14f",v.g,v.e,v.cost,v.val);
            for(int l=1;l<=n;l++)printf(" %d",v.plan[l]);
        }
        if(show)for(int l=1;l<=n+n;l++)printf(" %d",event[l]);
        puts("");
    }
}
'''
def compile_new():
    s=source();return compile_cpp('async_order',s,('T33',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def query(z,a,pairs,name):
    path=DATA/(name+'.bin')
    binfile(z,a,[],path)
    with path.open('r+b') as f:
        f.seek(-4,2);np.array([len(pairs)],'<i4').tofile(f);np.array(pairs,'<i4').tofile(f)
    st,out,err=invoke([BIN/'async_order.exe'],path,timeout=150)
    assert st['exit']==0,(err,st)
    rows=[]
    for line,(i,j,method,budget,show) in zip(out.decode().splitlines(),pairs,strict=True):
        part=line.split();v=list(map(int,part[:10]))
        assert v[:3]==[i,j,method]
        d=dict(zip('a b mode sets bound peak plan_ns solve_ns ok labels'.split(),v))
        if d['ok']:
            y=list(map(int,part[14:14+z.n]));w=sol(z,y)
            assert w[:3]==tuple(map(int,part[10:13])) and abs(w[-1]-float(part[13]))<1.e-8
            d.update(order=y,valid=int(w[2]<=z.B),score=w[-1],delta=tangent(z,sol(z,a[i]),w))
        if show:d.update(events=list(map(int,part[-2*z.n:])))
        rows.append(d)
    return rows,st
def valuation(n,e):
    live=set();sets=1;trans=0
    for x in e:
        if x in live:
            u=len(live);sets+=1<<(u-1);trans+=((u+1)*(1<<(u-1)))//2;live.remove(x)
        else:live.add(x)
    assert not live
    return sets,trans
def allcost(n,p,q):
    v=[]
    for s in itertools.combinations(range(2*n),n):
        mask=set(s);a=iter(p);b=iter(q)
        events=[next(a if i in mask else b) for i in range(n*2)]
        v.append(valuation(n,events))
    return list(map(min,zip(*v)))
def direct(z,root,events):
    n=z.n;op=[-1]*(n+1);cl=op.copy()
    for j,x in enumerate(events):
        if op[x]<0:op[x]=j
        else:cl[x]=j
    forced=[(i,j) for i in root for j in root if cl[i]<op[j]]
    masks=set();lab=set();good=[];v=sol(z,root)
    for u in itertools.permutations(root):
        if any(u.index(i)>u.index(j) for i,j in forced):continue
        mask=0;masks.add(0)
        for x in u:mask|=1<<x;masks.add(mask);lab.add((mask,x))
        w=sol(z,u)
        if w:good.append(tangent(z,v,w))
    return len(masks),len(lab),max(good)
def micro():
    r=random.Random(167431);rng=np.random.default_rng(3244289);out=[]
    for n in range(2,9):
        for trial in range(10 if n<8 else 5):
            root=list(range(1,n+1));b=r.sample(root,n)
            if trial==0:b=root[:]
            if trial==1:b=root[::-1]
            z=SimpleNamespace(n=n,Q=9100*n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=62888,B=10**15,
                    s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),windows=np.array([(0,n-1) if trial<3 else (r.randint(0,j),r.randint(j,n-1)) for j in range(n)]),
                    edges=np.argwhere(np.triu(rng.random((n,n))<trial*.066,1)))
            if trial==2:z.o[:]=0
            if trial>2:z.B=sol(z,root)[2]
            ans,_=query(z,[root,b],[(0,1,method,100000,1) for method in range(3)],'t33-small')
            exact=allcost(n,root,b)
            assert [ans[0]['sets'],ans[1]['bound']]==exact
            for y in ans:
                assert direct(z,root,y['events'])==(y['sets'],y['bound'],y['delta'])
                if trial<3 and not len(z.edges):assert y['bound']==y['labels']
            out.append(dict(n=n,trial=trial,orders=math.factorial(n),paths=math.comb(2*n,n),min_sets=exact[0],min_labels=exact[1],sync=ans[2]['bound']))
        print('checks',n,len(out),flush=True)
    write(HERE/'evidence/t33-small.csv',out)
def replay(label,budget,past):
    out=[];usage=[];adv=[]
    for c in dev():
        pack=sections(c,500)
        if not pack:continue
        z,h,perms,neigh,samples=pack
        orders=[];jobs=[];meta=[]
        for q,old,new,cut in samples:
            t=int(q['index']);i=len(orders)
            orders.extend([old,new])
            for prior in past:
                if prior==0:j=i+1
                else:j=len(orders);orders.append(perms[max(t-prior-1,0)].tolist())
                for mode in [1,2]:
                    jobs.append((i,j,mode,budget if mode==1 else 0,0));meta.append((q,prior))
        ans,st=query(z,orders,jobs,label)
        for j in range(0,len(ans),2):
            a,b=ans[j:j+2];q,prior=meta[j]
            assert a['bound']<=b['bound']
            wins=a['valid'] if a['ok'] else 0
            if a['ok']:
                r=sol(z,orders[a['a']])
                assert a['delta']>=tangent(z,r,sol(z,orders[a['b']]))
            gain=float(q['gain']);x=a['score']-float(q['before']) if wins else 0.
            row=dict(case=c,index=q['index'],lag=q['interval'],prior=prior,reward=gain,actual=max(0.,x),equal=int(wins and orders[a['a']+1]==a['order']),met=int(x>=gain-1.e-9),sync=b['bound'],sync_peak=b['peak'],**{k:a[k] for k in ['sets','bound','peak','plan_ns','solve_ns','ok','labels']},valid=wins)
            out.append(row)
            if float(q['interval'])>=10 and prior>0 and x>1.e-9:adv.append(dict(**row,input_sha=h,score=a['score'],order=' '.join(map(str,a['order']))))
        usage.append(dict(case=c,**st));print(c,len(samples),round(st['wall'],3),flush=True)
    write(WORK/(label+'-records.csv'),out)
    if adv:write(WORK/(label+'-late.csv'),adv)
    write(HERE/'evidence'/(label+'-process.csv'),usage)
    agg=[]
    for t in (0,1,10,30):
        for prior in past:
            q=[x for x in out if float(x['lag'])>=t and x['prior']==prior]
            yes=[x for x in q if x['ok']]
            if not q:continue
            d=dict(lag=t,prior=prior,n=len(q),fit=len(yes),sync_fit=sum(x['sync']<=budget and x['sync_peak']<=20 for x in q),valid=sum(x['valid'] for x in q),exact=sum(x['equal'] for x in q),reach=sum(x['met'] for x in q),gain=sum(x['reward'] for x in q),cap=sum(min(x['reward'],x['actual']) for x in q),achieved=sum(x['actual'] for x in q),median_sync=np.median([x['sync'] for x in q]),median_opt=np.median([x['bound'] for x in q]),median_ns=np.median([x['plan_ns']+x['solve_ns'] for x in yes]) if yes else 0)
            agg.append(d);print(d,flush=True)
    write(HERE/'evidence'/(label+'-summary.csv'),agg)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--replay',action='store_true')
    a.add_argument('--past',default='0,1');a.add_argument('--budget',type=int,default=800000);a.add_argument('--label',default='t33')
    p=a.parse_args()
    if p.make:compile_new()
    if p.test:micro()
    if p.replay:replay(p.label,p.budget,list(map(int,p.past.split(','))))
