"""T89. Sparse tight-window multipliers. Only final integer re-separation is a certificate."""
from laminar import *
Y0=WORK/'zeroprice';Y0.mkdir(exist_ok=True)
fields='index ns phase iterations active clipped rows initial allowed last first_max gate_max last_max independent obstruction'.split()
def buildzero():
    h='\n'.join((HERE/f).read_text() for f in ['weave.hpp','parking.hpp','zero_price.hpp'])
    tail=r'''
    int dummy,passes,sweeps;rd(&dummy,1);rd(&passes,1);rd(&sweeps,1);
    auto print=[&](auto &&self,H w)->void{if(w<0)putchar('-'),w=-w;if(w>=10)self(self,w/10);putchar('0'+w%10);};
    for(int z=0;z<h;z++){
        auto st=tick();warm(order[z].data());Zero::decide(passes,sweeps);
        using namespace Zero;
        printf("%d %lld %d %d %d %d %d %d %d %d",z,tick()-st,phase,iter,points,clipped,int(rows.size()),plain,allowed,worst);
        for(H v:{firstMax,gateMax,lastMax,other,block}){putchar(' ');print(print,v);}
        for(int i=1;i<=n;i++)printf(" %lld",mu[i]);
        if(block)for(int i=1;i<=n;i++)printf(" %d",hole[i]);
        puts("");fflush(stdout);
    }
}
'''
    s=glue(h,tail)
    return compile_cpp('zeroPrice',s,('T89',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def bound(z,p):
    """Strengthen every release/deadline along the DAG in original position numbering."""
    l=z.windows[:,0].copy()+1;h=z.windows[:,1].copy()+1
    pred=[[] for _ in p]
    for i,j in z.edges:pred[j].append(i)
    for j in p:
        for i in pred[j-1]:l[j-1]=max(l[j-1],l[i]+1)
    for j in reversed(p):
        for i in pred[j-1]:h[i]=min(h[i],h[j-1]-1)
    return l[np.array(p)-1],h[np.array(p)-1]
def compatible(z,p,c,L,R):
    n=len(p);idx=np.argsort(np.array(p)-1);q=[idx[i-1]+1 for i in c]
    d=np.argsort(q)+1-np.arange(1,n+1)
    # At most one descent in inverse positions is a single merge.
    pos=d+np.arange(1,n+1)
    single=sum(pos[:-1]>pos[1:])<=1
    if len(z.edges) and np.any(pos[idx[z.edges[:,0]]] >= pos[idx[z.edges[:,1]]]):return d,False,single
    first=np.rint(np.r_[0,L,n+1]).astype(int);last=np.rint(np.r_[0,R,n+1]).astype(int)
    for i,j in zip([0]+q,q+[n+1]):
        if max(first[i]+1,first[j])>min(last[i]+1,last[j]):return d,False,single
    return d,True,single
def ask(z,a,label,passes,loops):
    path=Y0/(label+'.bin');binfile(z,a,[],path)
    with path.open('ab') as f:np.array([passes,loops],'<i4').tofile(f)
    t,out,e=invoke([BIN/'zeroPrice.exe'],path,timeout=240)
    assert t['exit']==0,(t,e)
    rows=[]
    for i,(x,row) in enumerate(zip(a,out.decode().splitlines(),strict=True)):
        bits=list(map(int,row.split()))
        v=dict(zip(fields,bits[:len(fields)],strict=True));mu=bits[len(fields):len(fields)+z.n];q=bits[len(fields)+z.n:]
        assert v['index']==i and v['independent']==v['last_max'] and v['gate_max']<=v['first_max']
        L,R=bound(z,x)
        for j,b in enumerate(mu,1):
            if b>0:assert L[j-1]==j
            if b<0:assert R[j-1]==j
        assert bool(q)==(v['phase']==3)
        if q:
            d,ok,single=compatible(z,x,q,L,R);assert single and ok
            index=np.arange(1,z.n+1)
            assert np.all(d[L==index]>=0) and np.all(d[R==index]<=0)
            w=SimpleNamespace(**vars(z));w.windows=np.array([[0,z.n-1]]*z.n)
            assert tangent(z,sol(z,x),sol(w,q))==v['obstruction']>0
        v['prices']=' '.join(str(j)+':'+str(k) for j,k in enumerate(mu,1) if k)
        v['sample']=' '.join(map(str,q));rows.append(v)
    return rows,t
def micro():
    g=np.random.default_rng(3789197)
    rows=[];seed=12
    for n in range(2,11):
        for i in range(8):
            z,a=cases_micro(n,g)
            z.edges=a[np.argwhere(np.triu(g.random((n,n))<(i%3)*.14,1))]
            for k,x in enumerate(a):
                if not i%2 or g.random()<.3:z.windows[x]=[g.integers(k+1),g.integers(k,n)]
            if i==6:z.s[:]=65000;z.r[:]=500
            p=(a+1).tolist()
            out,t=ask(z,[p],'small',6,20);v=out[0];l,r=bound(z,p)
            mu=[0]*n
            for q in v['prices'].split():
                k,b=map(int,q.split(':'));mu[k-1]=b
            old=sol(z,p);z.windows[:]=[0,n-1]
            titles=set();one=two=three=0
            for m in range(1,n):
                for select in itertools.combinations(range(n),m):
                    take=set(select);b=[p[0]]*n;x=0;y=m
                    for j in range(n):
                        if j in take:b[j]=p[x];x+=1
                        else:b[j]=p[y];y+=1
                    if tuple(b) in titles:continue
                    titles.add(tuple(b))
                    w=sol(z,b)
                    if not w:continue
                    d,ok,single=compatible(z,p,b,l,r);assert single
                    score=tangent(z,old,w);one=max(one,score)
                    if ok:
                        two=max(two,score)
                        three=max(three,score+int(z.B)*sum(int(t)*k for t,k in zip(d,mu)))
            assert (one,two,three)==(v['first_max'],v['gate_max'],v['last_max']),(n,i,one,two,three,v)
            rows.append(dict(n=n,trial=i,orders=len(titles),**v))
    write(HERE/'evidence/t89-small.csv',rows)
    print('small',len(rows),sum(x['orders'] for x in rows),collections.Counter(x['phase'] for x in rows))
def real(label,suite,passes,loops):
    obs=[];times=[]
    for c in dev():
        if memory()<2050:print('drain');break
        z,h,a,tags=triad.subset(c,suite,1)
        spec=dict(input=h,source=exe_info('zeroPrice')['source_sha'],root=build.sha(np.array(a,'i4').tobytes()),p=passes,k=loops)
        path=Y0/(label+'_'+c+'.json')
        if not path.exists():
            r,t=ask(z,a,label,passes,loops);dump(path,dict(spec=spec,rows=r,t=t))
        item=json.loads(path.read_text());assert item['spec']==spec
        v=item['rows'][0]
        obs.append(dict(case=c,**spec,**v));times.append(dict(case=c,**item['t']))
        print(c,v['phase'],v['initial'],v['allowed'],v['last'],v['iterations'],item['t']['cpu'],flush=True)
    write(HERE/'evidence'/(label+'-records.csv'),obs);write(HERE/'evidence'/(label+'-time.csv'),times)
    print('real',len(obs),collections.Counter(x['phase'] for x in obs),sum(x['cpu'] for x in times))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--suite')
    a.add_argument('--label',default='t89');a.add_argument('--passes',type=int,default=9);a.add_argument('--loops',type=int,default=48)
    p=a.parse_args()
    if p.make:buildzero()
    if p.test:micro()
    if p.suite:real(p.label,p.suite,p.passes,p.loops)
