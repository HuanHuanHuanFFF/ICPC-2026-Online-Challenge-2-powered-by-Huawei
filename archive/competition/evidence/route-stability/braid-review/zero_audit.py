"""Independent forward replay of all archived zero-slack exclusions."""
from bisect import bisect_left
from collections import Counter
from hashlib import sha256
from itertools import combinations_with_replacement
from pathlib import Path
from subprocess import run, Popen, PIPE
from tempfile import TemporaryDirectory
import gzip
import json
import os

HERE = Path(__file__).resolve().parent


def finish_small(m,K,u):
    # The three residual point profiles. Directly try every nondecreasing b
    # at lambda=1, mu=2, no DP, no rounding of p.
    assert m in (5,8)
    maximum = -1
    for vec in combinations_with_replacement(range(m+1),m):
        margin = K-sum(m-b for b in vec)
        if margin<=maximum:
            continue
        b = (0,)+vec
        admitted = True
        for i in range(1,m+1):
            d = max(b[i]-b[j]-(i-1-j) for j in range(i))
            z = max(j-i+1-2*(b[j]-b[i]) for j in range(i,m+1))
            for r,v in enumerate(u):
                p = max(u[f]-(m-f-1) for f in range(r,m))
                q = max([0]+[f+1-(m-u[f])//2 for f in range(r)])
                extra = v*d+p*(b[i]-d)+q*(m-i+1)+(r-q)*z
                if m*(b[i]-i+1)>K+extra:
                    admitted = False
                    break
            if not admitted:
                break
        if admitted:
            maximum = margin
    assert maximum<sum(u)
    return dict(m=m,u=u,A=sum(u),bound=maximum)


def impose(L,U,A):
    prefix = [0]
    for v in L:
        prefix.append(prefix[-1]+v)
    slack = A-prefix[-1]
    top = [min(u,min((slack+prefix[j]-prefix[h])//(j-h) for h in range(j)))
           for j,u in enumerate(U,1)]
    return top,min(A,sum(top))


def replay(program):
    cases = gzip.decompress((HERE/"zero-results.json.gz").read_bytes())
    rows = json.loads(cases)
    assert [v["m"] for v in rows]==list(range(1,126))
    checks = Counter()
    leaves = []
    for row in rows:
        m,K = row["m"],row["K"]
        lhs = lambda a: m*m*K-a*(K-a)
        need = sum(range(m*m-K+1))
        cap = next((a for a in range(K//2,-1,-1) if lhs(a)>=need),-1)
        assert cap==row["cap"]
        stack = [([0]*m,[m]*m,cap)]
        residual = []
        for log,*tail in row["events"]:
            L,U,A = stack.pop()
            checks["boxes"] += 1
            for claimed,lam,mu,bound,_ in log:
                assert A>=sum(L)
                U,A = impose(L,U,A)
                assert A==claimed and -1<=bound<A
                print(m,K,A,lam,mu,K-bound-1,*L,*U,file=program.stdin,flush=True)
                assert program.stdout.readline().strip()=="excluded",(m,A,bound)
                checks["independent_forward_bounds"] += 1
                A = bound
            if not tail:
                assert A<sum(L)
                continue
            U,A = impose(L,U,A)
            if tail==[None]:
                assert L==U
                residual.append(L)
                leaves.append(finish_small(m,K,L))
                continue
            j,cut = tail
            assert 1<=j<=m and L[j-1]<=cut<U[j-1]
            stack.append((L,U[:j-1]+[min(x,cut) for x in U[j-1:]],A))
            stack.append(([max(x,cut+1) for x in L[:j]]+L[j:],U,A))
        assert not stack and residual==row["unresolved"]
        checks["sizes"] += 1
        if m%25==0:
            print(m,dict(checks),flush=True)
    return dict(input_sha256=sha256(cases).hexdigest(),checks=checks,point_profiles=leaves)


def confirm_upper(m,k):
    # Test actual adjacent exchanges on labeled tasks. Reprice each step in UV units.
    M = m*m
    def tri(j):
        return j*(j+1)//2
    t = max(j for j in range(m) if m*j+tri(j)<=M)
    delta = M-m*t-k
    if k>=tri(t+1):
        t,width,depth = t+1,1,0
    elif k>=tri(t)+tri(max(delta,0)):
        width,depth = 1,max(delta,0)
    else:
        assert m-t>=2
        width,depth = 2,(delta+1)//2
    u = [max(depth-j,0) for j in range(m)]
    v = [max(t-width*(i//width),0) for i in range(m)]
    extra = k-sum(u)-sum(v)
    assert extra>=0
    for j in range(m):
        add = min(m-u[j],extra)
        u[j] += add
        extra -= add
    assert extra==0
    n = 4*m
    order = list(range(n))
    high = [int(i%(2*m)<m) for i in order]
    initial = sum((n-1-pos)*high[x] for pos,x in enumerate(order))
    assert initial==5*M-m and 4*m*10000+2*m*50000+500000000*initial<=10**15
    cost,steps = initial,0
    def swap(j):
        nonlocal cost,steps
        assert 0<=j<n-1
        x,y = order[j],order[j+1]
        cost += high[y]-high[x]
        assert cost<=initial
        order[j],order[j+1] = y,x
        steps += 1
    def full():
        assert cost==sum((n-1-pos)*high[x] for pos,x in enumerate(order))
    for j,d in enumerate(u):
        for l in range(d):
            swap(m-1-j+l)
    for i,d in enumerate(v):
        for l in range(d):
            swap(3*m+i-l-1)
    assert steps==k
    full()
    cursor = 0
    for i in range(0,m,width):
        stop = 2*m+min(i+width,m)+m-v[i]
        for p in range(2*m-1,-1,-1):
            for j in range(cursor+p,stop-2*m+p):
                swap(j)
        cursor = stop-2*m
        full()
    # A final suffix of B-high items can occur in the very small cases.
    for p in range(2*m-1,-1,-1):
        for j in range(cursor+p,2*m+p):
            swap(j)
    assert steps==k+4*M
    target = list(range(2*m,n))+list(range(2*m))
    for i,x in enumerate(target):
        j = order.index(x)
        for p in range(j-1,i-1,-1):
            swap(p)
    full()
    assert order==target and cost==initial and steps==4*M+2*k
    return steps


if __name__=="__main__":
    assert __debug__
    rows = json.loads(gzip.decompress((HERE/"zero-results.json.gz").read_bytes()))
    upper = [confirm_upper(row["m"],row["K"]+1) for row in rows]
    print("Upper words",len(upper),"steps",sum(upper),flush=True)
    with TemporaryDirectory(dir=HERE,prefix="forward-") as tmp:
        assert Path(tmp).resolve().parent==HERE
        exe = Path(tmp)/("forward.exe" if os.name=="nt" else "forward")
        run([os.environ.get("CXX","g++"),"-O2","-std=c++17",
             str(HERE/"zero_forward.cpp"),"-o",str(exe)],check=True)
        with Popen([str(exe)],stdin=PIPE,stdout=PIPE,text=True) as program:
            report = replay(program)
            program.stdin.close()
            assert program.wait()==0
    print(report,flush=True)
    report["distances"] = upper
    (HERE/"zero-audit.json").write_bytes((json.dumps(report,indent=2)+"\n").encode())
