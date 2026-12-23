"""Finite, score-free certificate for the 125 zero-slack four-block instances."""
from collections import Counter
from hashlib import sha256
from itertools import combinations_with_replacement
from pathlib import Path
from random import Random
from subprocess import run, Popen, PIPE
from tempfile import TemporaryDirectory
import gzip
import json
import os

from budget_check import closed

HERE = Path(__file__).resolve().parent


def direct(m,K,A,lam,mu,L,U):
    """Small proof check. Try every b. Evaluate D,Z directly, no states."""
    result = -1
    for vec in combinations_with_replacement(range(m+1),m):
        rem = K-sum(m-b for b in vec)
        if rem<=result:
            continue
        b = (0,)+vec
        for i in range(1,m+1):
            d = max(b[i]-b[k]-lam*(i-1-k) for k in range(i))
            z = max(j-i+1-mu*(b[j]-b[i]) for j in range(i,m+1))
            E = m*(b[i]-i+1)-K
            required = []
            for row in range(m):
                q = max([0]+[k+1-(m-U[k])//mu for k in range(row)])
                for v in range(L[row],U[row]+1):
                    p = max(lam*min(v,U[f])-(m-f-1) for f in range(row,m))
                    if lam*(E-v*d-q*(m-i+1)-(row-q)*z)<=p*(b[i]-d):
                        required.append(v)
                        break
                else:
                    required.append(m+1)
            minimum = [max(required[j:]) for j in range(m)]
            if any(x>y for x,y in zip(minimum,U)) or sum(minimum)>A:
                break
        else:
            result = rem
    return result


def tighten(L,U,A):
    # For a proposed u_j=v, all previous u_i must be at least v.
    base = sum(L)
    top = []
    for j,(lo,hi) in enumerate(zip(L,U)):
        hi += 1
        while lo+1<hi:
            v = (lo+hi)//2
            if base+sum(max(0,v-x) for x in L[:j+1])<=A:
                lo = v
            else:
                hi = v
        top.append(lo)
    return top


def exclude(m,check):
    K = closed(m,0)[1]-1
    remaining = m*m-K
    room = m*m*K-remaining*(remaining+1)//2
    cap = max((v for v in range(K//2+1) if v*(K-v)<=room),default=-1)
    stack = [([0]*m,[m]*m,cap)]
    events = []
    unresolved = []
    while stack:
        L,U,A = stack.pop()
        low = sum(L)
        log = []
        while A>=low:
            U = tighten(L,U,A)
            A = min(A,sum(U))
            trials = ((2,2),(3,3)) if A>=m else ((5,5),(7,7),(4,4))
            for lam,mu in trials:
                bound,n = check(m,K,A,lam,mu,L,U)
                if bound<A:
                    log.append([A,lam,mu,bound,n])
                    A = bound
                    break
            else:
                break
        if A<low:
            events.append([log])
            continue
        j = max(range(m),key=lambda i:(U[i]-L[i])**2*(i+1))
        if U[j]==L[j]:
            unresolved.append(L)
            events.append([log,None])
            continue
        cut = (U[j]+L[j])//2
        events.append([log,j+1,cut])
        stack.append((L,[min(x,cut) if i>=j else x for i,x in enumerate(U)],A))
        stack.append(([max(x,cut+1) if i<=j else x for i,x in enumerate(L)],U,A))
    return dict(m=m,K=K,cap=cap,unresolved=unresolved,events=events)


def verify(program):
    def check(m,K,A,lam,mu,L,U):
        print(m,0,0,A,lam,0,0,K,mu,*L,*U,file=program.stdin,flush=True)
        return tuple(map(int,program.stdout.readline().split()))

    rng = Random(148230)
    agreement = Counter()
    for m in range(2,7):
        for _ in range(40):
            raw = [sorted((rng.randrange(m+1) for _ in range(m)), reverse=True) for _ in range(2)]
            lo = list(map(min,*raw))
            hi = list(map(max,*raw))
            args = (m,rng.randint(0,m*m),rng.randint(sum(lo),sum(hi)),
                    rng.randint(1,5),rng.randint(1,5),lo,hi)
            value,_ = check(*args)
            assert value==direct(*args),args
            agreement["empty" if value==-1 else "nonempty"] += 1
    print("Direct checks",agreement,flush=True)
    rows = []
    for m in range(1,126):
        row = exclude(m,check)
        if row["unresolved"]:
            print("UNRESOLVED",m,len(row["unresolved"]),row["unresolved"][0],flush=True)
        rows.append(row)
        if m%25==0:
            print("Sizes",m,"boxes",sum(len(v["events"]) for v in rows),flush=True)
    return rows


if __name__=="__main__":
    assert __debug__
    with TemporaryDirectory(dir=HERE,prefix="zero-") as tmp:
        assert Path(tmp).resolve().parent==HERE
        exe = Path(tmp)/("curves.exe" if os.name=="nt" else "curves")
        run([os.environ.get("CXX","g++"),"-std=c++17","-O2",
             str(HERE/"finite_gate.cpp"),"-o",str(exe)],check=True)
        with Popen([str(exe),"curves"],stdin=PIPE,stdout=PIPE,text=True) as program:
            rows = verify(program)
            program.stdin.close()
            assert program.wait()==0
    data = (json.dumps(rows,separators=(",",":"))+"\n").encode()
    name = HERE/"zero-results.json.gz"
    if name.exists():
        assert gzip.decompress(name.read_bytes())==data
    else:
        name.write_bytes(gzip.compress(data,mtime=0))
    print("Rows",len(rows),"complete",sum(not r["unresolved"] for r in rows),sha256(data).hexdigest())
