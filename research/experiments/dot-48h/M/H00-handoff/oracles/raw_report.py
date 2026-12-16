"""Check M1 cumulative witnesses and bound the first radius for a raw gain.

Usage: python3 -B raw_report.py LOG DELTA [INSTANCE ROOT]
Without INSTANCE ROOT this is only a conditional summary of logged components.
Completion / optimality still requires re-running the enumerator.
"""
from fractions import Fraction as F
from pathlib import Path
import sys
from score_cert import Amount,cmp,raw_interval,floors,ceils


def need(condition,why):
    if not condition:raise ValueError(why)


def instance(path,root):
    words=iter(Path(path).read_text(encoding="ascii").split())
    def integer(lo,hi):
        z=next(words)
        need(z.isdigit() and lo<=int(z)<=hi,"invalid integer")
        return int(z)
    def real(hi):
        z=next(words)
        a,dot,b=z.partition(".")
        need(a.isdigit() and (not dot or (b.isdigit() and len(b)<=3)),"invalid decimal")
        x=int(a)*1000+int(b.ljust(3,"0"))
        need(x<=hi,"decimal out of range")
        return x
    n=integer(1,500);L=integer(1,200000);B=integer(1,10**15)
    jobs=[(real(100000),integer(0,50000),integer(1,10000),integer(1,10000)) for _ in range(n)]
    U=sum(a[0] for a in jobs)+100000*(n-1)
    S,T=([[real(hi if i!=j else 0) for j in range(n)] for i in range(n)] for hi in (100000,1000))
    arcs=[(integer(1,n)-1,integer(1,n)-1) for _ in range(integer(0,5000))]
    need(len(set(arcs))==len(arcs),"repeated arc")
    W=[(integer(1,n),integer(1,n)) for _ in range(n)]
    need(next(words,None) is None,"extra input")
    root=tuple(map(int,Path(root).read_text(encoding="ascii").split()))
    def evaluate(X):
        need(sorted(X)==list(range(1,n+1)),"not a permutation")
        pos=[0]*n;length=L;cost=h=t=0
        for i,v0 in enumerate(X):
            v=v0-1;pos[v]=i+1
            need(W[v][0]<=pos[v]<=W[v][1],"window violation")
            qual,out,p,q=jobs[v];h+=qual
            cost+=length*p+out*q;length+=out
            if i:
                h+=S[X[i-1]-1][v];t+=T[X[i-1]-1][v]
        need(all(pos[a]<pos[b] for a,b in arcs),"DAG violation")
        need(cost<=B,"over budget")
        return Amount(h,cost,t)
    evaluate(root)
    return n,B,U,root,evaluate


def keys(line):
    result={}
    for item in line.split()[1:]:
        key,value=item.split("=",1);need(key not in result,"duplicate key");result[key]=value
    return result


def gain(root,x,B,U,delta):
    if cmp(root,x,B)==0:return F(0),F(0),"below"
    for terms in (24,40,64,96,192):
        a,b=raw_interval(root,B,U,terms)
        c,d=raw_interval(x,B,U,terms)
        lo,hi=c-b,d-a
        if lo>=delta:return lo,hi,"hit"
        if hi<delta:return lo,hi,"below"
    return lo,hi,"rounding-unknown"


def report(log,delta,source=None):
    need(delta>0,"DELTA must be positive")
    lines=[s for s in Path(log).read_text(encoding="ascii").splitlines()
           if s.startswith(("M1 ","L ","X "))]
    need(len(lines)>=3 and len(lines)%2==1 and lines[0].startswith("M1 "),"missing M1 log")
    head=keys(lines[0])
    n,B,U,k=(int(head[v]) for v in ("n","B","U","k"))
    fixed=int(head.get("fixed","0"))
    need(fixed in (0,1),"unknown endpoint policy")
    need(1<=n<=500 and 0<=k<n and 1<=B<=10**15 and 100000*(n-1)<=U<=99900000,"bad header")
    if source:need((n,B,U)==source[:3],"instance/header mismatch")
    print("witness_check="+("input-replay" if source else "components-only"),
          "scope="+("fixed-ends" if fixed else "all-ends"),
          "exclusions=conditional-on-complete-enumeration","delta="+str(delta))
    lb=1;ub=None;complete=True;previous=None
    for d in range((len(lines)-1)//2):
        need(complete and d<=k and lines[2*d+1].startswith("L "),"unexpected layer")
        row=keys(lines[2*d+1]);status=row["status"]
        need(int(row["d"])==d and status in ("complete","unknown"),"layer order/status")
        need(0<=int(row["legal"])<=int(row["structural"]),"invalid counts")
        complete=status=="complete"
        parts=lines[2*d+2].split()
        need(parts[:2]==["X",str(d)],"missing witness")
        X=tuple(map(int,parts[2:]));need(sorted(X)==list(range(1,n+1)),"invalid witness")
        x=Amount(*(int(row["radius"+key]) for key in "HCR"))
        if source:need(source[4](X)==x,"component mismatch")
        if d==0:
            need(complete and (not source or X==source[3]),"root mismatch")
            root=x;arcs=set(zip(X,X[1:]));ends=X[0],X[-1]
        else:need(cmp(x,previous,B)>=0,"worse cumulative witness")
        if fixed:need((X[0],X[-1])==ends,"endpoints changed")
        actual=len(arcs-set(zip(X,X[1:])))
        need(actual==int(row["wonAt"])<=d,"wrong distance")
        a,b=raw_interval(x,B,U)
        lo,hi,verdict=gain(root,x,B,U,delta)
        if verdict=="hit":ub=actual if ub is None else min(ub,actual)
        if verdict=="below" and complete:lb=max(lb,d+1)
        if verdict=="below" and not complete:verdict="enumeration-unknown"
        print(f"d={d} done={int(complete)} at={actual} raw=[{floors(a,12)},{ceils(b,12)}]",
              f"gain=[{floors(lo,12)},{ceils(hi,12)}] {verdict}")
        previous=x
    need(ub is None or lb<=ub,"contradictory bounds")
    key="minimum_d_fixed_ends" if fixed else "minimum_d"
    if lb==n:print(key+"=unreachable")
    elif lb==ub:print(key+"="+str(lb))
    else:print(f"{key}=[{lb},{ub if ub is not None else '?'}]")


if __name__=="__main__":
    if len(sys.argv) not in (3,5):
        sys.exit("raw_report.py LOG DELTA [INSTANCE ROOT]")
    report(sys.argv[1],F(sys.argv[2]),instance(*sys.argv[3:]) if len(sys.argv)==5 else None)
