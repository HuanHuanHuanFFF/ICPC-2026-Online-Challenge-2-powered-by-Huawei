"""Direct word and transition checks for the two-chain price construction."""
from itertools import combinations,product
from math import exp,isqrt
from fractions import Fraction
from pathlib import Path
import json

U,V = 50000,10000


def cost(w,out,price):
    tokens,c = 1,0
    for x in w:
        c += tokens*price[x]+out[x]
        tokens += out[x]
    return c


def make(m):
    start = tuple(range(4*m))
    X,Y,U0,V0 = [start[i*m:(i+1)*m] for i in range(4)]
    end = U0+V0+X+Y
    high = set(X+U0)
    out = [U if x in high else 0 for x in start]
    price = [1 if x in high else V for x in start]
    c = cost(start,out,price)
    budget = cost(X+U0+Y+V0,out,price)
    assert cost(end,out,price)==c
    assert c==2*m*(1+V)+2*m*U+m*(2*m-1)*U+3*m*m*U*V
    assert budget==c+m*m*U*V<=10**15
    assert 100*exp(-c/budget)-100*exp(-1)>10
    def read(w):
        assert sorted(w)==list(start)
        positions = [0]*(4*m)
        for j,x in enumerate(w):
            positions[x] = j
            assert min(x,end.index(x))<=j<=max(x,end.index(x))
        for chain in [X+Y,U0+V0]:
            assert all(positions[i]<positions[j] for i,j in zip(chain,chain[1:]))
        a = sum(positions[y]<positions[u] for y in Y for u in U0)
        b = sum(positions[v]<positions[x] for v in V0 for x in X)
        assert not a*b
        assert cost(w,out,price)==c+(m*m-a-b)*U*V<=budget
        central = w[2*m-1:2*m+1]
        if a:
            assert set(central)<=set(Y+U0)
        if b:
            assert set(central)<=set(X+V0)
        return a,b,tuple(positions)
    return (X,Y,U0,V0),read,dict(m=m,endpoint_cost=c,budget=budget,
                                endpoint_points=f'{100*exp(-c/budget):.10f}',
                                bottom_points=f'{100*exp(-1):.10f}')


