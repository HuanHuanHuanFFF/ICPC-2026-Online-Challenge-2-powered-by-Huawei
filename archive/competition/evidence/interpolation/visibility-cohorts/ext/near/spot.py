"""Read and check the 500-task five-group example with exact log-gap bounds."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from pathlib import Path
from math import comb, factorial
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
from native_input import native_bytes
from given_routes import Graph

BUDGET=40_000_000_000
D=119
T=117
N=10
SIZE=(1,3,D,T,N)
V=(0,3,D,0,0)
X=(1,0,0,T,N)
U=(1,1,D-2,0,0)
Y=(1,0,D,0,0)
W=(1,0,D,0,1)
Z=(1,0,D-1,1,0)
GROUP=[g for g in (0,1,3,2,4) for _ in range(SIZE[g])]


def word(counts):
    counts=list(counts)
    bits=[]
    for g in GROUP:
        bits.append(int(counts[g]>0))
        counts[g]-=bits[-1]
    assert sum(map(abs,counts))==0
    return tuple((i^(bits[i//2]!=int(GROUP[i//2] in (1,2))))+1 for i in range(500))


def milli(n):
    return f"{n//1000}.{n%1000:03d}"


def integer(x):
    assert x==int(x)
    return int(x)


def build():
    eps,eta,sigma,tau,nu,de,rho,omega,kappa=map(F,
        ".02925 .00825 .9435 .00060 .016 .003 .000100 .000300 .000016".split())
    beta=1+eps
    wt=(3*beta-de,beta,F(1),1+nu,eta)
    linear=(3*(tau-sigma)-de**2-kappa,tau-sigma,-sigma,omega-sigma,rho)
    gain=[integer(8000*a) for a in wt]
    penalty=[integer(80000000*a-80000*b) for a,b in zip(wt,linear)]
    risk=[min(1000,p//80000) for p in penalty]
    cost=[p-80000*r for p,r in zip(penalty,risk)]
    quality=4_000_000-gain[0]-D*gain[2]
    rows=[f"500 1 {BUDGET}"]
    entries={}
    for i,g in enumerate(GROUP):
        price=(10000,1000,2,50,1)[g]
        high=(cost[g]+price-1)//price
        low=high*price-cost[g]
        pair=[(low,price),(high,1)]
        on=g in (1,2)
        if on: pair.reverse()
        entries[2*i+int(not on)]=g
        for o,p in pair:
            q=min(100000,max(0,quality-(len(rows)-1)*100000))
            rows.append(f"{milli(q)} {o} {p} 1")
    for tab in (gain,risk):
        for i in range(500):
            row=["0"]*500
            if i in entries: row[i^1]=milli(tab[entries[i]])
            rows.append(" ".join(row))
    rows.append("0")
    rows.extend(f"{i+1} {i+2}" for i in range(0,500,2) for _ in range(2))
    return ("\n".join(rows)+"\n").encode("ascii"),gain,cost,risk

def read(raw):
    g=Graph.parse(raw)
    assert native_bytes(raw,word(X))==native_bytes(raw,word(V))==(raw,(0,0))
    zero=g.judge(word((0,0,0,0,0)))
    assert zero.legal and zero.G==0 and zero.R==0
    # Physical single flips with actual task labels.
    inc=[None]*5
    start=word((0,0,0,0,0))
    for i,j in enumerate(GROUP):
        w=list(start)
        w[2*i],w[2*i+1]=w[2*i+1],w[2*i]
        result=g.judge(w)
        assert result.legal
        values=(result.G,result.C-zero.C,result.R)
        assert min(values)>=0
        if inc[j] is None: inc[j]=values
        assert inc[j]==values
    gain,cost,risk=map(list,zip(*inc))
    top=g.judge(word(SIZE))
    assert top.C==zero.C+sum(u*v for u,v in zip(SIZE,cost))<=BUDGET
    assert top.legal
    values=[g.judge(word(p)) for p in (V,X,U,Y,W,Z)]
    assert all(r.legal for r in values)
    assert values[3].score<values[0].score<min(values[i].score for i in [1,2,4,5])
    return g.Q,zero.C,gain,cost,risk,top.C,values


def log_gap(x,y,inc):
    # Seven odd powers and the first omitted term. 45045 is a multiple of
    # every odd integer up to 15.
    a=x-y
    s=x+y
    a2=a*a
    s2=s*s
    val=45045
    power=1
    for i in (3,5,7,9,11,13):
        power*=a2
        val=val*s2+(45045//i)*power
    div=45045*s**13*(s2-a2)
    scaled=2*a*val*(s2-a2)*BUDGET-inc*div
    remainder=2*abs(a)*power*a2*(45045//15)*BUDGET
    assert abs(scaled)>remainder or scaled==remainder==0
    return scaled>=0,(abs(scaled)-remainder)*10**16//(div*BUDGET)


def layers(q,base,gain,cost,risk):
    penalty=[c+80000*r for c,r in zip(cost,risk)]
    origin=q+3*gain[1]+D*gain[2]
    charge=3*penalty[1]+D*penalty[2]
    exponent=-F(base+charge,BUDGET)
    floor=F(100*origin,q+499*100000)*sum(exponent**i/factorial(i) for i in range(20))
    hi=set()
    lo=set()
    missing={}
    count=labelled=0
    gap_min=(10**18,None)
    nearby=0
    for x,y,z,m in product(range(2),range(4),range(D+1),range(T+1)):
        g=q+x*gain[0]+y*gain[1]+z*gain[2]+m*gain[3]
        c=x*penalty[0]+y*penalty[1]+z*penalty[2]+m*penalty[3]-charge
        for e in range(N+1):
            p=(x,y,z,m,e)
            good,gap=log_gap(g+e*gain[4],origin,c+e*penalty[4])
            if p!=V: gap_min=min(gap_min,(gap,p))
            certain=p==V or int(floor)*gap>1000001
            if good:
                count+=1
                labelled+=comb(3,y)*comb(D,z)*comb(T,m)*comb(N,e)
            if good and certain: lo.add(p)
            if good or not certain: hi.add(p)
            if not certain: missing[str(p)]=gap
            if x+3-y+D-z+m+e<=4:
                assert p==V or p not in hi,p
                nearby+=1
            if x and y and z>=D-1:
                assert p not in hi,p
    details=dict(min_log_gap_1e16=gap_min,score_floor=int(floor),ambiguous=missing,
                 count=count,nearby=nearby,labelled=labelled)
    return lo,hi,details


def checks(low,high):
    assert X in low and V in low and U in low and W in low and Z in low and Y not in high
    # Check a superset of the witness tuples reached in the paper proof.
    visited=set()
    modes=0
    for x,y in product(range(2),range(4)):
        p=3-y
        for o in range(N+1):
            left=max(0,o-2 if x else o+p-1)
            right=min(T,D-1-y,D-y-o) if x else min(T,D-1-o)
            for m in range(left,right+1):
                z=D+3*(1-x)-y-1-m
                for o1 in range(o+1):
                    e=o1 if m>=15 else N-o+o1
                    val=(x,y,z,m,e)
                    assert val in low,val
                    visited.add(val)
                    modes+=1
    path=[X]+[(1,0,D-1-m,m,N) for m in range(T,-1,-1)]
    path.extend((1,1,D-2,0,e) for e in range(N,-1,-1))
    assert path[-1]==U and all(p in low for p in path)
    assert max(sum(abs(x-y) for x,y in zip(p,q)) for p,q in zip(path,path[1:]))==2
    hidden=[0,0,0,0]
    for a,b,i,m in product(range(2),range(4),range(D+1),range(T+1)):
        e=D+2-a-b-i-m
        if e<0 or e>N: continue
        if e: j=0
        elif i and m: j=1
        elif not i:
            assert a==1 and b==3
            j=2
        else:
            assert b>=1 and i>=2
            j=3
        hidden[j]+=comb(3,b)*comb(D,i)*comb(T,m)*comb(N,e)
    assert sum(hidden)==comb(sum(SIZE),D+2)
    return dict(modes=modes,witness_counts=len(visited),steps_to_u=len(path)-1,
                hidden_by_W_Z_V_U=hidden)


def main():
    path=HERE/"d119.in.gz"
    data,g,c,r=build()
    if "--emit" in sys.argv:
        path.write_bytes(gzip.compress(data,compresslevel=9,mtime=0))
    raw=gzip.decompress(path.read_bytes())
    assert raw==data
    q,base,gain,cost,risk,maximum,values=read(raw)
    assert (gain,cost,risk)==(g,c,r)
    low,high,stats=layers(q,base,gain,cost,risk)
    assert low==high
    return dict(raw_sha256=sha256(raw).hexdigest(),counts=2*4*(D+1)*(T+1)*(N+1),
                k=250,d=119,r=5,w=130,milli_quality=q,cost_base=base,cost_max=maximum,
                gain=gain,cost=cost,risk=risk,
                scores={p:str(v.score) for p,v in zip("VXUYWZ",values)},
                **stats,**checks(low,high))


if __name__=="__main__":
    print(json.dumps(main(),indent=2))
