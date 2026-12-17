"""Three directed entry-point checks for AB314; no comparison or tuning."""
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
    def S(i,j):
        return (73763*i+61141*j+457*(i^j)+299*i*j+37997)%100001 if i!=j else 0
    def R(i,j):
        return (317*i+277*j+89*(i^j)+193*i*j+711)%1001 if i!=j else 0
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
    res=subprocess.run(['./ab314-carousel'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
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
n=11
w=[8,4,0,9,5,1,10,6,2,7,3]
v=[((5107*i+9677)%100001,(3791*i+25313)%50001,1+(943*i+3729)%10000,1+(619*i+7107)%10000) for i in range(n)]
bounds=[(max(w.index(i)-4,0),min(w.index(i)+4,n-1)) for i in range(n)]
arcs=[(i,i+1) for i in range(n-1) if i%4!=3]+[(8,3),(4,1),(9,6)]
verify('carousel-cut-window',36121,v,arcs,bounds,w,exact=True)
n=500
v=[]
for i in range(n):
    p=2510+(181*i+313)%5921
    o=4*p+(6100 if (i//10)%2==0 else -6100)
    v.append(((2137*i+187)%100001,o,p,301+i))
w=[20*t+(3*c+7*t)%10+s*10 for t in range(25) for c in range(10) for s in range(2)]
bounds=[(max(0,20*(i//20)-70),min(499,20*(i//20)+89)) for i in range(n)]
verify('equal-angle-dimer-windows',124611,v,[(i,i+10) for i in range(n-10)],bounds,w)
w=[(151*i+271)%n for i in range(n)]
v=[((953*i+9169)%100001,(5647*i+15457)%50001,1+(6581*i+2131)%10000,1+(749*i+2831)%10000) for i in range(n)]
verify('free-carousel-500',94739,v,[],[(0,n-1)]*n,w,31000000000)
