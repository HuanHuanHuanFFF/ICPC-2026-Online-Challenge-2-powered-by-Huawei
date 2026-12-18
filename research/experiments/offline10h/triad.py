"""T36. Exact tangent optimization over rotations with three independently repaired seams."""
from junction import *
DIR36=WORK/'triad'
NAMES='i r budget audit setup ns triples outside joined perms catalogs brute structural packed regions flips restored a b c'.split()
def code():
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    s=s[:i]+'}\n'+(HERE/'triad.hpp').read_text()+'\n'+(HERE/'triad_test.hpp').read_text()+'\n'+s[j:]
    return s+(HERE/'triad_main.hpp').read_text()
def make():
    s=code()
    return compile_cpp('triad',s,('T36',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
def evaluate(z,roots,jobs,label,timeout=240):
    DIR36.mkdir(exist_ok=True)
    path=DIR36/(label+'.bin')
    binfile(z,roots,[],path)
    with path.open('r+b') as f:
        f.seek(-4,2);np.asarray([len(jobs)],'<i4').tofile(f);np.asarray(jobs,'<i4').tofile(f)
    st,out,err=invoke([BIN/'triad.exe'],path,timeout=timeout);assert st['exit']==0,(st,err)
    rows=[]
    for job,line in zip(jobs,out.decode().splitlines(),strict=True):
        x=line.split();rec=dict(zip(NAMES,map(int,x[:len(NAMES)]),strict=True))
        assert tuple(job)==tuple(rec[k] for k in NAMES[:4])
        p=roots[job[0]];root0=sol(z,p)
        assert root0[2]<=z.B
        offset=len(NAMES);cs=[(root0[-1],p,'root')]
        for field in ['one','many']:
            v=list(map(int,x[offset+4:offset+4+z.n]))
            t=sol(z,v);assert t and t[:3]==tuple(map(int,x[offset:offset+3])) and abs(t[-1]-float(x[offset+3]))<1.e-9
            offset+=4+z.n
            lb=tangent(z,root0,t);assert lb>=0
            if t[2]<=z.B:cs.append((t[-1],v,field))
            rec[field+'_lin']=lb;rec[field+'_valid']=int(t[2]<=z.B);rec[field+'_score']=t[-1]
        assert offset==len(x) and rec['one_lin']<=rec['many_lin']
        top=max(cs,key=lambda a:a[0])
        rec.update(root=root0[-1],gain=top[0]-root0[-1],score=top[0],order=top[1],choice=top[2])
        rows.append(rec)
    return rows,st
def check_tiny():
    r=random.Random(6112597);rng=np.random.default_rng(625113);rows=[]
    for n in range(2,15):
        for k in range(9 if n<11 else 5):
            root=r.sample(range(1,n+1),n);idx=np.argsort(root)
            a=np.argwhere(np.triu(rng.random((n,n))<(.043*k),1))
            arcs=np.asarray(root)[a]-1
            z=SimpleNamespace(n=n,Q=72001*n,L=120109,B=10**15,p=rng.integers(1,10001,n),q=rng.integers(1,10001,n),o=rng.integers(0,50001,n),
                s=rng.integers(0,100001,(n,n)),r=rng.integers(0,1001,(n,n)),edges=arcs,
                windows=np.array([(r.randint(0,t),r.randint(t,n-1)) for t in idx]))
            if k in [0,3]:z.windows[:]=[0,n-1]
            if k==1:z.o[:]=0
            if k==2:z.p[:]=10000;z.o[:]=50000;z.Q=n*100000
            if k==4:z.s[:]=100000;z.r[:]=1000
            if k>0:z.B=sol(z,root)[2]
            jobs=[(0,d,c,1) for d,c in [(0,0),(1,1),(1,3),(2,1),(2,3)]]
            v,st=evaluate(z,[root],jobs,'tiny')
            for key in ['one_lin','many_lin']:
                assert v[2][key]>=v[1][key] and v[4][key]>=v[3][key]
            # Expanding a single window enlarges its domain. For a packing it
            # may require larger separation between simultaneous moves.
            assert v[4]['one_lin']>=v[2]['one_lin']>=v[0]['one_lin']
            assert v[3]['one_lin']>=v[1]['one_lin']>=v[0]['one_lin']
            rows.append(dict(n=n,trial=k,runs=len(jobs),triples=sum(x['triples'] for x in v),variants=sum(x['brute'] for x in v),legal=sum(x['structural'] for x in v),packed=sum(x['packed'] for x in v),blocked=sum(x['restored'] for x in v),over=sum(1-x['many_valid'] for x in v)))
        print('tiny',n,len(rows),sum(x['variants'] for x in rows),flush=True)
    write(HERE/'evidence/t36-check.csv',rows)
def subset(c,mode,count):
    z,h=run.readcase(c);keys=[];history=[]
    if mode in ['late','wait','records','short']:
        data=loadraw(c,100,7,z.n)['a']
        for q in read(HERE/'evidence/novelty.csv'):
            if q['case']!=c:continue
            if float(q['interval'])<{'late':10,'wait':1,'records':0,'short':0}[mode]:continue
            if mode=='short' and float(q['interval'])>=1:continue
            i=int(q['index']);p=data[i-1].tolist()
            history.append(p);keys.append((i,float(q['interval']),float(q['gain'])))
    if mode in ['short5','long100','checkpoint']:
        for k in ([3,1,4,0,5] if mode!='long100' else [7]):
            data=loadraw(c,100 if mode=='long100' else 5,k,z.n)
            idx=len(data)-1 if mode!='checkpoint' else max(0,data['t'].searchsorted(1.,side='right')-1)
            q=data['a'][idx].astype(int).tolist()
            history.append(q);keys.append((run.SEED[k],float(data['t'][idx]),0.))
    if mode in ['front1','front2','front3','front4','front5']:
        r=next(x for x in read(HERE/'evidence'/(mode+'-valid.csv')) if x['case']==c)
        assert r['input_sha']==h
        history.append(list(map(int,r['order'].split())));keys.append((0,0.,0.))
    assert len(keys)==len(history)
    return z,h,history[:count],keys[:count]
def summary(label,rows):
    out=[]
    for r,lim in sorted({(x['r'],x['budget']) for x in rows}):
        a=[x for x in rows if x['r']==r and x['budget']==lim]
        groups=collections.defaultdict(list)
        for x in a:groups[x['case']].append(x['gain'])
        gains=np.asarray([np.mean(v) for v in groups.values()])
        item=dict(r=r,limit=lim,n=len(a),graphs=len(gains),wins=sum(x['gain']>1.e-10 for x in a),no_up=sum(x['many_lin']==0 for x in a),over=sum(not x['many_valid'] for x in a),multi=sum(x['regions']>1 for x in a),repairs=sum(x['flips']>0 for x in a),blocked=sum(x['restored']>0 for x in a),met=sum(x['goal']>0 and x['gain']+1.e-9>=x['goal'] for x in a),cap=sum(min(x['goal'],x['gain']) for x in a),sum=sum(x['gain'] for x in a),mean=float(np.mean(gains)),median=float(np.median(gains)),max=float(np.max(gains)),ms=np.mean([x['ns'] for x in a])/1e6,max_ms=max(x['ns'] for x in a)/1e6)
        out.append(item);print(item,flush=True)
    if out:write(HERE/'evidence'/(label+'-summary.csv'),out)
def real(label,mode,spec,group,count):
    rows=[];usage=[];best=[]
    for c in group:
        if memory()<2150:print('drain',memory());break
        z,h,orders,keys=subset(c,mode,count)
        if not orders:continue
        jobs=[(i,r,k,0) for i in range(len(orders)) for r,k in spec]
        log=DIR36/(label+'_'+c+'.json');signature=dict(input=h,code=exe_info('triad')['source_sha'],mode=mode,spec=str(spec),orders=build.sha(np.asarray(orders,'i4').tobytes()))
        if not log.exists():
            data,t=evaluate(z,orders,jobs,label,timeout=600)
            dump(log,dict(spec=signature,answer=data,t=t))
        rep=json.loads(log.read_text());assert rep['spec']==signature
        data,t=rep['answer'],rep['t'];usage.append(dict(case=c,**t))
        for x in data:
            key,lag,diff=keys[x['i']]
            rows.append(dict(case=c,key=key,lag=lag,goal=diff,**{k:q for k,q in x.items() if k!='order'}))
        win=max(data,key=lambda x:x['score']);d=win['score']-max(sol(z,p)[-1] for p in orders)
        if d>1.e-10:best.append(dict(case=c,input_sha=h,source=mode,index=keys[win['i']][0],r=win['r'],limit=win['budget'],score=win['score'],gain=d,order=' '.join(map(str,win['order']))))
        print('graph',c,len(jobs),round(t['wall'],3),round(d,9),flush=True)
    if not rows:return
    write(WORK/(label+'-records.csv'),rows);write(HERE/'evidence'/(label+'-process.csv'),usage)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    summary(label,rows)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--test',action='store_true')
    p.add_argument('--suite');p.add_argument('--spec',default='00,13,21,23');p.add_argument('--dev',default='0,1,2,3');p.add_argument('--count',type=int,default=1000);p.add_argument('--label',default='t36')
    a=p.parse_args()
    if a.make:make()
    if a.test:check_tiny()
    if a.suite:real(a.label,a.suite,[tuple(map(int,k)) for k in a.spec.split(',')],dev(*map(int,a.dev.split(','))),a.count)
