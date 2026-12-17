"""Three directed entry-point checks for AB313; no comparison or tuning."""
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
        if n==12:return 100000*int((i,j) in arcprize)
        return (92203*i+31541*j+503*(i^j)+219*i*j+22767)%100001 if i!=j else 0
    def R(i,j):
        if n==12:return 0
        return (307*i+233*j+129*(i^j)+173*i*j+751)%1001 if i!=j else 0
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
    res=subprocess.run(['./ab313-weave'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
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
n=12
w=[2,0,3,1,4,7,5,8,6,9,10,11]
v=[(0,0,1,1)]*n
blocks=[(0,1),(1,3),(0,2),(2,3),(4,4)]
bounds=blocks+[(a+5,b+5) for a,b in blocks]+[(10,10),(11,11)]
verify('paired-weave-windows',1,v,[(0,1),(2,3),(5,6),(7,8),(1,5),(3,8)],bounds,w,exact=True)
n=500
v=[]
for i in range(n):
    p=4000+(73*i+37)%2400
    o=(2+3*(i%2))*p+(6400 if (i//2)%2==0 else -6400)
    v.append(((1777*i+131)%100001,o,p,479+i))
w=[c+2*t for c in range(2) for t in range(250)]
verify('two-stream-pressure-cross',73313,v,[(i,i+2) for i in range(n-2)]+[(2*i,2*(i+7)+1) for i in range(0,243,31)],[(0,n-1)]*n,w)
w=[(131*i+97)%n for i in range(n)]
v=[((931*i+7937)%100001,(3287*i+25457)%50001,1+(8741*i+7371)%10000,1+(973*i+7001)%10000) for i in range(n)]
verify('full-20833250-rotation-triples',83619,v,[],[(0,n-1)]*n,w,50000000000)
