"""All 100001 quality ticks, with integer outward intervals and no floating point."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent
PLACES = 55
DEN = 10**PLACES
STEP = DEN//10**10


def down(z):
    return z.numerator//z.denominator


def up(z):
    return -down(-z)


def decay(x):
    assert 0<=x<=2
    a = term = F(1)
    for i in range(1,65):
        term*=x/i
        a+=term
    b = a+term*x/65/(1-x/66)
    return down(DEN/b),up(DEN/a)


def times(x,y):
    return x[0]*y[0]//DEN,(x[1]*y[1]+DEN-1)//DEN


def raw(u,interval,j):
    a=100*(5*j+u)
    b=5*(99800+j)
    return interval[0]*a//b,(interval[1]*a+b-1)//b


def minus(x,y):
    return x[0]-y[1],x[1]-y[0]


def fmt(x):
    z=abs(x)
    return ("-" if x<0 else "")+f"{z//DEN}.{z%DEN:0{PLACES}d}"


def nearest10(x):
    low,high=((v+STEP//2)//STEP for v in x)
    assert low==high
    return low


def compare(info):
    B,V,C=info["budget"],info["volume"],info["base_fee"]
    rate=F(25*V,B)+F(1,100000)
    center=1/rate
    assert F(106275,2)<center<F(531378,10)
    # All noncontacts receive at least one milli of risk in log-equivalent
    # penalties. A reversal of the first two fine tasks attains that amount.
    outside_factor=decay(F(1,500000))
    assert min(info["trigger"][134:])>F(B,500000)
    # These exponentials are the only ones evaluated directly for the sweep.
    slopes={i:decay(rate*i/5) for i in (4,6)}
    grid=[(0,decay(F(C,B)))]
    for m in range(1,53600):
        u=5*m-m%2
        prev,old=grid[-1]
        grid.append((u,times(old,slopes[u-prev])))
    high_cost,high_gain,high_risk=info["high"]
    assert high_gain==49900000 and high_risk==499000
    high=raw(5*99800,decay(F(high_cost,B)+F(high_risk,500000)),0)
    seen=set()
    samples={}
    least10=None
    margins=[]
    outside_margins=[]
    records=[]
    lowbeats=[]
    high_ties=[]
    outside_runner=[]
    summary=sha256()
    for j in range(100001):
        k=max(0,53138-j)
        w=raw(*grid[k],j)
        if k:
            assert 5*j+grid[k-1][0]<5*center<5*j+grid[k][0]
            assert j+F(grid[k][0],5)<=center+F(1,2)
            seen.add(k)
        else:
            assert j>=center
        # The continuous maximum lies between the candidate and its predecessor.
        # Every other grid value is no larger than one of the adjacent competitors.
        candidates=[raw(*grid[k+1],j),high]
        if k:
            candidates.append(raw(*grid[k-1],j))
        # The runner among the standard family and high endpoint is unique.
        if k:
            assert candidates[-1][0]>max(z[1] for z in candidates[:-1])
        else:
            assert candidates[0][0]>candidates[1][1]
        runner=(max(z[0] for z in candidates),max(z[1] for z in candidates))
        gaps=minus(w,runner)
        assert gaps[0]>STEP
        substitute=times(w,outside_factor)
        others=minus(w,substitute)
        assert others[0]>STEP
        if substitute[0]>runner[1]:
            outside_runner.append(j)
        else:
            assert substitute[1]<runner[0]
        low=raw(*grid[0],j)
        support=minus(low,high)
        if support[0]>0:
            lowbeats.append(j)
        else:
            assert support[1]<0
        if nearest10(low)==nearest10(high):
            high_ties.append(j)
        diff=minus(w,(max(low[0],high[0]),max(low[1],high[1])))
        rounded=nearest10(w)-max(nearest10(low),nearest10(high))
        records.append((diff,j,rounded))
        digits=nearest10(w)-nearest10(runner)
        assert digits>0
        margins.append((gaps[0],j,gaps))
        outside_margins.append((others[0],j,others))
        if least10 is None or digits<least10:
            least10=digits
        summary.update(f"{j},{k},{nearest10(w)},{nearest10(low)},{nearest10(high)},{digits}\n".encode())
        if j in {0,1,18009,18010,18011,53136,53137,53138,100000}:
            samples[j]=dict(m=k,gap=list(map(fmt,gaps)),support_diff=list(map(fmt,support)),
                            score=list(map(fmt,w)),D=list(map(fmt,diff)),score10=nearest10(w),D10=rounded)
    assert lowbeats==list(range(18010,100001))
    assert outside_runner==list(range(min(outside_runner),100001))
    assert seen==set(range(1,53139))
    top=max(records,key=lambda z:z[0][0])
    runner=max((z for z in records if z[1]!=top[1]),key=lambda z:z[0][1])
    assert top[0][0]>8*DEN and top[0][0]>runner[0][1] and top[1]==18010
    best_digit=max(k for _,_,k in records)
    assert [j for _,j,k in records if k==best_digit]==[18010]
    least=min(margins)
    nonstandard=min(outside_margins)
    next_min=min(v[0] for v in margins if v[1]!=least[1])
    next_outside=min(v[0] for v in outside_margins if v[1]!=nonstandard[1])
    assert least[1]==1 and least[2][1]<next_min
    assert nonstandard[1]==0 and nonstandard[2][1]<next_outside
    assert nonstandard[0]>max(least[2][1],STEP*least10)
    return dict(precision=PLACES,rate=str(rate),center=str(center),
                M=len(seen),D=list(map(fmt,top[0])),D10=top[2],winner_tick=top[1],
                runner_tick=runner[1],runner_upper=fmt(runner[0][1]),
                support_rounding_ties=high_ties,strict_margin_grid=list(map(fmt,least[2])),
                strict_margin_tick=least[1],other_ticks_lower=fmt(next_min),
                outside_margin=list(map(fmt,nonstandard[2])),other_outside_lower=fmt(next_outside),
                outside_first_runner=min(outside_runner),
                outside_tick=nonstandard[1],
                strict_min_ticks10=least10,sweep_sha256=summary.hexdigest(),samples=samples)


if __name__=="__main__":
    assert __debug__
    info=json.loads((HERE/"geometry.json").read_bytes())["words"]
    result=compare(info)
    print({k:v for k,v in result.items() if k!="samples"})
    (HERE/"scores.json").write_bytes((json.dumps(result,indent=2)+"\n").encode())
