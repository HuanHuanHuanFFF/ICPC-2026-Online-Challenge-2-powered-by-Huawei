"""Native witnesses for the small-radius family. Standard library only."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from math import ceil, comb, factorial
from pathlib import Path
from subprocess import run
import gzip
import json
import sys

HERE = Path(__file__).resolve().parent
BUDGET = 20_000_000_000
MAXD = {3:54, 4:35, 5:23, 6:16, 7:12, 8:9}

SPEC={
    # epsilon, eta, sigma, tau, rho, delta, kappa
    3: ".634 .278 -.206 .341 .077575 .001 .000124",
    4: ".499 .163 .008 .247 .026800 .002 .000121",
    5: ".399 .098 .206 .157 .009800 .002 .000096",
    6: ".3325 .065 .338 .109 .004350 .002 .000046",
    7: ".2855 .04725 .430 .0812 .002275 .00075 .0000244375",
    8: ".2495 .035 .5025 .06215 .001300 .002 .000046",
}


def integer(x):
    assert x == int(x)
    return int(x)


def token(milli):
    return f"{milli//1000}.{milli%1000:03d}"


def dimensions(b,d):
    row = 4 if b==3 and d<=12 else b
    eps,eta,sigma,tau,rho,delta,kappa = map(F,SPEC[row].split())
    m = min(ceil(d/eta)+(2 if row==3 else 4),249-b-d)
    weights = [b*(1+eps)-delta,1+eps,F(1),eta]
    linear = [b*(tau-sigma)-delta**2-kappa,tau-sigma,-sigma,rho]
    gain = [integer(8000*w) for w in weights]
    penalty = [integer(40_000_000*w-40000*t) for w,t in zip(weights,linear)]
    return m,gain,penalty


def task_data(b,d):
    m,gain,penalty = dimensions(b,d)
    size = (1,b,d,m)
    n = 2*sum(size)
    q = 4_000_000-gain[0]-d*gain[2]
    assert 0 < q <= n*100000
    risk = [min(1000,p//40000) for p in penalty]
    fee = [p-40000*r for p,r in zip(penalty,risk)]
    rows = [f"{n} 1 {BUDGET}"]
    inv = []
    base,tokens = 0,1
    for g,count in enumerate(size):
        price = (10000,1000,1,1)[g]
        large = (fee[g]+price-1)//price
        small = large*price-fee[g]
        for _ in range(count):
            on = g in (1,2)
            pair = [(small,price),(large,1)]
            for out,p in pair:
                base += out+tokens*p
                tokens += out
            inv.append((g,on))
            for out,p in reversed(pair) if on else pair:
                milli = min(100000,max(0,q-100000*(len(rows)-1)))
                rows.append(f"{token(milli)} {out} {p} 1")
    for table in (gain,risk):
        for g,on in inv:
            i = (len(rows)-1-n)%n
            for j in (i,i+1):
                row = ["0"]*n
                if bool(j%2)!=on:
                    row[j^1]=token(table[g])
                rows.append(" ".join(row))
    rows.append("0")
    rows.extend(f"{i+1} {i+2}" for i in range(0,n,2) for _ in range(2))
    data = ("\n".join(rows)+"\n").encode("ascii")
    max_fee = base + sum(x*y for x,y in zip(fee,size))
    assert 0 < max_fee <= BUDGET
    return data,size,q,base,gain,penalty,max_fee


# Compare log(x/y) with cost/B. Compute a rational enclosure using the first
# six odd powers of (x-y)/(x+y). Common denominator 45045*(x+y)^11*(4xy).
DEN = 45045
def logarithm(x,y,cost):
    a,s=x-y,x+y
    a2,s2=a*a,s*s
    acc,power=DEN,1
    for i in (3,5,7,9,11):
        power*=a2
        acc=acc*s2+(DEN//i)*power
    width=2*abs(a)*power*a2*(DEN//13)
    center=2*a*acc*(s2-a2)
    denom=DEN*s**11*(s2-a2)
    m=center*BUDGET-denom*cost
    gap=width*BUDGET
    assert m==0 and gap==0 or abs(m)>gap
    # Positive integer lower bound in 1e-15 units for the absolute log gap.
    return m>=0, (abs(m)-gap)*10**15//(denom*BUDGET)


def rate_floor(q,n,x,penalty):
    t=-F(penalty,BUDGET)
    return F(100*x,q+100000*(n-1))*sum(t**j/factorial(j) for j in range(16))


def layers(size,q,base,gain,penalty):
    _,b,d,m=size
    v=(0,b,d,0)
    X=q+b*gain[1]+d*gain[2]
    P=base+b*penalty[1]+d*penalty[2]
    floor=rate_floor(q,2*sum(size),X,P)
    assert floor > 1
    high_lo,high_hi={},{}
    minimum=10**20
    counts=[0,0,0]
    for x,y,z in product(range(2),range(b+1),range(d+1)):
        g=q+x*gain[0]+y*gain[1]+z*gain[2]
        c=base+x*penalty[0]+y*penalty[1]+z*penalty[2]-P
        lo,hi=0,0
        for e in range(m+1):
            yes,delta=logarithm(g+e*gain[3],X,c+e*penalty[3])
            is_v=(x,y,z,e)==v
            if not is_v:
                minimum=min(minimum,delta)
            # The same gap covers raw and rounded comparisons.
            sure=is_v or delta*int(floor)>100001
            if sure and yes:
                lo|=1<<e
                counts[0]+=1
            counts[1]+=yes
            if yes or not sure:
                hi|=1<<e
                counts[2]+=1
        if lo: high_lo[x,y,z]=lo
        if hi: high_hi[x,y,z]=hi
    return high_lo,high_hi,counts,minimum,int(floor)

def verify_masks(size,lower,upper):
    _,b,d,m=size
    v=(0,b,d)
    assert lower[v]==1 and upper[v]==1
    assert lower[1,0,0]>>m==1
    assert lower[1,1,d-2]&1 and lower[1,0,d]&2 and not upper[1,0,d]&1
    for (x,y,z),mask in upper.items():
        assert not (x and y>=1 and z>=d-1)
        if (x,y,z)!=v:
            assert x+b+d-y-z+(mask&-mask).bit_length()-1>=b+2
    # Union over a box of the first three counts. Test each remaining O pattern.
    modes=0
    for x0,x1 in ((0,0),(1,1),(0,1)):
        for left in range(b+1):
            for right in range(left,b+1):
                rows=[0]*(d+1)
                for x,y,z in product(range(x0,x1+1),range(left,right+1),range(d+1)):
                    rows[z]|=lower.get((x,y,z),0)
                for u in range(d+1):
                    mask=0
                    for w in range(u,d+1):
                        mask|=rows[w]
                        t=d-((x0==x1)+left+b-right+u+d-w)
                        if t<0: continue
                        modes+=t+1
                        for e in range(t+1):
                            assert (mask>>e)&((1<<(m-t+1))-1), (x0,x1,left,right,u,w,t,e)
    # Direct path: increment I, then swap one I back for a B. On a row, all
    # O coordinates in the listed interval are individually admissible.
    way=[(1,0,z) for z in range(d)]+[(1,1,d-2)]
    e=m
    steps=0
    for p,q in zip(way,way[1:]):
        a,c=lower[p],lower[q]
        assert a>>e&1
        limit=b+1-sum(abs(x-y) for x,y in zip(p,q))
        found=False
        for offset in range(limit+1):
            for start in range(e,-1,-1):
                if not a>>start&1: break
                if start>=offset and c>>(start-offset)&1:
                    steps+=e-start+1
                    e=start-offset
                    found=True
                    break
            if found: break
        assert found, (p,q,e,limit,a,c)
    assert (lower[way[-1]]&((2<<e)-1))==((2<<e)-1)
    # Every hidden set of d+2 coordinates contains an O, or a B and two I.
    total=0
    for a,y,z in product(range(2),range(b+1),range(d+1)):
        e=d+2-a-y-z
        if not 0<=e<=m: continue
        assert e or (y>=1 and z>=2)
        total+=comb(b,y)*comb(d,z)*comb(m,e)
    assert total==comb(sum(size),d+2)
    return modes,steps+e


def verify(b,d,checker=None):
    data,size,q,base,gain,penalty,maximum=task_data(b,d)
    lo,hi,counts,gap,floor=layers(size,q,base,gain,penalty)
    modes,steps=verify_masks(size,lo,hi)
    k=sum(size)
    out = dict(d=d,b=b,m=size[-1],k=k,r=b+2,w=k-d-1,modes=modes,steps_to_u=steps,
               max_fee=maximum,score_floor=floor,log_gap_floor_1e15=gap,high_counts=counts,
               input_sha256=sha256(data).hexdigest())
    assert counts[0]==counts[1]==counts[2] and gap*floor>=217686
    if checker:
        line=(f"{b} {d} {size[-1]}\n").encode()
        other=run([checker],input=line+data,capture_output=True,check=True)
        accepted,rounded,max_fee,patterns,quick=map(int,other.stdout.split())
        assert accepted==counts[1] and counts[0]<=rounded<=counts[2]
        assert (maximum,modes)==(max_fee,patterns)
        out.update(rounded=rounded,independent_xu_width=quick)
    if d==MAXD[b]:
        path=HERE/f"r{b+2}.in.gz"
        if "--emit" in sys.argv:
            path.write_bytes(gzip.compress(data,compresslevel=9,mtime=0))
        if path.is_file(): assert gzip.decompress(path.read_bytes())==data
    return out


if __name__=="__main__":
    outcomes=[]
    checker=sys.argv[sys.argv.index("--check")+1] if "--check" in sys.argv else None
    for b,limit in MAXD.items():
        for d in range(9,limit+1):
            try: outcomes.append(verify(b,d,checker))
            except Exception:
                print("Failure at",b,d,file=sys.stderr)
                raise
    print(json.dumps(outcomes,indent=2))
