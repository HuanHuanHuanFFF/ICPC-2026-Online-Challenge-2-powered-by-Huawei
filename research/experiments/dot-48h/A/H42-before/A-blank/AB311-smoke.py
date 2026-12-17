"""Three directed entry-point checks for AB311; no comparison or tuning."""
import hashlib,itertools,math,resource,subprocess,time
def verify(name,L,V,arcs,windows,ref,extra=0,idealG=None):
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
        if idealG is not None:return 100000*int((i,j) in special)
        return (92537*i+31543*j+803*(i^j)+211*i*j+19377)%100001 if i!=j else 0
    def R(i,j):
        if idealG is not None:return 0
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
    res=subprocess.run(['./ab311-mermaid'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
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
    if idealG is not None:assert ans[2]==idealG
    assert cpu<5 and cost.ru_maxrss<256*1024
    print('PASS',name,flush=True)
fixed=[(i,i+1) for i in (0,1,2,7,8,9,10)]
special=set(fixed+[(3,6),(3,4),(4,5),(5,6),(6,5),(5,7),(4,7)])
edges=fixed+[(3,i) for i in (4,5,6)]+[(i,7) for i in (4,5,6)]
verify('one-moment-gap',1,[(0,0,1,1)]*12,edges,[(0,11)]*12,list(range(12)),idealG=1000000)
n=500
v=[(19873,(2460-50*(i//20))*19 if i%2==0 else 0,9000 if i%2==0 else 10000,9959) for i in range(n)]
verify('unequal-price-pools',200000,v,[(i,i+1) for i in range(n) if i%20!=19],[(0,n-1)]*n,[c*20+t for c in reversed(range(25)) for t in range(20)])
order=[(137*t+43)%n for t in range(n)]
bounds=[(0,n-1)]*n
for t,i in enumerate(order):bounds[i]=(max(0,t-271-i%120),min(n-1,t+267+i%128))
v=[((i*1237+514)%100001,(i*6543+123)%50001,1+(i*831+123)%10000,1+(i*713+871)%10000) for i in range(n)]
verify('broad-calendar',2017,v,[],bounds,order,10000000000)
