"""Three directed entry-point checks for AB316; no comparison or tuning."""
import hashlib,itertools,math,resource,subprocess,time
def verify(name,L,V,arcs,windows,ref,extra=0,exact=False):
    n=len(V)
    def bill(a):
        f=L
        c=0
        for v in a:
            q,o,p,b=V[v]
            c+=f*p+b*o
            f+=o
        return c
    B=bill(ref)+extra
    assert 1<=B<=10**15
    text=[f'{n} {L} {B}']
    fmt=lambda m: f'{m//1000}.{m%1000:03}'
    for q,o,p,b in V:
        text.append(f'{fmt(q)} {o} {p} {b}')
    arcprize=set(zip(ref, ref[1:]))
    def S(i,j):
        if n==13:return 100000*int((i,j) in arcprize)
        return (54121*i+77237*j+131*(i^j)+437*i*j+5173)%100001 if i!=j else 0
    def R(i,j):
        if n==13:return 0
        return (199*i+501*j+283*(i^j)+137*i*j+611)%1001 if i!=j else 0
    for f in (S,R):
        for i in range(n):text.append(' '.join(fmt(f(i,j)) for j in range(n)))
    text.append(str(len(arcs)))
    text.extend(f'{i+1} {j+1}' for i,j in arcs)
    text.extend(f'{x+1} {y+1}' for x,y in windows)
    inp=('\n'.join(text)+'\n').encode()
    def evaluate(seq):
        if sorted(seq)!=list(range(n)):return
        pos=[0]*n
        for t,i in enumerate(seq):
            if not windows[i][0]<=t<=windows[i][1]:return
            pos[i]=t
        if any(pos[i]>=pos[j] for i,j in arcs):return
        c=bill(seq)
        if c>B:return
        q=sum(x[0] for x in V)
        g=sum(S(u,v) for u,v in zip(seq,seq[1:]))
        e=sum(R(u,v) for u,v in zip(seq,seq[1:]))
        den=q+100000*(n-1)
        return (100*((q+g)/den if den else 1)*math.exp(-c/B-.000002*e),c,g,e)
    assert evaluate(ref) is not None
    prev=resource.getrusage(resource.RUSAGE_CHILDREN)
    t=time.perf_counter()
    res=subprocess.run(['./ab316-raft'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
    sec=time.perf_counter()-t
    cost=resource.getrusage(resource.RUSAGE_CHILDREN)
    cpu=cost.ru_utime-prev.ru_utime+cost.ru_stime-prev.ru_stime
    seq=[int(x)-1 for x in res.stdout.split()]
    ans=evaluate(seq)
    print(name,'n',n,'sha256(input)',hashlib.sha256(inp).hexdigest(),'B',B,'n_edges',len(arcs))
    print('exit',res.returncode,'cpu',round(cpu,6),'wall',round(sec,6),'peak_children_KiB',cost.ru_maxrss,'stderr',res.stderr[:160])
    print('permutation',res.stdout.decode().strip())
    print('ans',ans,'actual_bill',bill(seq) if sorted(seq)==list(range(n)) else 'bad')
    assert ans is not None
    if exact:
        pred=[0]*n
        for i,j in arcs:pred[j]|=1<<i
        def visit(prefix,mask):
            t=len(prefix)
            if t==n:
                value=evaluate(prefix)
                if value is not None:yield value
                return
            for i in range(n):
                if mask>>i&1 or pred[i]&~mask:continue
                lo,hi=windows[i]
                if lo<=t<=hi:yield from visit(prefix+[i],mask|(1<<i))
        vals=list(visit([],0))
        print('independent_count_and_best',len(vals),max(vals),'gap',max(vals)[0]-ans[0])
    assert cpu<5 and cost.ru_maxrss<256*1024
    print('PASS',name,flush=True)
n=13
w=[0,1,2,9,8,7,6,5,4,3,10,11,12]
v=[(0,0,1,1)]*n
bounds=[(3,9) if 3<=i<=9 else (i,i) for i in range(n)]
verify('reverse-floating-strip',7,v,[(2,5),(7,10)],bounds,w,exact=True)
n=500
w=[48*t+12*h+(5*c+7*t)%12 for t in range(10) for c in range(12) for h in range(4)]+list(range(480,500))
v=[]
for i in range(n):
    p=3100+(163*i+401)%1401
    o=4*p+([7300,4500,-4500,-7300][(i//12)%4] if i<480 else 0)
    v.append(((997*i+533)%100001,o,p,709+i))
bounds=[(max(0,48*(i//48)-144),min(479,48*(i//48)+191)) if i<480 else (i,i) for i in range(n)]
arcs=[(i,i+12) for i in range(468)]
arcs+=[(48*t-12+(c+5)%12,48*t+c) for t in range(1,10) for c in range(0,12,4)]
verify('cleats-fourfold',12710,v,arcs,bounds,w)
w=[(273*i+87)%n for i in range(n)]
v=[((4513*i+181)%100001,(1113*i+14281)%50001,1+(4337*i+5693)%10000,1+(931*i+781)%10000) for i in range(n)]
verify('free-area-truncation',75145,v,[],[(0,n-1)]*n,w,22000000000)
