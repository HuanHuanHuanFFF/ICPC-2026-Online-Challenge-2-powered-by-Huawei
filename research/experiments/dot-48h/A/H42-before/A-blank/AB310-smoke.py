"""Four hand-selected entry-point checks for AB310; no tuning or comparison runs."""
import hashlib,itertools,math,resource,subprocess,time
def verify(name,L,V,arcs,windows,ref,extra=0,brute=False):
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
    def S(i,j): return (92537*i+31543*j+803*(i^j)+211*i*j+19377)%100001 if i!=j else 0
    def R(i,j): return (307*i+203*j+113*(i^j)+157*i*j+733)%1001 if i!=j else 0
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
    res=subprocess.run(['./ab310-first'],input=inp,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=8,check=True)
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
    if brute:
        opt=max(filter(None,(evaluate(a) for a in itertools.permutations(range(n)))))
        print('independent_best',opt)
        assert abs(ans[0]-opt[0])<1e-8
    assert cpu<5 and cost.ru_maxrss<256*1024
    print('PASS',name,flush=True)
verify('degenerate',1,[(0,0,1,1)],[],[(0,0)],[0])
w=[3,4,2,1,5,7,0,6]
bounds=[(0,7)]*8
for i,v in enumerate(w):bounds[v]=(max(0,i-2),min(7,i+3))
verify('eight-window',120,[(i*173,50000-i*713,277+i*985,17+i) for i in range(8)],[(3,2),(3,5),(2,0),(7,6),(1,6)],bounds,w,brute=True)
m=500
verify('ten-chain-tight',200000,[(60123,0 if (i//10)%2 else 32000+2000*(i%10),10000,10000) for i in range(m)],[(i,i+10) for i in range(m-10)],[(0,m-1)]*m,[c+10*t for c in range(10) for t in range(50)])
verify('open-500',101,[(i*877%100001,i*3543%50001,1+i*491%10000,1+i*632%10000) for i in range(m)],[],[(0,m-1)]*m,list(range(m)),1000000000)
