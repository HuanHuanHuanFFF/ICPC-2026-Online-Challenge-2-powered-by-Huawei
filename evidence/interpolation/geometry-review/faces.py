"""Read the six-task input independently. Check the geometric packing bounds."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
from itertools import combinations_with_replacement, permutations, product
from pathlib import Path


def six():
    words = iter(Path(__file__).with_name("six.in").read_text(encoding="ascii").split())
    n, L0, B = (int(next(words)) for _ in range(3))
    tasks = [(D(next(words)),int(next(words)),int(next(words)),int(next(words))) for _ in range(n)]
    S, R = [[[D(next(words)) for j in range(n)] for i in range(n)] for _ in range(2)]
    assert all(0 <= a <= 100 for row in S for a in row)
    assert all(0 <= a <= 1 for row in R for a in row)
    assert all(S[i][i]==R[i][i]==0 for i in range(n))
    assert int(next(words))==0
    windows = [(int(next(words)),int(next(words))) for i in range(n)]
    assert next(words,None) is None
    Q = sum(x[0] for x in tasks)
    scores = {}
    for path in permutations(range(n)):
        if not all(windows[i][0] <= k <= windows[i][1] for k,i in enumerate(path,1)):
            continue
        fee,tokens=0,L0
        for i in path:
            _,o,p,q=tasks[i]
            fee+=p*tokens+o*q
            tokens+=o
        gain=Q+sum(S[i][j] for i,j in zip(path,path[1:]))
        risk=sum(R[i][j] for i,j in zip(path,path[1:]))
        bits=tuple(x%2 for x in path[::2])
        a,b,c=bits
        assert fee==B+a-b and gain==500+D(b-c)/4 and risk==D(".75")+D(2*b-a-c)/4
        value=D(100)*gain/(Q+100*(n-1))*(-D(fee)/B-D(".002")*risk).exp() if fee<=B else D(0)
        print(bits,f"bill={fee} X={gain} R={risk} score={value:.17f}")
        scores[bits]=value
    assert len(scores)==8 and sum(x>0 for x in scores.values())==6
    assert scores[0,0,0]==scores[1,1,1]==max(scores.values())
    assert sum(x==max(scores.values()) for x in scores.values())==2


def pack():
    # A component entering the centroid has 'size' labels and 1 or 2 incident edges.
    possible = [(size,c) for size in range(1,8) for c in (1,2)]
    checked=tight=0
    for k in range(2,8):
        for group in combinations_with_replacement(possible,k):
            n=1+sum(p[0] for p in group)
            if 2*max(p[0] for p in group)>n:
                continue
            capacity=(n-1)//2
            items=sorted(group,key=lambda p:F(p[1],p[0]),reverse=True)
            cross=sum(p[1] for p in group)
            bound=(cross+1)//2+1
            for size,c in items:
                if size>capacity: break
                capacity-=size
                cross-=c
            assert cross<=bound
            checked+=1
            tight+=int(cross==bound)
    print(f"centroid-vertex tests={checked} equality in degree bound={tight}")
    checked=0
    for k in range(2,8):
        for weights in product(range(1,5),repeat=k):
            n=sum(weights)
            if 2*max(weights)>n: continue
            a=list(weights)
            while len(a)>3:
                i=next(j for j in range(len(a)) if 2*(a[j-1]+a[j])<=n)
                a[i-1]+=a[i]
                a.pop(i)
            assert 2*max(a)<=n
            checked+=1
    print(f"centroid-cycle tests={checked}")


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=44
        six()
    pack()
