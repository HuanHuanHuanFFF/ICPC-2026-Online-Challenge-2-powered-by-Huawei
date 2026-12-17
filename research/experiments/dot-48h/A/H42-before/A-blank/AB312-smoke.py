"""Three directed entry-point checks for AB312; no comparison or tuning."""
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
        return (92537*i+31543*j+803*(i^j)+211*i*j+19377)%100001 if i!=j else 0
    def R(i,j):
        return (307*i+203*j+113*(i^j)+157*i*j+733)%1001 if i!=j else 0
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
    res=subprocess.run(['./ab312-polaris'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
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
w=[0,4,8,1,5,9,2,6,10,3,7,11]
v=[(i*3265,43001 if i%2==0 else 1420+400*i,1000+i*419,29+i*301) for i in range(n)]
bounds=[(0,n-1)]*n
for t,i in enumerate(w):bounds[i]=(max(t-4,0),min(t+5,n-1))
verify('three-thread-cuts',7031,v,[(i,i+1) for i in range(n) if i%4!=3]+[(1,6),(5,10)],bounds,w,exact=True)
n=500
v=[]
for i in range(n):
    p=3000+(137*i+27)%1800
    o=(2+(i%10)//2)*p+(5500 if (i//10)%2==0 else -5500)
    v.append(((991*i+37)%100001,o,p,3817+i))
verify('ten-stream-equal-pressure',158937,v,[(i,i+10) for i in range(n-10)],[(0,n-1)]*n,[c+10*t for c in range(10) for t in range(50)])
w=[(273*i+45)%n for i in range(n)]
v=[((913*i+2028)%100001,(3769*i+2245)%50001,1+(3543*i+1717)%10000,1+(979*i+3071)%10000) for i in range(n)]
verify('polar-open-500',172113,v,[],[(0,n-1)]*n,w,10000000000)
