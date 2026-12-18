"""T30. Costed full-frontier in-place test. No future data enters a query."""
from junction import *
def source():
    s=one(program(),'using namespace Junction;\nlong long tick()', (HERE/'slope.hpp').read_text()+'\nusing namespace Junction;\nlong long tick()')
    return one(s,'bool ok=query(cut,k-1,off,candidate);','Slope::solve(k,candidate);bool ok=true;')
def compile_new():
    s=source();return compile_cpp('slope',s,('T30',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def span(p,q):
    pos=np.argsort(p)
    high=-1;peak=0
    for j in q:
        x=int(pos[j-1]);peak=max(peak,high-x);high=max(high,x)
    return peak+1
def query(z,a,ks,name):
    jobs=[(i,[0]*k,0) for i in range(len(a)) for k in ks]
    path=DATA/(name+'.bin')
    binfile(z,a,jobs,path)
    st,out,err=invoke([BIN/'slope.exe'],path,timeout=120)
    assert st['exit']==0,(err,st)
    data=[]
    for line,(i,cut,f) in zip(out.decode().splitlines(),jobs,strict=True):
        w=line.split();p=a[i];q=list(map(int,w[11:]));k=len(cut)
        assert tuple(map(int,w[:4]))==(i,k,0,1)
        t=sol(z,q);root=sol(z,p)
        assert t[:3]==tuple(map(int,w[7:10])) and abs(float(w[10])-t[-1])<1.e-9
        assert span(p,q)<=k
        data.append(dict(i=i,k=k,setup=int(w[4]),ns=int(w[5]),labels=int(w[6]),order=q,valid=int(t[2]<=z.B),score=t[-1],delta=tangent(z,root,t)))
    return data,st
def tiny_slope():
    r=random.Random(491691);rng=np.random.default_rng(18280542);rows=[]
    for n in range(2,10):
        for t in range(12 if n<=7 else 5 if n==8 else 2):
            z=SimpleNamespace(n=n,Q=40313*n,p=rng.integers(1,10001,n),o=rng.integers(0,50001,n),q=rng.integers(1,10001,n),L=7813,B=10**15,
                    s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),
                    windows=np.array([(r.randint(0,j),r.randint(j,n-1)) for j in range(n)]),
                    edges=np.argwhere(np.triu(rng.random((n,n))<t*.038,1)))
            if t%3==0:z.windows[:]=[0,n-1]
            if t==1:z.o[:]=0
            if t==2:z.o[:]=50000;z.p[:]=10000
            root=list(range(1,n+1));v=sol(z,root)
            if t>0:z.B=v[2]
            ks=[3,5,7,9,11];a,_=query(z,[root],ks,'slope-small')
            opt=[0]*len(ks);counts=[0]*len(ks)
            for u in itertools.permutations(root):
                w=sol(z,u)
                if w is None:continue
                # Independent distance computation over all inverted pairs.
                x=1+max([0]+[i-j for k,i in enumerate(u) for j in u[k+1:]])
                cost=tangent(z,v,w)
                for i,k in enumerate(ks):
                    if x<=k:opt[i]=max(cost,opt[i]);counts[i]+=1
            assert [x['delta'] for x in a]==opt
            rows.append(dict(n=n,trial=t,total=math.factorial(n),**{'at'+str(k):counts[i] for i,k in enumerate(ks)},invalid=sum(1-x['valid'] for x in a)))
        print('checked',n,len(rows),flush=True)
    write(HERE/'evidence/slope-small.csv',rows)
def replay0(ks,name,group):
    rows=[];usage=[];late=[]
    full=read(HERE/'evidence/novelty.csv')
    for c in group:
        plans=[r for r in full if r['case']==c]
        if not plans:continue
        z,h=run.readcase(c);arr=loadraw(c,100,7,z.n)
        orders=[arr['a'][int(r['index'])-1].astype(int).tolist() for r in plans]
        ans,st=query(z,orders,ks,name)
        usage.append(dict(case=c,**st))
        for x in ans:
            m=plans[x['i']];r=orders[x['i']];y=arr['a'][int(m['index'])].astype(int).tolist()
            v=sol(z,r);g=sol(z,y)[-1]-v[-1]
            assert abs(float(m['gain'])-g)<1.e-8
            d=x['score']-v[-1] if x['valid'] else 0.
            q=dict(case=c,index=m['index'],interval=m['interval'],cuts=m['miss1'],distance=span(r,y),kind=m['kind'],width=x['k'],valid=x['valid'],exact=int(y==x['order']),reach=int(d>=g-1.e-9),gain=g,actual=d,ns=x['ns'],setup=x['setup'],labels=x['labels'],linear=x['delta'])
            rows.append(q)
            if float(m['interval'])>=10 and d>1.e-10:late.append(dict(**q,input_sha=h,order=' '.join(map(str,x['order']))))
        print('slope',c,len(plans),round(st['wall'],4),flush=True)
    write(HERE/'evidence'/(name+'-process.csv'),usage)
    write(WORK/(name+'-records.csv'),rows)
    if late:write(HERE/'evidence'/(name+'-late.csv'),late)
    summary=[]
    for lag in [0,1,10,30]:
        for k in ks:
            x=[r for r in rows if float(r['interval'])>=lag and r['width']==k]
            if not x:continue
            short=np.array([r['ns'] for r in x])/1.e6
            m=dict(lag=lag,width=k,n=len(x),domain=sum(r['distance']<=k for r in x),valid=sum(r['valid'] for r in x),exact=sum(r['exact'] for r in x),reach=sum(r['reach'] for r in x),wins=sum(r['actual']>1.e-10 for r in x),gain=sum(r['gain'] for r in x),actual=sum(max(0.,r['actual']) for r in x),cap=sum(min(r['gain'],max(0.,r['actual'])) for r in x),median_ms=float(np.median(short)),avg_ms=float(np.mean(short)),max_ms=float(np.max(short)))
            summary.append(m);print(m)
    write(HERE/'evidence'/(name+'-summary.csv'),summary)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--test',action='store_true');p.add_argument('--replay',action='store_true')
    p.add_argument('--ks',default='3,5,7,9');p.add_argument('--dev',default='0,1,2,3');p.add_argument('--label',default='t30')
    a=p.parse_args()
    if a.make:compile_new()
    if a.test:tiny_slope()
    if a.replay:replay0(list(map(int,a.ks.split(','))),a.label,dev(*map(int,a.dev.split(','))))
