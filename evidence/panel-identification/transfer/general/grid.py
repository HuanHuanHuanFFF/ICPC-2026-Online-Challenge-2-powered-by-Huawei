"""Integer certificates on the fixed 379 x 1024 physical row classes."""
import hashlib
from collections import Counter
from dataclasses import replace
from fractions import Fraction as F

from physical import ALPHA, BASE, BUDGET

N=500_000
X=F(N*BUDGET,BUDGET+N*ALPHA)
THETA=N-X


def parameters():
    # For d=r-5s in [-11,6], approximate 2 X^2 times the loss in log points.
    assert 499997<X<N and abs(THETA-F(13,5))<F(1,10**12)
    assert max(abs(THETA-11),abs(THETA+6))<9
    error = (20*abs(THETA-F(13,5))
             +7840*abs(2*X*X/BUDGET-F(13,4000))
             +F(2*9**3,3)/(X-9))
    assert error < F(1,500)
    assert THETA>2 and THETA<3 and 81/(1+9/X)>80
    assert (F(150,100)-2*error)>F(149,100)
    assert 24/(2*X*X) < F(1000,N)
    assert F(BASE,BUDGET)+499000/X+24/(2*X*X) < 1
    # e < 11/4. Sum through 4!, then majorize the rest by a geometric series.
    assert 1+1+F(1,2)+F(1,6)+F(1,24)+F(1,120)*F(6,5)<F(11,4)
    assert F(400,11)>36
    raw = F(36*149,200*N*N+149)
    assert raw>F(107,10**12)
    return dict(X=str(X),theta=str(THETA),loss_error=str(error),raw_gap_lower=str(raw))


def rows():
    """Only triples c,m,z allowed by the fixed contact checks."""
    digits=[]
    for z in range(1024):
        fine = 2*(z&1)+5*(z>>1)
        extra = 200*((z&255).bit_count()+2*((z>>8)&1)+5*(z>>9))
        digits.append((fine,extra))
    for c in (0,1):
        for m in range(c,190):
            t=118448*c+2000*m-5*(m==189)-3*(not c and m>0)
            h=40*(0<m<189)+4800*(not c and m>0)
            for z,(a,f) in enumerate(digits):
                yield c,m,z,t+a,h+(3000-f if c else f)


def code(d,e):
    return 4*(5*d+13)**2+13*(e//40)


def sweep(g,literal):
    result=parameters()
    shape=Counter()
    extreme=[]
    table=hashlib.sha256()
    checked=0
    comparisons=0
    best=[(10**9,None)]*99801
    runner=[10**9]*99801
    for c,m,z,r,e in rows():
        assert 0<=r<=499000 and e%40==0 and 0<=e<=7840
        shape[c,m]+=1
        if not e:
            extreme.append((c,m,z,r))
        table.update(f"{c} {m} {z} {r} {e}\n".encode())
        if z in (0,1,255,256,511,512,1022,1023) or (m in (0,1,189) and z%17==0):
            direct=g.judge(literal(c,m,z))
            assert direct.legal and (direct.C,direct.G,direct.R)==(BASE+ALPHA*r+e,100*r,r)
            checked+=1
        # -11 <= r-5s <= 6. Every excluded row has normalized loss above 80.
        for s in range(max(0,(r-6+4)//5),min(99800,(r+11)//5)+1):
            key=code(r-5*s,e)
            if key<best[s][0]:
                runner[s]=best[s][0]
                best[s]=(key,(c,m,z,r,e))
            else:
                runner[s]=min(runner[s],key)
            comparisons+=1
    assert len(shape)==379 and set(shape.values())=={1024}
    assert extreme==[(0,0,0,0),(1,189,1023,499000)]
    assert all(t<10**9 for t in runner)
    max_code=max(key for key,_ in best)
    min_gap=min(b-a[0] for a,b in zip(best,runner))
    assert min_gap>=150 and max_code<=2370
    ticks=[row[3] for key,row in best]
    assert ticks[0]==0 and ticks[-1]<499000
    assert all(a<b for a,b in zip(ticks,ticks[1:]))
    assert code(-6,0)-code(-5,0)>150  # j=199, even a hypothetical r=498999 cannot win
    examples=[]
    winners=hashlib.sha256()
    for j in range(100001):
        s=100000-j
        c,m,z,r,e=(1,189,1023,499000,0) if j<200 else best[s][1]
        winners.update(f"{j} {c} {m} {z} {r} {e}\n".encode())
        if j in (0,199,200,201,58082,58265,99998,99999,100000) or (
                j>=200 and runner[s]-best[s][0]==min_gap and len(examples)<6):
            chart=replace(g,Q=500*j,quality=(0,)+(j,)*500)
            score=chart.judge(literal(c,m,z))
            a=chart.judge(literal(0,0,0))
            b=chart.judge(literal(1,189,1023))
            assert score.legal and (score.C,score.G,score.R)==(BASE+ALPHA*r+e,100*r,r)
            examples.append(dict(j=j,c=c,m=m,z=z,r=r,e=e,score=format(score.score,".18f"),
                                 endpoint_loss=format(score.score-max(a.score,b.score),".18f")))
    result.update(regular=len(shape)*1024,additional_checks=checked, comparisons=comparisons,
                  max_code=max_code, min_code_gap=min_gap, min_code_gap_count=sum(
                      b-a[0]==min_gap for a,b in zip(best,runner)),
                  distinct_winners=len(ticks)+1,examples=examples,rows_sha256=table.hexdigest(),
                  winners_sha256=winners.hexdigest())
    return result
