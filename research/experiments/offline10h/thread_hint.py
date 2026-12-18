"""T59. Minimum length of a separately named subsequence under a fixed old-index span."""
from junction import *
import bisect
BASE=WORK/'thread';BASE.mkdir(exist_ok=True)
def source():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'thread.hpp').read_text()+'\n'+s[j:]
    return s+r'''
    int count;rd(&count,1);
    for(int t=0;t<count;t++){
        int i,k,w,e[N];rd(&i,1);rd(&k,1);rd(&w,1);rd(e,k);
        auto start=tick();warm(order[i].data());Solution q;
        bool ok=ThreadDP::solve(e,k,w,q);using namespace ThreadDP;
        printf("%d %d %d %d %d %lld %lld %lld %lld %lld",i,k,w,ok,invalid,tick()-start,states,cells,values,tested);
        if(ok){
            printf(" %d %d %lld %.14f",q.g,q.e,q.cost,q.val);
            for(int j=1;j<=n;j++)printf(" %d",q.plan[j]);
        }
        puts("");
    }
}
'''
def make():
    body=source()
    return compile_cpp('thread_dp',body,('T59',build.sha(body.encode())),['-O3','-std=gnu++23','-march=native'])
def minimal(p,q,w):
    # Left vertex i may be matched to j once its age is >=w and v[i]>v[j].
    rank={x:i for i,x in enumerate(q)};v=[rank[x] for x in p];n=len(p)
    active=[];ml=[-1]*n;mr=[-1]*n
    for j,x in enumerate(v):
        if j>=w:bisect.insort(active,(v[j-w],j-w))
        h=bisect.bisect_right(active,(x,n))
        if h<len(active):
            a,i=active.pop(h);ml[i]=j;mr[j]=i
    l={i for i,x in enumerate(ml) if x<0};r=set()
    stack=list(l)
    while stack:
        i=stack.pop()
        for j in range(i+w,n):
            if v[j]>=v[i] or j in r:continue
            r.add(j);a=mr[j];assert a>=0
            if a not in l:l.add(a);stack.append(a)
    keep=l-r
    e=[x for i,x in enumerate(p) if i not in keep]
    # The matching defines n-|e| vertex-disjoint chains. Keeping one
    # vertex per chain is necessary, and here an antichain meets that count.
    assert len(e)==sum(x>=0 for x in ml)
    top=-1
    for j in range(n):
        if j-w in keep:top=max(top,v[j-w])
        if j in keep:assert v[j]>top
    return e,sorted(e,key=rank.get),[(i,j) for i,j in enumerate(ml) if j>=0]
def fits(p,q,e,w):
    special=set(e);seq=[x for x in q if x in special]
    if seq!=e:return False
    slot={x:i for i,x in enumerate(q)};highest=-1
    for i,x in enumerate(p):
        if i>=w and p[i-w] not in special:highest=max(highest,slot[p[i-w]])
        if x not in special and highest>slot[x]:return False
    return True
def batch(z,a,jobs,label):
    f=BASE/(label+'.bin');binfile(z,a,[],f)
    with f.open('r+b') as out:
        out.seek(-4,2);np.array([len(jobs)],'i4').tofile(out)
        for i,e,w in jobs:np.array([i,len(e),w,*e],'i4').tofile(out)
    t,o,err=invoke([BIN/'thread_dp.exe'],f,timeout=200)
    assert t['exit']==0,(t,err)
    rows=[]
    for (i,e,w),r in zip(jobs,o.decode().splitlines(),strict=True):
        k=r.split();v=dict(zip('i size w ok skipped ns states cells values tested'.split(),map(int,k[:10]),strict=True))
        assert [v['i'],v['size'],v['w']]==[i,len(e),w]
        if v['ok']:
            y=list(map(int,k[14:]));p=a[i]
            assert fits(p,y,e,w)
            u=sol(z,y)
            assert u and u[:3]==tuple(map(int,k[10:13])) and abs(u[3]-float(k[13]))<1.e-9
            v.update(valid=int(u[2]<=z.B),score=u[3],cost=u[2],gain=u[3]-sol(z,p)[3],order=y,delta=tangent(z,sol(z,p),u))
        rows.append(v)
    return rows,t
def tiny():
    rng=np.random.default_rng(579192);r=random.Random(137514);rows=[]
    for n in range(2,9):
        for k in range(14):
            p=r.sample(range(1,n+1),n);q=r.sample(p,n);ix=np.argsort(p);iy=np.argsort(q)
            arcs0=[(i,j) for i in range(n) for j in range(n) if ix[i]<ix[j] and iy[i]<iy[j] and r.random()<.07*(k%6)]
            z=SimpleNamespace(n=n,Q=918*n,L=197,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
               s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=np.array(arcs0,dtype=int).reshape(-1,2),
               windows=np.array([(0,n-1) if k%2==0 else (r.randint(0,min(t,u)),r.randint(max(t,u),n-1)) for t,u in zip(ix,iy)]))
            if k>=5:z.B=sol(z,p)[2]
            jobs=[]
            for w in range(1,min(n,5)+1):
                old,e,m=minimal(p,q,w)
                b=min(len(x) for j in range(n+1) for x in itertools.combinations(q,j) if fits(p,q,list(x),w))
                assert b==len(e)
                jobs.extend([(0,e,w),(0,old,w)])
            jobs.extend([(0,q,1),(0,[],min(8,n)),(0,r.sample(p,r.randint(0,n)),r.randint(1,5))])
            z0,t=batch(z,[p],jobs,'tiny')
            u=np.array(list(itertools.permutations(range(1,n+1))),dtype=int);v=u-1;rank=np.argsort(v)
            valid=np.all((rank>=z.windows[:,0])&(rank<=z.windows[:,1]),axis=1)
            for i,j in arcs0:valid&=rank[:,i]<rank[:,j]
            pp=u[valid];v=v[valid];r0=rank[valid]
            dg=(z.s[v[:,:-1],v[:,1:]].sum(axis=1)+z.Q).tolist()
            risk=z.r[v[:,:-1],v[:,1:]].sum(axis=1).tolist()
            cost=((z.L+z.o[v].cumsum(1)-z.o[v])*z.p[v]+z.o[v]*z.q[v]).sum(1).tolist()
            root=sol(z,p);scores=np.array([tangent(z,root,(a,b,c,0)) for a,b,c in zip(dg,risk,cost)],object)
            total=0
            for (i,e,w),x in zip(jobs,z0,strict=True):
                good=np.ones(len(v),bool)
                for a,b in zip(e,e[1:]):good&=r0[:,a-1]<r0[:,b-1]
                for j in range(n):
                    for h in range(j+w,n):
                        if p[j] not in e and p[h] not in e:good&=r0[:,p[j]-1]<r0[:,p[h]-1]
                total+=int(good.sum())
                assert x['ok']==good.any() and (not x['ok'] or x['delta']==scores[good].max()),(p,q,w,e,x,good.sum())
            rows.append(dict(n=n,k=k,orders=len(u),allowed=len(v),jobs=len(jobs),tested=total,over=sum(x.get('valid',1)==0 for x in z0),empty=sum(not x['ok'] for x in z0)))
        print(n,len(rows),sum(x['tested'] for x in rows),flush=True)
    write(HERE/'evidence/t59-micro.csv',rows)
