"""Exact sample-space sizes for predeclared prefix sufficient conditions."""
from collections import Counter
from itertools import product
from math import comb, factorial


def ring_table(h):
    # Counts record numbers of positive leaves and half seam counts when
    # all inner points are still at 0 or already at 1.
    patterns = Counter()
    for bits in product((0,1), repeat=3):
        def half(b):
            row = (b,)+bits+(b,)
            return sum(a!=c for a,c in zip(row,row[1:]))//2
        patterns[sum(bits),half(0),half(1)] += 1
    counts = Counter({(0,0,0):1})
    for _ in range(3**(h-1)):
        nxt = Counter()
        for (s,u,v),num in counts.items():
            for (a,b,c),mult in patterns.items():
                nxt[s+a,u+b,v+c] += mult*num
        counts = nxt
    combined = Counter()
    for (s,u,v),num in counts.items():
        combined[s,max(u,v)] += num
    assert sum(combined.values()) == 2**(3**h)
    return combined


def thirds(total):
    # P all-good signs, M largest class of two-good signs, ties among them.
    fac = [factorial(i) for i in range(total+1)]
    result = []
    for u in range(total+1):
        row = Counter()
        for i in range(u//3+1):
            for j in range(i,(u-i)//2+1):
                for k in range(j,u-i-j+1):
                    p = u-i-j-k
                    mult = 1 if i==k else 3 if i==j or j==k else 6
                    row[p,k,1+(j==k)+(i==k)] += mult * fac[u]//(fac[p]*fac[i]*fac[j]*fac[k])
        assert sum(row.values()) == 4**u
        result.append(row)
    return result


def two_categories(total, colors, need):
    return sum(comb(total,p)*comb(total-p,q)*(colors-2)**(total-p-q)
               for p in range(need,total+1) for q in range(need,total-p+1))


def report(h):
    n = 3**h
    outer = ring_table(h)
    inners = thirds(n)
    aligned = sum(num for (u,b),num in outer.items() if b+h-1 <= max(u,n-u))
    print(f"h={h} leaves={n} slots={3*n-1} aligned half-price certified "
          f"{aligned} / {2**n} = {aligned/2**n:.12g}, omitted={2**n-aligned}")
    print(f"independent sample-space size {8**n}")
    for d in (20,50,100,150,200,250,333,500):
        prefix = []
        for u, row in enumerate(inners):
            pfx = [0]*(u+1)
            for (p,k,c),num in row.items():
                if k==0 or ((1000-2*d)*(p+1)>=2000 and
                            (1000-2*d)*(u-c+1)>=2000*k):
                    pfx[k] += num
            for j in range(1,u+1):
                pfx[j] += pfx[j-1]
            prefix.append(pfx)
        def middle(u,b):
            k = (1000*u-2*d*(b+h-1))//2000
            return prefix[u][k] if k>=0 else 0
        base = sum(comb(n,u)*middle(u,max(u,n-u))*middle(n-u,max(u,n-u))
                   for u in range(n+1))
        refined = sum(num*middle(u,b)*middle(n-u,b) for (u,b),num in outer.items())
        assert 0 <= base <= refined <= 8**n
        old = two_categories(n,8,3+(d*(n+4*(h-1)+1)+999)//1000)
        print(f"loss={d}/1000 old={old/8**n:.9g} coarse={base/8**n:.9g} "
              f"refined={refined/8**n:.9g} numerator={refined}")
    groups = n//3
    seeds = two_categories(groups,512,4)
    print(f"independent four triple seeds on each side only {seeds/512**groups:.10g}")


if __name__=="__main__":
    for h in (1,2,3,4):
        report(h)
