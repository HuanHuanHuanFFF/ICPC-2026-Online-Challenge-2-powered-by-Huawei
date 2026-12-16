"""Small counterexamples; export official-format inputs and verify all orders."""
from fractions import Fraction as F
from itertools import permutations
from pathlib import Path
import sys
from score_cert import Amount,raw_interval,cmp,floors,ceils


def examples():
    # name, p, O, B, windows (1-based), DAG, S in thousandths, T in thousandths
    full3=[(1,3)]*3
    yield ("miss_cost3",[92,1,89],[0,1,0],1000,full3,[],
           {12:1000,13:55000,32:45000,21:65000},{})
    yield ("miss_risk3",[1,1,1],[0,0,0],3,full3,[],
           {12:1000,13:50110,32:50011,21:50210},{13:494,21:993})
    yield ("miss_cost5",[1,1,89,92,1],[1,0,0,0,0],1000,[(1,4)]+[(1,5)]*4,
           [(2,3),(3,4),(4,5)],{12:1000,41:50000,15:50000,31:55000,14:55000,21:60000,13:60000},{})
    for h in [1,2]:
        S={i*10+i+1:50000 for i in range(1,5)}
        S[21],S[13]=(100000,100000) if h==1 else (60000,59000)
        S[35]=S[54]=40000 if h==1 else 41000
        yield (f"twin{h}",[1]*5,[0,h,0,h,0],11*h,[(1,2)]*2+[(3,3)]+[(4,5)]*2,[],S,{})


def token(x):
    return f"{x//1000}.{x%1000:03d}"


def check(item,output):
    name,p,o,b,w,dag,S,T=item
    n=len(p)
    P=tuple(range(1,n+1))
    lines=[f"{n} 1 {b}"]+[f"0 {y} {x} 1" for x,y in zip(p,o)]
    for m in (S,T):
        for i in P:lines.append(" ".join(token(m.get(10*i+j,0)) for j in P))
    lines.append(str(len(dag)))
    lines.extend(f"{a} {d}" for a,d in dag+w)
    if output:
        (output/(name+".in")).write_text("\n".join(lines)+"\n",encoding="ascii")
        (output/(name+".root")).write_text(" ".join(map(str,P))+"\n",encoding="ascii")
    print(name)
    records=[]
    for X in permutations(P):
        if any(not(w[v-1][0]<=i<=w[v-1][1]) for i,v in enumerate(X,1)):continue
        if any(X.index(u)>X.index(v) for u,v in dag):continue
        E=[a*10+d for a,d in zip(X,X[1:])]
        d=sum(v!=u+1 for u,v in zip(X,X[1:]))
        amount=1;c=0
        for v in X:
            c+=p[v-1]*amount+o[v-1];amount+=o[v-1]
        h=sum(S.get(e,0) for e in E);t=sum(T.get(e,0) for e in E)
        a=Amount(h,c,t);score="overbudget"
        if c<=b:
            lo,hi=raw_interval(a,b,100000*(n-1))
            score=f"[{floors(lo,12)},{ceils(hi,12)}]"
            records.append((d,a,X))
        print("".join(map(str,X)),f"d={d} H={h} C={c} T={t}",score)
    if name.startswith("miss"):
        two=sorted([r for r in records if r[0]==2],key=lambda r:r[1].h)
        assert len(two)==3
        x,y,z=[r[1] for r in two]
        assert all(cmp(y,a,b)>0 for _,a,_ in records if a!=y)
        def loss(a):return F(a.cost,b)+F(a.risk,500000)
        excess=(loss(y)-loss(x))*(z.h-y.h)-(loss(z)-loss(y))*(y.h-x.h)
        assert excess>0
        print("unsupported_gap_cross",excess,"raw_winner",two[1][2])
    else:
        root=next(a for d,a,_ in records if d==0)
        assert all(cmp(a,root,b)<0 for d,a,_ in records if d==2)
        assert sum(d==4 and cmp(a,root,b)>0 for d,a,_ in records)==1
        assert len(records)==(3 if name=="twin1" else 4)


if __name__=="__main__":
    dest=Path(sys.argv[1]) if len(sys.argv)>1 else None
    if dest:dest.mkdir(parents=True,exist_ok=True)
    for case in examples():check(case,dest)
    print("PASS")