def transitions(late=False):
    if late:
        a=collections.defaultdict(list)
        for x in read(HERE/'evidence/novelty.csv'):
            if float(x['interval'])>=10:a[x['case']].append((int(x['index']),float(x['interval'])))
        for c,g in a.items():
            z,h=run.readcase(c);t=loadraw(c,100,7,z.n)
            for i,gap in g:yield c,str(i),gap,t[i-1]['a'].tolist(),t[i]['a'].tolist()
        return
    for x in read(HERE/'evidence/t43-final.csv'):
        if int(x['events'])==0:continue
        c=x['case'];p=WORK/'elite/t43'/(c+'-'+x['version']+'.txt');assert sha(p)==x['trace_sha']
        z=np.loadtxt(p)[:,4:].astype(int)
        yield c,x['version'],float(x['first']),z[0].tolist(),z[1].tolist()
def real(label,late,widths,repeat=1):
    rows=[];time0=[];witness=[]
    for c,tag,gap,p,q in transitions(late):
        if memory()<1870:break
        z,h=run.readcase(c)
        old=sol(z,p);new=sol(z,q);s,t=arcs(np.stack([p,q]));cuts=int(np.sum(s!=t))
        info=[];jobs=[];proof=[]
        for w in widths:
            a=time.perf_counter()
            x,y,m=minimal(p,q,w);ms=(time.perf_counter()-a)*1000
            proof.append(dict(w=w,marked=x,order=y,matching=m))
            for mode,e in enumerate([[],x,y]):
                info.append(dict(mode=mode,w=w,derive_ms=ms))
                jobs.append((0,e,w))
        spec=dict(input=h,root=build.sha(np.array(p,'i4').tobytes()),target=build.sha(np.array(q,'i4').tobytes()),code=exe_info('thread_dp')['source_sha'],widths=widths,repeat=repeat)
        m=BASE/(label+'_'+c+'_'+tag+'.json')
        if not m.exists():
            seq,t=batch(z,[p],jobs*repeat,label);dump(m,dict(spec=spec,seq=seq,usage=t))
        saved=json.loads(m.read_text());assert saved['spec']==spec
        seq=saved['seq'];time0.append(dict(case=c,tag=tag,**saved['usage']))
        for i,j in enumerate(info):
            x=seq[i];rep=seq[i::len(jobs)]
            assert all(x.get('order')==r.get('order') for r in rep)
            if j['mode']==2 and not x['skipped']:assert x['ok'] and x['delta']>=tangent(z,old,new)
            if j['mode']<=1 and not x['skipped']:assert x['ok'] and x['delta']>=0
            hit=int(x.get('valid',False) and x['score']+1.e-9>=new[3])
            rows.append(dict(case=c,tag=tag,wait=gap,cuts=cuts,root=old[3],target=new[3],target_gain=new[3]-old[3],**j,
                hit=hit,same=int(x.get('order')==q),bits=math.log2(math.comb(z.n,x['size']))+(math.lgamma(x['size']+1)/math.log(2) if j['mode']==2 else 0.),
                median_ns=statistics.median(r['ns'] for r in rep),**{k:v for k,v in x.items() if k not in ['w','order','i']}))
        witness.append(dict(case=c,tag=tag,input=h,root=p,target=q,proof=proof))
        print(c,tag,cuts,[(x['w'],x['size'],x['hit'],round(x['median_ns']/1e6,2)) for x in rows[-len(info):] if x['mode']==2],flush=True)
    if rows:
        write(HERE/'evidence'/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-usage.csv'),time0)
        if not late:(HERE/'evidence'/(label+'-proof.jsonl')).write_text(''.join(json.dumps(x,separators=(',',':'))+'\n' for x in witness),newline='\n')
if __name__=='__main__':
    a=argparse.ArgumentParser()
    for k in ['make','test','rich','late']:a.add_argument('--'+k,action='store_true')
    a.add_argument('--label',default='t59');a.add_argument('--widths',default='1,3,5,7');a.add_argument('--rep',type=int,default=1)
    q=a.parse_args()
    if q.make:make()
    if q.test:tiny()
    w=list(map(int,q.widths.split(',')))
    if q.rich or q.late:real(q.label,q.late,w,q.rep)