def bounds(t,m):
    p = min(r*((t+r-1)//r) for r in range(1,m+1) if r*m>=t)
    return 2*(isqrt(4*t-1)+1),2*(t+p)


def small(m):
    (_,_,_,_),read,table = make(m)
    n = 4*m
    side = [[],[]]
    neither = 0
    for cells in combinations(range(n),2*m):
        left,right = iter(range(2*m)),iter(range(2*m,4*m))
        w = tuple(next(left if i in cells else right) for i in range(n))
        a,b,pos = read(w)
        mask = sum(1<<i for i,(x,y) in enumerate(combinations(range(n),2)) if pos[x]>pos[y])
        if a or b:
            side[int(b>0)].append((a+b,w,mask))
        else:
            neither += 1
    lo = [[n+1,n*n] for _ in range(m*m)]
    for a,x,s in side[0]:
        for b,y,t in side[1]:
            changed = sum(i!=j for i,j in zip(x,y))
            inv = (s^t).bit_count()
            j = min(a,b)-1
            lo[j][0] = min(lo[j][0],changed)
            lo[j][1] = min(lo[j][1],inv)
    for j in range(m*m-2,-1,-1):
        lo[j] = list(map(min,lo[j],lo[j+1]))
    for t,row in enumerate(lo,1):
        assert tuple(row)==bounds(t,m),(m,t,row,bounds(t,m))
    return dict(**table,phases=[len(side[0]),neither,len(side[1])],t_to_min_step=lo)


def interleave(A,B,t):
    q,r = divmod(t,len(B))
    cut = len(B)-r
    return A[:q]+B[:cut]+A[q:q+1]+B[cut:]+A[q+1:]


def large():
    m = 125
    (X,Y,U0,V0),read,table = make(m)
    verify = []
    for t in [1,2,3,5,37,126,7777,m*m-1,m*m]:
        shapes = [(i,(t+i-1)//i) for i in range(1,m+1) if i*m>=t]
        record = dict(t=t)
        for tag,(r,s) in [('support',min(shapes,key=lambda p:p[0]+p[1])),
                          ('order',min(shapes,key=lambda p:p[0]*p[1]))]:
            head = X[:-r]+U0[:-s]
            tail = Y[r:]+V0[s:]
            x = head+X[-r:]+interleave(Y[:r],U0[-s:],t)+V0[:s]+tail
            y = head+U0[-s:]+interleave(V0[:s],X[-r:],t)+Y[:r]+tail
            a,b,xpos = read(x)
            c,d,ypos = read(y)
            assert (a,b,c,d)==(t,0,0,t)
            change = sum(i!=j for i,j in zip(x,y))
            inv = sum((xpos[i]<xpos[j])!=(ypos[i]<ypos[j]) for i,j in combinations(range(4*m),2))
            assert (change,inv)==(2*(r+s),2*(t+r*s))
            assert (change if tag=='support' else inv)==bounds(t,m)[int(tag=='order')]
            record[tag] = dict(r=r,s=s,changed=change,pairs=inv)
        verify.append(record)
    return dict(**table,witnesses=verify)


def general_ratio():
    checked = selected = 0
    for n in range(2,6):
        for r in range(1,n):
            start = tuple(range(n))
            end = start[r:]+start[:r]
            shuffles = []
            for cells in combinations(range(n),r):
                a,b=iter(start[:r]),iter(start[r:])
                shuffles.append(tuple(next(a if i in cells else b) for i in start))
            def stages(A,B):
                return {B[:k]+A[:i]+B[k:k+1]+A[i:]+B[k+1:]
                        for k in range(len(B)) for i in range(len(A)+1)}
            forward = stages(start[:r],start[r:])
            reverse = stages(start[r:],start[:r])
            for data in product(((0,1),(U,1),(0,V),(U,V)),repeat=n):
                out,price = zip(*data)
                endpoints = [cost(z,out,price) for z in (start,end)]
                top = max(endpoints)
                path = forward if sum(out[:r])*sum(price[:r])<=sum(out[r:])*sum(price[r:]) else reverse
                for w in shuffles:
                    charge = cost(w,out,price)
                    assert charge<=sum(endpoints)-sum(price)-sum(out)
                    if w in path:
                        assert 7621154*charge<=15021154*top
                        selected += 1
                    checked += 1
    naive = [cost(w,[U,0,0,U,U],[1,V,V,V,1]) for w in
             [(0,1,2,3,4),(0,2,3,4,1),(2,3,4,0,1)]]
    assert 2*naive[1]>3*max(naive[0],naive[-1])
    pivot = [cost(w,[U,745,0],[V,1,148]) for w in [(0,1,2),(1,0,2),(1,2,0)]]
    assert pivot==[7621154,15021154,7621154]
    worst = max(pivot[0],pivot[-1])
    rho = Fraction(2*worst-pivot[1],pivot[1]-worst)
    residual = 2*U+V+Fraction(U,V)+1 - U*V*(rho-Fraction(2,V)-Fraction(1,U))**2/4
    assert residual==Fraction(-59049,109520) and residual+1-3*rho>0
    assert Fraction(2,66)>rho and U*68**2>V**2
    assert min((Fraction(5*p*p+11*p+110006,50000*p),p) for p in range(1,10001))==(rho,148)
    assert 5*147*148<110006<5*148*149
    return dict(all_shuffles=checked,selected_path=selected,naive_counterexample=naive,
                pivot_costs=pivot,rho=str(rho),lower_bound=str(residual),
                pivot_drop=f'{100*(exp(-worst/pivot[1])-exp(-1)):.10f}',
                coarse_bound=f'{100*(exp(-0.5)-exp(-1)):.10f}')


if __name__=='__main__':
    data = dict(small=[small(m) for m in range(1,4)],large=large(),ratio=general_ratio())
    print(json.dumps(data,indent=2))
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
