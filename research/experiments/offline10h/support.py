"""Independent offline assignment/precedence search on a union of elite adjacency lists."""
from lab import *
import argparse
from ortools.sat.python import cp_model as cp
import ortools
DIR=WORK/'support';DIR.mkdir(parents=True,exist_ok=True)
ARCH=OLD/'findings'/'reference'
def fetch():
    parents=collections.defaultdict(list)
    def add(c,a):
        a=tuple(int(x)-1 for x in a)
        if a not in parents[c]:parents[c].append(a)
    for name in ['frontier.jsonl','long-orders.jsonl']:
        for line in (ARCH/name).read_text().splitlines():
            j=json.loads(line);add(j['case'],j['order'])
    for line in (ARCH/'orders.txt').read_text().splitlines():
        name,*a=line.split();c,v,t,s=name.split('__')
        if float(t)>=25:add(c,a)
    return parents
def metrics(z,a):
    x=np.asarray(a,int)
    D=int(z.Q+z.s[x[:-1],x[1:]].sum())
    E=int(z.r[x[:-1],x[1:]].sum())
    C=int((z.L+z.o[x].cumsum()-z.o[x])@z.p[x]+z.o@z.q)
    F=100*D/(z.Q+100000*(z.n-1))*math.exp(-C/z.B-E/500000.)
    return D,E,C,F
def check(z,a):
    j=bench.score(z,list(a));assert j['status']=='ok'
    D,E,C,F=metrics(z,a)
    assert abs(F-j['score'])<1e-8 and C==j['cost']
    return F
def successors(a):
    return list(zip((-1,*a),(*a,-1)))
def choose(z,pool,k):
    seq=sorted(pool,key=lambda x:-check(z,x))
    return seq[:k]
def contract(n,paths):
    edges=set(e for a in paths for e in successors(a))
    before=collections.Counter(x for x,y in edges)
    common=[(x,y) for x,y in edges if x>=0 and y>=0 and before[x]==1]
    f=dict(common);pred={y for x,y in common}
    blocks=[]
    for x in range(n):
        if x not in pred:
            a=[x]
            while a[-1] in f:a.append(f[a[-1]])
            blocks.append(a)
    owner=[None]*n;off=[None]*n;idx=[];ext=[0]*n
    for i,b in enumerate(blocks):
        for t,x in enumerate(b):
            assert owner[x]==None
            owner[x]=i;off[x]=t
    assert None not in owner
    external=set()
    for x,y in edges:
        i=owner[x] if x>=0 else -1
        j=owner[y] if y>=0 else -1
        if i!=j:
            if i!=-1:assert blocks[i][-1]==x
            if j!=-1:assert blocks[j][0]==y
            external.add((i,j))
    return blocks,owner,off,sorted(external)
