"""Independent replay of one logged d=4 synthetic witness, not a search."""
from pathlib import Path
from fractions import Fraction as F
import sys
from score_cert import Amount,raw_interval,floors,ceils

def require(ok,why):
    if not ok:raise ValueError(why)

def stream(u):
    while True:
        u^=(u<<13)&0xffffffff
        u^=u>>17
        u^=(u<<5)&0xffffffff
        yield u

def fields(line):
    return dict(pair.split("=") for pair in line.split()[1:])

def check(path):
    rows=Path(path).read_text(encoding="ascii").splitlines()
    head=fields(next(line for line in rows if line.startswith("M1 ")))
    n=500
    require(int(head["n"])==n and head["engine"]=="W4" and head["fixed"]=="0","header")
    root=tuple(range(1,n+1))
    X=tuple(map(int,next(line for line in rows if line.startswith("X 4 ")).split()[2:]))
    expected=tuple([*range(1,273),*range(274,455),*range(473,501),*range(455,473),273])
    require(sorted(X)==list(root) and X==expected,"wrong permutation")
    # The generator gives full windows, and there are no external anchors.
    pos={x:i for i,x in enumerate(X,1)}
    require(all(1<=pos[x]<=n for x in root),"window")
    rng=stream(0x78498102);dag=set()
    while len(dag)<1200:
        a,b=1+next(rng)%n,1+next(rng)%n
        if a!=b:dag.add((min(a,b),max(a,b)))
    require(all(pos[a]<pos[b] for a,b in dag),"precedence")
    P_edges=set(zip(root,root[1:]));X_edges=set(zip(X,X[1:]))
    require(len(P_edges-X_edges)==4,"distance")
    affected=P_edges | X_edges
    rng=stream(0xf23a96d1)
    P={};O={};q={};quality=0;prices={}
    for i in root:
        P[i]=1+next(rng)%10000;O[i]=next(rng)%50001;q[i]=1+next(rng)%10000
        quality+=next(rng)%100001
        for j in root:
            if j==i:continue
            su,ru=next(rng),next(rng)
            if (i,j) in affected:
                prices[i,j]=(90000+su%10001,ru%101) if j==i+1 else (50000+su%50001,ru%1001)
    def eval_one(a):
        L=10000;c=0
        for i in a:
            c+=L*P[i]+O[i]*q[i];L+=O[i]
        h,t=map(sum,zip(*(prices[u,v] for u,v in zip(a,a[1:])) ))
        return Amount(quality+h,c,t)
    p,x=eval_one(root),eval_one(X)
    U=quality+100000*(n-1)
    require(int(head["B"])==p.cost>=x.cost and int(head["U"])==U,"cost/header")
    for d,record in ((0,p),(4,x)):
        row=fields(next(line for line in rows if line.startswith(f"L d={d} ")))
        require(Amount(*(int(row["radius"+k]) for k in "HCR"))==record,"component mismatch")
        require(int(row["wonAt"])==d,"wrong distance record")
    def saving(a,b):
        return sum(O[u]*P[v]-P[u]*O[v] for u in a for v in b)
    first=saving([273],range(274,501));second=saving(range(455,473),range(473,501))
    require(first+second==p.cost-x.cost,"inversion fee")
    print("synthetic=spray n=500 m=1200 unique_witness=1 root=tight d=4 dag_window_budget=PASS")
    print("deleted",sorted(P_edges-X_edges),"added",sorted(X_edges-P_edges))
    print("root",p,"witness",x)
    print("inverted_pairs",227+18*28,"fee_saved_parts",first,second,"fee_saved",first+second,
          "delta_H",x.h-p.h,"delta_T",x.risk-p.risk)
    a,b=raw_interval(p,p.cost,U);c,d=raw_interval(x,p.cost,U)
    require(c-b>=F("0.091888062063"),"claimed lower threshold")
    print("witness_gain",floors(c-b,12),ceils(d-a,12))
    print("PASS (witness only; lower-radius exclusion requires complete W4 replay)")

if __name__=="__main__":
    if len(sys.argv)!=2:sys.exit("check_spray4.py profile_quotient_spray.txt")
    check(sys.argv[1])

