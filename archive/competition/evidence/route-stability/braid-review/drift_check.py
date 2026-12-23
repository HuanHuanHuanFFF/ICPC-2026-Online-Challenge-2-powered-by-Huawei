"""Independently cover all physical budget cases using the cuts.tsv trace."""
from hashlib import sha256
from itertools import combinations_with_replacement
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
import json
import os

from budget_check import closed

HERE = Path(__file__).resolve().parent
PROOF = HERE.parents[1]/"braid/limits/cuts.tsv"


def T(a):
    return a*(a+1)//2


def F(t,d):
    return T(t)+min(T(d),(t+1)//2+T((d+1)//2),t+1)


def verify_domains(lines):
    capacity = {}
    pairs = set()
    total = covered = points = 0
    for m in range(4,126):
        for t in range(m):
            if m*(m-t)<T(t):
                break
            assert t+2<=m
            for d in range(m):
                total+=1
                if d==0:
                    assert F(t,d)==T(t)
                    continue
                if not t:
                    assert F(t,d)==1
                    continue
                assert F(t,d)-F(t-1,d)<=t+1
                if F(t,d)==F(t,d-1):
                    continue
                K=F(t,d)-1
                room=m*m*K-T(m*t+d)
                lo,hi=-1,K//2+1
                while lo+1<hi:
                    mid=(lo+hi)//2
                    if mid*(K-mid)<=room:
                        lo=mid
                    else:
                        hi=mid
                capacity[(t,d,m)]=[lo]*(t+1)
                points+=t+1
                pairs.add((t,d))
        # Check inversion for every physical budget. The first possible K
        # must reach its own threshold, and K-1 must still be excluded.
        for sigma in range(m*m+1):
            K=closed(m,sigma)[1]
            for k in [K,K-1]:
                if k<0:
                    continue
                need=m*m-sigma-k
                t,d=divmod(max(0,need),m)
                if t<m and m*(m-t)>=T(t):
                    assert (F(t,d)<=k)==(k==K)
                else:
                    # Out of scope of the t-bound. Use the rounded cell sum.
                    assert k<K and m*k<m*T(t)+d*(t+1)
            covered+=1
    for n,N,t,d,K,l,h,before,s,after in lines:
        assert (t,d) in pairs and K==F(t,d)-1
        assert 4<=n<=N<=125 and 0<=l<=h<=t and -1<=after<before
        for m in range(n,N+1):
            current=capacity[t,d,m]
            for u in range(l,h+1):
                if current[u]>=u:
                    assert current[u]<=before, (m,t,d,u,before,current[u])
                    current[u]=min(current[u],after)
    residual=[(key,u,a) for key,row in capacity.items() for u,a in enumerate(row) if a>=u]
    assert not residual,residual[:5]
    return dict(rectangle_targets=total,turns=len(pairs),sizes_at_turns=len(capacity),
                first_entries=points,remaining=len(residual),budgets_m4_to_125=covered)


def literal(z,actual_prefix):
    # No state compression, used on tiny drift records only.
    n,N,t,d,K,l,h,A,s,_ = z
    U=[0]
    for j in range(1,t+1):
        a=min(A,K-F(t-j,d))
        if a<l:
            return -1
        possible=[v for v in range(h+1) if max(v,l)+(j-1)*v<=a]
        U.append(min(max(possible),U[-1] if j>1 else h) if j<=h else 0)
    U.append(0)
    P=[max([0]+[s*z-n+sum(v>=z for v in U) for z in range(1,y+1)]) for y in range(t+1)]
    Q=[max([0]+[s*f-n+U[f] for f in range(1,r+1)]) for r in range(t+1)]
    best=-1
    for u in combinations_with_replacement(range(t+1),t):
        if K-sum(u)<=best:
            continue
        V=(n,)+u[::-1]+(0,)*(n-t)
        if any((sum(V[1:j+1]) if actual_prefix else j*V[j])>K-F(t-j,d)
               for j in range(1,t+1)):
            continue
        for i in range(1,t+2):
            v=V[i]
            x=t+1-i-v
            if x<0:
                continue
            D=max(V[k]-v-s*(i-1-k) for k in range(i))
            Z=max(k-i+1-s*(v-V[k]) for k in range(i,n+1))
            y=used=0
            for r in range(t,-1,-1):
                if r==0:
                    y=max(y,l)
                while y<=U[r+1]:
                    rhs=s*y*D+P[y]*(n-v-D)+s*r*Z+Q[r]*(n-i+1-Z)
                    rhs+=(N-n)*max(0,s*(max(0,y-i+1)+max(0,r-v)-x)+P[y]+Q[r])
                    if rhs>=s*(n*x+d):
                        break
                    y+=1
                if y>U[r+1]:
                    used=A+1
                    break
                used+=y
            if used>A:
                break
        else:
            best=K-sum(u)
    return best


def inspect(lines,exe):
    digest=sha256()
    stronger=[]
    transitions=checked=small=0
    for start in range(0,len(lines),250):
        batch=lines[start:start+250]
        text="".join(" ".join(map(str,row))+"\n" for row in batch)
        raw=run([str(exe)],input=text.encode(),capture_output=True)
        result=raw.stdout.splitlines()
        if raw.returncode or len(result)!=len(batch):
            raise RuntimeError((start+len(result),result[-1:],raw.stderr))
        for row,data in zip(batch,result):
            bound,count=map(int,data.split())
            assert bound<=row[-1]
            if row[2]<=6:
                assert literal(row,True)==bound
                small+=1
            checked+=1
            transitions+=count
            digest.update(data+b"\n")
            if bound<row[-1]:
                stronger.append([checked,bound])
        if checked%1000==0:
            print("Checked",checked,"strictly stronger",len(stronger),flush=True)
    assert checked==len(lines)
    example=lines[86]
    demo=dict(record=example,coarse=literal(example,False),actual_prefix=literal(example,True))
    return dict(checked=checked,transitions=transitions,strict_count=len(stronger),
                stronger=stronger,direct_checks=small,lines_sha256=digest.hexdigest(),example=demo)


if __name__=="__main__":
    assert __debug__
    raw=PROOF.read_bytes()
    rows=[list(map(int,line.split())) for line in raw.splitlines()[1:]]
    report=dict(source_sha256=sha256(raw).hexdigest(),domains=verify_domains(rows))
    print(report,flush=True)
    with TemporaryDirectory(dir=HERE,prefix="drift-") as tmp:
        assert Path(tmp).resolve().parent==HERE
        for name in ("four_tiny","drift_forward"):
            exe=Path(tmp)/(name+(".exe" if os.name=="nt" else ""))
            run([os.environ.get("CXX","g++"),"-O2","-std=c++17",str(HERE/(name+".cpp")),"-o",str(exe)],check=True)
            if name=="four_tiny":
                small=[list(map(int,line.split())) for line in run([str(exe)],check=True,capture_output=True).stdout.splitlines()]
                assert [(m,s) for m,s,d in small]==[(m,s) for m in range(1,4) for s in range(m*m+1)]
                assert all(4*m*m+2*closed(m,s)[1]==d for m,s,d in small)
                report["direct_small"]=small
                print("Direct small distances",small,flush=True)
            else:
                report["forward"]=inspect(rows,exe)
    print({k:v for k,v in report["forward"].items() if k!="stronger"})
    (HERE/"drift-audit.json").write_bytes((json.dumps(report,indent=2)+"\n").encode())
