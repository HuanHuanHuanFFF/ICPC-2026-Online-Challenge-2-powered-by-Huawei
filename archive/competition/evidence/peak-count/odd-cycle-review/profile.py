"""Native c=.999 special construction and the mixed asymptotically sharp family."""
from collections import Counter
from fractions import Fraction as F
from math import comb, pi, sqrt


def multiply(table,atom):
    out=Counter()
    for j,n in table.items():
        for w,t in atom.items(): out[j+w]+=n*t
    return out


def score_cmp(j,h):
    # exp(h/500) * X(j) - X(j+h) in thousandths.
    x=F(h,500)
    term=lo=F(1)
    for v in range(1,9):
        term*=x/v
        lo+=term
    hi=lo+term*x/9/(1-x/10)
    q=500000+999*j
    a,b=q*lo-(q+999*h),q*hi-(q+999*h)
    assert a*b>0
    return (1 if a>0 else -1), min(abs(a),abs(b))*F(100,1000*8*50300)


def special_table():
    atom={-1:3,0:4,3:1}
    table={0:1}
    low=F(1)
    for j in range(-83,249):
        for h in (1,3):
            if j+h>249: continue
            sign,gap=score_cmp(j,h)
            assert (sign==1)==(j>=-1)
            low=min(low,gap)
    assert low>F(1,10**10)
    print(f"c=.999 gap > {float(low):.11g}")
    for g in range(1,84):
        table=multiply(table,atom)
        if g<3: continue
        l=(g+3)//4
        bonus=comb(g,l)*3**(g-l) if g%4 in (0,3) else 0
        count=table[-1]+bonus
        assert sum(table.values())==8**g
        # Enumerate every triple of class counts and all its possible moves.
        check=0
        for positives in range(g+1):
            for negatives in range(g-positives+1):
                rest=g-positives-negatives
                w=3*positives-negatives
                if negatives and w<-1: continue
                if positives and w>=2: continue
                if rest and (w>=0 or w<-3): continue
                check+=comb(g,positives)*comb(g-positives,negatives)*3**negatives*4**rest
        assert check==count
        if g in (3,4,5,6,10,20,40,80,83):
            print(f"special g={g} central={table[-1]} additional={bonus} "
                  f"density*sqrt(pi*g)={count/8**g*sqrt(pi*g):.10f}")


def mixed_table(g):
    for s in sorted(set((0,g//4,g//2,3*g//4,g))):
        rows={0:1}
        for i in range(g):
            rows=multiply(rows,{-1:3,0:4,3:1} if i<s else {-1:2,0:4,1:2})
        assert sum(rows.values())==8**g
        # W=1 can have no one-step improvement when every regular group
        # is at its minimum and the specials contain only H and L.
        l=(g+1)//4
        more=2**(g-s)*comb(s,l)*3**(s-l) if (g+1)%4==0 and l<=s else 0
        if not s: assert rows[0]==2**g*comb(2*g,g)
        print(f"mixed g={g} special={s} center={rows[0]} extra={more} "
              f"scaled density={(rows[0]+more)*sqrt(pi*g)/8**g:.10f} "
              f"limit={1/sqrt(1+2*s/g):.10f}")


if __name__=="__main__":
    special_table()
    for g in [4,20,83]:
        mixed_table(g)
