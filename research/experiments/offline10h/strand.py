"""Causal path enumeration with a lazy, one-integer bridge."""
from seam import *
import seam
BASE=WORK/'strand';BASE.mkdir(exist_ok=True)
def source():
    a=(HERE/'seam.cpp').read_text()
    a=a[:a.index('template<bool free>')]+a[a.index('int cnum,maxlen;'):]
    a=a[:a.index('template<bool free>')]+(HERE/'strand.hpp').read_text()+'\n'+a[a.index('#ifdef _WIN32'):]
    a=a[:a.index('        assert(cnum<32);')]+'''        work.run(u,v,novel);
    }
    return 0;
}
'''
    return a
def compile():
    s=source();return compile_cpp('strand',s,('T22a',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def fast(z,orders,jobs,path,timeout=80):
    make_file(z,orders,jobs,path)
    st,out,err=invoke([BIN/'strand.exe'],path,timeout=timeout)
    if st['exit']:raise ValueError((path,st,err[:500]))
    data=[]
    for job,line in zip(jobs,out.decode().splitlines(),strict=True):
        a=line.split();s=[int(x) if not 12<=i<16 else float(x) for i,x in enumerate(a[:18])]
        r=dict(zip(FIELDS,s));assert tuple(s[:3])==tuple(job)
        order=list(map(int,a[18:]));r['order']=order
        assert r['legal0']>=1 and r['legal']>=r['legal0']
        data.append(r)
    return data,st
def small():
    from types import SimpleNamespace
    rng=np.random.default_rng(384621);rand=random.Random(283964);rows=[]
    for n in range(2,9):
        for tr in range(8):
            z=SimpleNamespace(n=n,L=171127,B=10**15,Q=n*51000,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),
                o=rng.integers(0,50001,n),s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),
                edges=np.argwhere(np.triu(rng.random((n,n))<.04*(tr%5),1)),
                windows=np.array([[0,n-1] if tr%2==0 else [rng.integers(i+1),rng.integers(i,n)] for i in range(n)]))
            if tr>=3:z.B=bench.score(z,list(range(n)))['cost']+tr
            ok=[]
            for u in itertools.permutations(range(n)):
                x=bench.score(z,u)
                if x['status']=='ok':
                    v=[k+1 for k in u]
                    ok.append((v,set(zip([0]+v,v+[0])),x['score']))
            group=rand.sample(ok,min(len(ok),5))
            if len(group)==1:group*=2
            q=[(i,j,1) for i in range(len(group)) for j in range(i+1,len(group))]
            arr=[x[0] for x in group]
            a,st=fast(z,arr,q,BASE/'small.bin')
            b,st=perform(z,arr,q,BASE/'small.bin')
            for x,y in zip(a,b):
                validate(x,z,arr)
                s=group[x['a']][1]|group[x['b']][1]
                v0=[];v1=[]
                for _,edges,val in ok:
                    d=len(edges-s)
                    if not d:v0.append(val)
                    if d<=1:v1.append(val)
                for t in [x,y]:
                    assert t['legal0']==len(v0) and t['legal']==len(v1) and abs(t['pair']-max(v0))<1e-8 and abs(t['best']-max(v1))<1e-8,(n,tr,x,y,len(v0),len(v1))
            rows.append(dict(n=n,trial=tr,pairs=len(q),permutations=math.factorial(n),valid=len(ok),zero=sum(x['legal0'] for x in a),one=sum(x['legal'] for x in a)))
    write(HERE/'evidence'/'strand-small.csv',rows)
    print('verified',len(rows),sum(r['pairs'] for r in rows),sum(r['permutations'] for r in rows),flush=True)
def execute_strand(label,group,mode,timeout=120):
    db=archive();sums=[];out=[];tm=[];wins=[]
    for c in group:
        if memory()<2450:break
        z,h=run.readcase(c);arr=sorted([(-score(z,x),j,x) for j,(id,x) in enumerate(db[c])])
        order=[k[2] for k in arr];ref=-arr[0][0]
        jobs=[(i,j,0 if mode=='all' else 1) for i in range(len(arr)) for j in range(i+1,len(arr)) if mode in ('all','any') or mode=='front' and i==0 or mode=='best' and i==0 and j==1]
        p=BASE/(label+'_'+c+'.json')
        if not p.exists():
            rows,t=fast(z,order,jobs,p.with_suffix('.bin'),timeout=timeout)
            dump(p,dict(exe=sha(BIN/'strand.exe'),mode=mode,input_sha=h,rows=rows,meta=t))
        d=json.loads(p.read_text());assert d['exe']==sha(BIN/'strand.exe') and d['mode']==mode and d['input_sha']==h
        rows,t=d['rows'],d['meta'];tm.append(dict(case=c,**t));assert len(rows)==len(jobs)
        for r in rows:
            if r['a']==0 or r['best']>ref+1e-9:validate(r,z,order)
            assert r['pair']>=-arr[r['a']][0]-1e-9
            out.append(dict(case=c,a=r['a'],b=r['b'],cycles=r['cycles'],longest=r['longest'],states=r['count'],leaves=r['legal'],exact=r['pair'],best=r['best']))
        win=max(rows,key=lambda t:t['best'])
        delta=win['best']-ref
        if delta>1.e-9:
            wins.append(dict(case=c,input_sha=h,a=win['a'],b=win['b'],oidA=arr[win['a']][1],oidB=arr[win['b']][1],before=ref,delta=delta,best=win['best'],tail=win['tail'],head=win['head'],order=' '.join(map(str,win['order']))))
        all0=sum(1<<r['cycles'] for r in rows)
        states=sum(r['count'] for r in rows)
        sums.append(dict(case=c,n=len(arr),jobs=len(rows),base=ref,top2=rows[0]['pair'],all0=all0,maxcycle=max(r['cycles'] for r in rows),states=states,legal0=sum(r['legal0'] for r in rows),legal=sum(r['legal'] for r in rows),paired=max(r['pair'] for r in rows),usingBest=max(r['best'] for r in rows if r['a']==0),best=win['best'],delta=delta))
        print(c,len(rows),states,round(t['wall'],4),round(delta,7),flush=True)
    if out:
        write(HERE/'evidence'/(label+'-time.csv'),tm);write(HERE/'evidence'/(label+'-summary.csv'),sums)
        write(BASE/(label+'-all.csv'),out)
        if wins:write(HERE/'evidence'/(label+'-winners.csv'),wins)
    print('done',len(sums),len(out),len(wins),sum(r['delta'] for r in wins))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--small',action='store_true')
    p.add_argument('--mode',default='all');p.add_argument('--limit',type=int,default=64);p.add_argument('--label',default='t22a');p.add_argument('--timeout',type=int,default=120)
    a=p.parse_args()
    if a.make:compile()
    if a.small:small()
    if a.limit:execute_strand(a.label,dev()[:a.limit],a.mode,a.timeout)
