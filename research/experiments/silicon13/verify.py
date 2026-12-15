"""Independent tiny exhaustive oracle, input formatting, budget and arithmetic stress."""
from lab import *
import itertools as it, math
def tiny(k):
    r=random.Random(981451+k)
    n=k%8+1
    start=r.randint(1,200000)
    jobs=[(r.randint(0,100000),r.randint(0,50000),r.randint(1,10000),r.randint(1,10000)) for i in range(n)]
    if k==0:jobs=[(0,0,10000,1)]
    def mat(h):return [[r.randint(0,h) if i!=j else 0 for j in range(n)]for i in range(n)]
    g=mat(100000);v=mat(1000)
    edges=[(i,j) for i in range(n)for j in range(i+1,n) if r.random()<.12]
    win=[(r.randint(0,i),r.randint(i,n-1)) for i in range(n)]
    if k%3==1:win=[(0,n-1)]*n
    q=sum(a[0]for a in jobs)
    def cost(a):
        out=start;c=0
        for i in a:
            _,o,p,b=jobs[i];c+=out*p+o*b;out+=o
        return c
    B=cost(range(n)) if k%2 else 10**15
    def score(a):
        c=cost(a)
        if c>B or any(not(win[x][0]<=i<=win[x][1])for i,x in enumerate(a))or any(a.index(u)>a.index(z)for u,z in edges):return -1.
        quality=q+sum(g[i][j] for i,j in zip(a,a[1:]))
        risk=sum(v[i][j] for i,j in zip(a,a[1:]))
        return 100*(quality/(q+100000*(n-1)) if q+n-1 else 1)*math.exp(-c/B-2e-6*risk)
    opt=max(map(score,it.permutations(range(n))))
    def decimal(v):return ('%03d.%03d'%(v//1000,v%1000)).rstrip('0').rstrip('.')
    data=[n,start,B]
    for a in jobs:data.extend([decimal(a[0]),*a[1:]])
    for mat in [g,v]:
        for row in mat:data.extend(map(decimal,row))
    data.append(len(edges))
    for x,y in edges+win:data.extend((x+1,y+1))
    case=d/'test'/('tiny%d.in'%k)
    case.write_bytes(''.join(str(x)+r.choice([' ','\t','\n',' \r\n']) for x in data).encode())
    return case,opt
def maximal(fixed):
    n=500;L=200000;B=L*10000*n+50000*10000*n*(n+1)//2
    case=d/'test'/('max%d.in'%fixed)
    with case.open('w')as f:
        print(n,L,B,file=f)
        for i in range(n):print('100.000 50000 10000 10000',file=f)
        for v in ('100.000','1.000'):
            for i in range(n):print(' '.join(v if i!=j else '0' for j in range(n)),file=f)
        edges=[(i,j) for j in range(2,n+1)for i in range(1,j)][:5000] if fixed else []
        print(len(edges),file=f)
        for i,j in edges:print(i,j,file=f)
        for i in range(1,n+1):print(i if fixed else 1,i if fixed else n,file=f)
    return case,100*math.exp(-1-.002*499)
def test(label,names):
    with (here/(label+'.csv')).open('x',newline='')as f:
        w=csv.writer(f);w.writerow('case build wall_s valid points opt difference'.split())
        for case,opt in [*map(tiny,range(32)),maximal(1),maximal(0),(root/'core13'/'checkLimit21'/'remainder.in',None)]:
            for name in names:
                ex=d/(name+'.exe')
                if name=='perf20' and (d/'perf20_13.exe').exists():ex=d/'perf20_13.exe'
                out=d/'test'/f'{case.stem}.{name}.ans'
                with case.open('rb')as inp,out.open('wb')as dst:
                    begin=time.perf_counter()
                    sp.run([ex],stdin=inp,stdout=dst,check=True,timeout=5.)
                    sec=time.perf_counter()-begin
                raw=sp.check_output([d/'scorer.exe',case,out],text=True)
                pts=float(raw.split('points: ')[1])
                diff=abs(pts-opt) if opt is not None else 0
                w.writerow([case.stem,name,sec,1,pts,opt,diff]);f.flush()
                assert diff<6e-11,(case,name,pts,opt,diff)
            print(case.stem,flush=True)
if __name__=='__main__':test(sys.argv[1],sys.argv[2:])

