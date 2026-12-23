"""Check the two-priority and one-outlier claims on synthetic additive data."""
from decimal import Decimal as D, localcontext
from fractions import Fraction
from random import Random
from tiny import Cube, formula


def test(k, rng):
    cube=Cube(k)
    counts=[0]*5
    for t in range(400):
        m=rng.randrange((k+1)//2,k)
        n=k-m
        # A half of the rows use two signed increments with heterogeneous
        # penalty terms. The rest order both extreme marginal prices.
        if t%2:
            g=[rng.randrange(-4,5) for _ in range(k)]
        else:
            g=[rng.randrange(1,5)]*m+[-rng.randrange(1,6)]*n
        X=40
        lo=Fraction(1,X+sum(max(0,a) for a in g))
        hi=Fraction(1,X+sum(min(0,a) for a in g))
        p=[]
        for i,a in enumerate(g):
            if t%2 and i not in (0,m):
                dx=a-g[i-1]
                p.append(p[-1]+max(dx*lo,dx*hi)+Fraction(rng.randrange(4),2000))
            else:
                p.append(Fraction(a,X)+Fraction(rng.randrange(-8,9),2000))
        priorities=[]
        for indices in (range(m),range(m,k)):
            order=sorted(indices,key=lambda i:(p[i]-lo*g[i],p[i]-hi*g[i]))
            assert all(p[i]-hi*g[i]<=p[j]-hi*g[j] for i,j in zip(order,order[1:]))
            priorities.append(order)
        # Avoid numerical boundary ambiguity by comparing deterministic
        # evaluations on identical integer/linear data.
        costs={}
        for w in range(1<<k):
            q=X+sum(a for i,a in enumerate(g) if w>>i&1)
            pen=sum((u for i,u in enumerate(p) if w>>i&1),Fraction())
            costs[w]=D(q)*(-D(pen.numerator)/D(pen.denominator)).exp()
        threshold=min(costs[0],costs[(1<<k)-1])
        F=sum(1<<w for w in costs if costs[w]>=threshold)
        found=set()
        for w in costs:
            x=(w&((1<<m)-1)).bit_count()
            y=(w>>m).bit_count()
            prefix=sum(1<<i for i in priorities[0][:x]+priorities[1][:y])
            assert costs[prefix]>=costs[w]
            if (F>>w)&1:
                found.add((x,y))
        slices=[]
        for y in range(n+1):
            layer=sorted(x for x,b in found if b==y)
            if layer:
                assert layer==list(range(layer[0],layer[-1]+1))
                if slices:
                    assert slices[-1][1]<=layer[0] and slices[-1][2]<=layer[-1]
                slices.append((y,layer[0],layer[-1]))
        predicted_d,r=formula(m,n,slices)
        views=cube.closures(F)
        d=max(l for l,x in enumerate(views) if x==cube.all)
        assert predicted_d>=d
        assert r==cube.radius(F)
        assert r<=max(1,k-2*d+2)
        if r>1:
            assert cube.radius(views[k-r-d+3])==r
        counts[0]+=1
        counts[1]+=r>1
        counts[2]+=predicted_d>d
        counts[3]+=len(set(g))>=3
        counts[4]+=len(set(g))>=3 and r>1
    return counts


if __name__=="__main__":
    rng=Random(32761)
    with localcontext() as ctx:
        ctx.prec=42
        for k in range(3,9):
            print("k",k,"rows, r>1, d_lost, 3+ gains, both 3+ and r>1",test(k,rng))