def model(z,paths,hint=True,improve=True,base_only=False):
    n=z.n;seed=paths[0];D0,E0,C0,S0=metrics(z,seed);B=int(z.B)
    blocks,owner,off,arcs=contract(n,paths)
    count=len(blocks);p=cp.CpModel()
    O=[int(z.o[b].sum()) for b in blocks];P=[int(z.p[b].sum()) for b in blocks];T=sum(O)
    G0=int(z.Q);R0=0;const=int(z.L*z.p.sum()+z.o@z.q)
    pos=[];load=[];index=np.argsort(seed)
    for i,b in enumerate(blocks):
        G0+=sum(int(z.s[x,y]) for x,y in zip(b,b[1:]));R0+=sum(int(z.r[x,y]) for x,y in zip(b,b[1:]))
        const+=int((z.o[b].cumsum()-z.o[b])@z.p[b])
        lo=max(0,max(int(z.windows[x,0])-j for j,x in enumerate(b)))
        hi=min(n-len(b),min(int(z.windows[x,1])-j for j,x in enumerate(b)))
        pos.append(p.new_int_var(lo,hi,''))
        load.append(p.new_int_var(0,T-O[i],''))
        if hint:
            p.add_hint(pos[-1],int(index[b[0]]));p.add_hint(load[-1],int(z.o[np.array(seed[:index[b[0]]],int)].sum()))
    active={};sums=[];rs=[];backbone=set(successors(seed))
    for i,j in arcs:
        u=blocks[i][-1] if i>=0 else -1
        v=blocks[j][0] if j>=0 else -1
        a=active[i,j]=p.new_bool_var('')
        if hint:p.add_hint(a,int((u,v) in backbone))
        if i<0:
            p.add(pos[j]==0).only_enforce_if(a)
            p.add(load[j]==0).only_enforce_if(a)
        elif j<0:
            p.add(pos[i]+len(blocks[i])==n).only_enforce_if(a)
            p.add(load[i]+O[i]==T).only_enforce_if(a)
        else:
            p.add(pos[j]==pos[i]+len(blocks[i])).only_enforce_if(a)
            p.add(load[j]==load[i]+O[i]).only_enforce_if(a)
            sums.append(int(z.s[u,v])*a);rs.append(int(z.r[u,v])*a)
    p.add_circuit([(i+1,j+1,x) for (i,j),x in active.items()])
    for x,y in z.edges:
        i,j=owner[x],owner[y]
        if i!=j:p.add(pos[j]>=pos[i]+len(blocks[i]))
        else:assert off[x]<off[y]
    cap=sum(O[i]*P[i] for i in range(count))
    cost=p.new_int_var(const,B,'C')
    p.add(cost==const+sum(a*b for a,b in zip(load,P)))
    D=p.new_int_var(int(z.Q),int(z.Q)+100000*(n-1),'D')
    E=p.new_int_var(0,1000*(n-1),'E')
    p.add(D==G0+sum(sums));p.add(E==R0+sum(rs))
    if hint:p.add_hint(cost,C0);p.add_hint(D,D0);p.add_hint(E,E0)
    # Necessary tangent test, exactly compare strict sign without a coefficient of size B*D.
    def pieces(v,x,span,offset):
        q,r=divmod(B,x)
        if r==0:return q*(v-offset),0
        floor=p.new_int_var(0,span,'')
        p.add_division_equality(floor,r*v,x)
        rem=p.new_int_var(0,x-1,'')
        p.add(rem==r*v-x*floor)
        if hint:p.add_hint(floor,r*offset//x);p.add_hint(rem,r*offset%x)
        return q*(v-offset)+floor-r*offset//x,rem-r*offset%x
    assert (B//D0+1)*(int(z.Q)+100000*n)<10**18
    g,rg=pieces(D,D0,int(z.Q)+100000*n,D0)
    e,re=pieces(E,500000,1000*n,E0)
    # The variable upper bound must not remove even a path far above the seed.
    if int(z.Q)+100000*(n-1)>3*D0:raise ValueError('expand domain')
    # For very low quality lower bound, a tangential loser could be below -2B.
    # On these cases E0>=0, so -4B is safe for all, and -2B cannot win.
    q=p.new_int_var(-4*B,4*B,'whole')
    p.add(q==g-e-cost+C0)
    h=p.new_int_var(-1,2,'ceil')
    p.add(500000*rg-D0*re<=(500000*D0)*h)
    p.add(500000*rg-D0*re>(500000*D0)*(h-1))
    if hint:p.add_hint(q,0);p.add_hint(h,0)
    if improve:p.add(q+h>=1)
    p.maximize(q+h)
    return p,active,blocks,(D,E,cost,q,h)
def solve(z,paths,secs,improve,sd=4861):
    t=time.perf_counter()
    D0,E0,C0,ref=metrics(z,paths[0]);k=len(paths)
    p,active,blocks,stat=model(z,paths,hint=True,improve=improve)
    s=cp.CpSolver();v=s.parameters
    v.max_time_in_seconds=secs;v.num_search_workers=1;v.random_seed=sd;v.max_memory_in_mb=512
    v.log_search_progress=False
    best=paths[0];score=ref;count=0
    class Memo(cp.CpSolverSolutionCallback):
        def on_solution_callback(self):
            nonlocal best,score,count
            nxt={u:w for (u,w),flag in active.items() if self.value(flag)}
            assert len(nxt)==len(blocks)+1
            a=[];cur=nxt[-1]
            for _ in range(len(blocks)):
                assert cur>=0;a.extend(blocks[cur]);cur=nxt[cur]
            assert cur==-1 and len(a)==z.n
            f=check(z,a);d,e,c,_=metrics(z,a)
            d1,e1,c1,m,h=map(self.value,stat)
            assert (d1,e1,c1)==(d,e,c)
            real=int(z.B)*((d-D0)*500000-(e-E0)*D0)-(c-C0)*D0*500000
            assert m+h==-(int(-real)//(D0*500000))
            count+=1
            if f>score:score=f;best=tuple(a)
    pre=time.perf_counter()-t
    status=s.solve(p,Memo())
    if status==cp.MODEL_INVALID:raise ValueError(p.validate())
    return dict(blocks=len(blocks),arcs=len(active),parents=k,secs=secs,build=pre,wall=s.wall_time,branches=s.num_branches,conflicts=s.num_conflicts,
        improving=improve,status=s.status_name(status),primal=s.objective_value,bound=s.best_objective_bound,seen=count,ref=ref,score=score,delta=score-ref,order=' '.join(str(x+1) for x in best))
def runexp(opt):
    parents=fetch();record=[]
    for c in dev(*map(int,opt.dev.split(',')))[:opt.limit]:
        z,h=run.readcase(c)
        for k in map(int,opt.k.split(',')):
            if time.monotonic()-opt.t>opt.maxsecs-opt.secs-4 or memory()<2450:return
            paths=choose(z,parents[c],k);p=DIR/(opt.label+'_'+c+'_'+str(k)+'.json')
            identity=dict(case=c,k=k,source=sha(Path(__file__)),tool=ortools.__version__,input=h,parents_sha=hashlib.sha256(str(paths).encode()).hexdigest())
            if p.exists():
                d=json.loads(p.read_text());assert all(d[x]==y for x,y in identity.items()) and d['secs']==opt.secs
            else:
                b=time.process_time()
                d=solve(z,paths,opt.secs,opt.improve)
                d.update(identity,cpu=time.process_time()-b,stamp=now());dump(p,d)
            record.append(d);write(HERE/'evidence'/(opt.label+'.csv'),record)
            print(c,k,d['blocks'],d['status'],d['seen'],d['branches'],round(d['wall'],4),round(d['delta'],6),flush=True)
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('--dev',default='0');a.add_argument('--k',default='2,3,5')
    a.add_argument('--label',default='t18');a.add_argument('--secs',type=float,default=4.)
    a.add_argument('--limit',type=int,default=16);a.add_argument('--improve',action='store_true')
    a.add_argument('--maxsecs',type=float,default=900.)
    opt=a.parse_args();opt.t=time.monotonic();runexp(opt)
