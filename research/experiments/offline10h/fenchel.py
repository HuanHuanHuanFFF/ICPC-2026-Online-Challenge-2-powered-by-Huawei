"""T22c. Upper bound all possible completions of an open bridge and verify it against exact search."""
from strand import *
import strand
def accelerated():
    t=source()
    find=one
    t=find(t,'    void visit(int source', (HERE/'fenchel.hpp').read_text()+'\n    void visit(int source')
    t=find(t,'order[t]=y;seen[y]=true;due[hi[y]]--;','order[t]=y;seen[y]=true;due[hi[y]]--;sp+=P[y];diagonal+=I(O[y])*P[y];')
    t=find(t,'seen[y]=false;due[hi[y]]++;','seen[y]=false;due[hi[y]]++;sp-=P[y];diagonal-=I(O[y])*P[y];')
    t=find(t,'++enters;',r'''++enters;
        if(picked>=0&&!(t&3)&&reject(left,right,cost,o)){++pruned;return;}''')
    t=find(t,'mark[c]=1;put(A[u]);\n                mark[c]=2;put(B[u]);',r'''I w=spare;
                mark[c]=1;spare=w+scoreA[c]-maximum[c];put(A[u]);
                mark[c]=2;spare=w+scoreB[c]-maximum[c];put(B[u]);spare=w;''')
    t=find(t,'if(novel)for(picked=0;',r'''if(novel)setupBound();
        if(novel)for(picked=0;''')
    t=find(t,'start=v[slot];','start=v[slot];prepareRun();if(spare+fore[len-2]<0)continue;')
    t=find(t,'steps0,steps0,plain,enters,branch,reached','steps0,steps0,plain,enters,pruned,reached')
    return t
def fast2(z,orders,jobs,path,timeout=100):
    make_file(z,orders,jobs,path)
    st,out,err=invoke([BIN/'fenchel.exe'],path,timeout=timeout)
    if st['exit']:raise ValueError((path,st,err[:500]))
    data=[]
    for job,line in zip(jobs,out.decode().splitlines(),strict=True):
        a=line.split()
        s=[int(x) if not 12<=i<16 else float(x) for i,x in enumerate(a[:18])]
        r=dict(zip(FIELDS,s));assert tuple(s[:3])==tuple(job)
        r['order']=list(map(int,a[18:]))
        assert r['legal0']>=1 and r['legal']>=r['legal0']
        data.append(r)
    return data,st
def quick():
    from types import SimpleNamespace
    rng=np.random.default_rng(97172147)
    result=[]
    for n in [4,7,10,18,30,48,120,300,500]:
        for t in range(5):
            z=SimpleNamespace(n=n,L=200000,B=10**15,Q=n*50000,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),
                o=rng.integers(0,50001,n),s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),
                edges=np.zeros((0,2),int),windows=np.tile(np.array([[0,n-1]]),(n,1)))
            if t==1:z.o[:]=0
            if t==2:z.o[:]=50000;z.p[:]=10000
            order=np.argsort(z.o/z.p)
            q0=order.copy()
            for _ in range(min(13,n//2)):
                a,b=sorted(map(int,rng.integers(0,n,2)));q0[a],q0[b]=q0[b],q0[a]
            orders=[(order+1).tolist(),(q0+1).tolist()]
            if t>=3:z.B=int(max(bench.score(z,x)['cost'] for x in [order,q0]))
            if t==4:
                for p in [order,q0]:
                    z.s[p[:-1],p[1:]]=100000;z.r[p[:-1],p[1:]]=0
            a,s1=strand.fast(z,orders,[(0,1,1)],BASE/'toy-fenchel.bin')
            b,s2=fast2(z,orders,[(0,1,1)],BASE/'toy-fenchel.bin')
            a=a[0];b=b[0];validate(b,z,orders)
            assert a['best']==b['best'] and a['pair']==b['pair'],(n,t,a,b)
            result.append(dict(n=n,t=t,full=a['count'],new=b['count'],prune=b['even'],best=b['best'],secs0=s1['cpu'],secs1=s2['cpu']))
    write(HERE/'evidence'/'fenchel-test.csv',result)
    print('quick',len(result),sum(r['full'] for r in result),sum(r['new'] for r in result))
def run_free(skip,count):
    db=archive();folder=BASE/'free';folder.mkdir(exist_ok=True)
    names=[c for c in dev() if '-free' in c][skip:skip+count]
    values=[];rows=[]
    for c in names:
        z,h=run.readcase(c);arr=sorted([(-score(z,x),j,x) for j,(_,x) in enumerate(db[c])])
        order=[k[2] for k in arr];ref=-arr[0][0]
        jobs=[(i,j,1) for i in range(len(arr)) for j in range(i+1,len(arr))]
        meta=folder/(c+'.json')
        if not meta.exists():
            entries,t=fast2(z,order,jobs,meta.with_suffix('.bin'),timeout=660)
            dump(meta,dict(exe=sha(BIN/'fenchel.exe'),input_sha=h,rows=entries,stats=t))
        m=json.loads(meta.read_text())
        assert m['exe']==sha(BIN/'fenchel.exe') and h==m['input_sha']
        a=m['rows']
        control=BASE/('t22unfiltered_'+c+'.json')
        delta0=-1
        if control.exists():
            b=json.loads(control.read_text())
            assert len(a)==len(b['rows'])
            assert all(x['best']==y['best'] and x['a']==y['a'] and x['b']==y['b'] for x,y in zip(a,b['rows']))
            delta0=b['meta']['cpu']
        for obs in a:validate(obs,z,order)
        win=max(a,key=lambda q:q['best'])
        summary=dict(case=c,n=len(arr),jobs=len(a),base=ref,best=win['best'],delta=win['best']-ref,visits=sum(q['count'] for q in a),pruned=sum(q['even'] for q in a),ctrl_cpu=delta0,**m['stats'])
        values.append(summary)
        if summary['delta']>1e-9:rows.append(dict(case=c,input_sha=h,best=win['best'],a=win['a'],b=win['b'],head=win['head'],tail=win['tail'],order=' '.join(map(str,win['order']))))
        print(summary,flush=True)
    write(HERE/'evidence'/('fenchel-'+str(skip)+'.csv'),values)
    if rows:write(HERE/'evidence'/('fenchel-win'+str(skip)+'.csv'),rows)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--skip',type=int,default=0);a.add_argument('--count',type=int,default=0)
    v=a.parse_args()
    if v.make:
        s=accelerated();compile_cpp('fenchel',s,('T22c',build.sha(s.encode())),flags=['-O3','-std=gnu++23','-march=native'])
    if v.test:quick()
    if v.count:run_free(v.skip,v.count)
