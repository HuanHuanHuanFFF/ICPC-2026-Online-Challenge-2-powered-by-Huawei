"""Seven inequalities counted in integer arithmetic for the declared ternary family."""
from collections import Counter
from itertools import product
from math import comb
from counts import ring_table


def limits(u,b,d):
    for s in range(u+1):
        h = (500*s-d*min(s,b+u-s))//1000
        yield s,h,s//2


def report(height):
    n=3**height
    binom=[[comb(k,j) for j in range(k+1)] for k in range(n+1)]
    sums=[[sum(row[:j+1]) for j in range(len(row))] for row in binom]
    def one(u,b,d):
        # For the two quality/risk dimensions, a is the larger deficient count.
        # The six symmetric proper subsets reduce to four bounds.
        bounds=list(limits(u,b,d))
        H=min(u-s+h for s,h,k in bounds)
        K=u//2
        HH=min(u-s+2*h for s,h,k in bounds)
        HK=min(u-s+h+k for s,h,k in bounds)
        HHK=min(u-s+2*h+k for s,h,k in bounds)
        center=(500*u-d*(b+height-1))//1000
        outer=full=0
        for a in range(1+min(H,HK,HH,HHK)):
            subtotal=0
            for e in range(1+min(a,HH-a,HHK-a)):
                last=min(K,HK-a,HHK-a-e)
                subtotal+=(1 if a==e else 2)*binom[u-a][e]*sums[u-a-e][last]
            subtotal*=binom[u][a]
            outer+=subtotal
            if a<=center: full+=subtotal
        return outer,full
    weights=ring_table(height)
    if n<=9:
        # No grouping by ring type in this reference.
        plain=Counter()
        for bits in product((0,1),repeat=n):
            def half(v):
                exposure=0
                for i in range(0,n,3):
                    a,b,c=bits[i:i+3]
                    exposure+=(a!=v)+(a!=b)+(b!=c)+(c!=v)
                return exposure//2
            plain[sum(bits),max(half(0),half(1))]+=1
        assert weights==plain
    print(f"height={height} n={3*n-1} denominator={8**n}")
    for d in (20,50,100,150,200,250,333,500):
        lookup={(u,b):one(u,b,d) for u,b in weights}
        if n<=9:
            for (u,b),counts in lookup.items():
                exact=good=0
                lim=list(limits(u,b,d))
                for a in range(u+1):
                    for c in range(u-a+1):
                        for e in range(u-a-c+1):
                            p=u-a-c-e
                            if not all(p+min(a,h)+min(c,h)+min(e,k)>=s for s,h,k in lim):
                                continue
                            ways=comb(u,a)*comb(u-a,c)*comb(u-a-c,e)
                            exact+=ways
                            if 1000*(u-2*max(a,c))>=2*d*(b+height-1): good+=ways
                assert (exact,good)==counts
        num=0
        for (u,b),w in weights.items():
            p,q=lookup[u,b]
            r,s=lookup[n-u,b]
            num+=w*(p*r-(p-q)*(r-s))
        assert 0<=num<=8**n
        print(f"loss={d}/1000 certified={num/8**n:.12g} numerator={num}")


if __name__=="__main__":
    for height in (1,2,3,4):
        report(height)
