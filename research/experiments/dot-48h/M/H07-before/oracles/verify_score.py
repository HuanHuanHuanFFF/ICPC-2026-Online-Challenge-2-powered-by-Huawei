"""Generate difficult comparison inputs, then independently check score_probe."""
from decimal import Decimal,localcontext
from fractions import Fraction as F
from random import Random
import sys
from score_cert import Amount, cmp, raw_interval, floors, ceils


def cases():
    rng=Random(772041)
    for h,g in ((0,0),(1,0),(0,1),(1,1),(99900000,99900000),(99900000,1),(1,99900000)):
        for b in (1,2,10**15):
            yield b,Amount(h,1,0),Amount(g,b,499000)
            yield b,Amount(h,b,499000),Amount(g,1,0)
    # Equal raw score via exact compensation between different fees and risks.
    yield 1000000,Amount(50,900001,0),Amount(50,1,450000)
    for _ in range(1200):
        b=rng.choice((1,10**15,rng.randint(1,10**15)))
        def make():return Amount(rng.randint(0,99900000),rng.randint(1,b),rng.randint(0,499000))
        yield b,make(),make()
    # Decimal is used solely to generate difficult rational exponents.
    # Expected signs are certified separately via exp_interval.
    with localcontext() as c:
        c.prec=80
        pairs=[(2,1),(3,2),(7,1),(738,100),(99900000,99899999),(99900000,49950000)]
        pairs += [(rng.randint(2,7)*j+rng.randint(0,j//4),j)
                  for j in [rng.randint(1,10000000) for _ in range(72)]]
        for x,y in pairs:
            z=(Decimal(x)/Decimal(y)).ln()
            risk=499000 if z>=1 else 0
            frac=F(z-Decimal(risk)/500000).limit_denominator(10**15)
            if not (0<=frac<1):continue
            for e in (-1,0,1):
                a=frac.numerator+1+e;b=frac.denominator
                if 1<=a<=b:
                    yield b,Amount(x,a,risk),Amount(y,1,0)
                    yield b,Amount(y,1,0),Amount(x,a,risk)


def main():
    if len(sys.argv)==2 and sys.argv[1]=="emit":
        for b,x,y in cases():
            print(b,x.h,x.cost,x.risk,y.h,y.cost,y.risk)
    elif len(sys.argv)==2 and sys.argv[1]=="check":
        n=n1=n2=depth=0
        for line,(b,x,y) in zip(sys.stdin,cases(),strict=True):
            sign,s,t,d=map(int,line.split()); want=cmp(x,y,b)
            assert sign==want,(b,x,y,sign,want)
            n+=1;n1+=s;n2+=t;depth=max(depth,d)
        print(f"comparisons={n} series={n1} multiprecision={n2} max_depth={depth}")
        lo,hi=raw_interval(Amount(0,1,0),1,0)
        assert F(36)<lo<=hi<F(37)
        print("special n=1 Q=0 budget=cost", floors(lo),ceils(hi))
        print("PASS")
    else:
        raise SystemExit("use emit|check")


if __name__=="__main__":main()
