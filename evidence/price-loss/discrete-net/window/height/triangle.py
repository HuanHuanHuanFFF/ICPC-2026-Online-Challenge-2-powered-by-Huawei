"""Price cones of the one prescribed 500-task graph, exact integer arithmetic."""
from fractions import Fraction as F
from math import gcd
from hashlib import sha256
from itertools import product

N=55994284
B=3408073460267
D=3408063341503
E=1171076130087
A=16631545
W=48401088
m=171466
P=A*D-E*W
Q=m*D-E*499000
T=F(P,Q)

# The two coordinate changes are constants of this particular instance.
ZERO=((-72624799,84017978,83850191),
      (-1413653,1635423,1632157),
      (-48957582,56637913,56524805))
POS=((162058045,-187481266,-187106859),
     (-247196226,285975691,285404587),
     (-611733874,707701004,706287699))
STEPS=((0,0,(47401,33593,7395)),(1,177,(839502,553311,172696)),
       (178,211,(1059163,697247,218726)),(212,216,(1676251,1102902,346735)))


def marks(k):
    assert 0<=k<=216
    if k==0:
        return 0,0
    if k<=166:
        return 2400,55200
    return 2000*k,47200*k-200000


def sides(k,price):
    x,y,z=price
    alpha,g=marks(k)
    left=500000*(B*A*x-N*E*y)-N*B*m*z
    right=500000*(N*(D-E)*y-B*(W-A)*x)+N*B*(499000-m)*z
    return left,right,left+B*(alpha*N*z-500000*g*x)


def corners(k):
    alpha,g=marks(k)
    tau=F(g,alpha) if alpha else F()
    if alpha:
        q=alpha*(D-E)-Q
        assert q>0
        low=tau-(P-Q*tau)/q
        assert 0<low<tau<T
    else:
        low=tau
    def h(t):
        return F(1),F(B,N*(D-E))*((W-A)-(499000-m)*t),F(500000,N)*t
    def l(t):
        return F(1),F(B,N*E)*(A-m*t),F(500000,N)*t
    assert h(T)==l(T)
    vs=(h(low),l(tau),h(T))
    assert all(0<y<1 and 0<=z<1 for x,y,z in vs)
    assert all(min(sides(k,u))==0 for u in vs)
    return vs


def dot(row,v):
    return sum(a*b for a,b in zip(row,v,strict=True))


def transform(matrix,v):
    return tuple(dot(u,v) for u in matrix)


def cross(u,v):
    return tuple(u[i-2]*v[i-1]-u[i-1]*v[i-2] for i in range(3))


def inverse(matrix):
    a,b,c=matrix
    det=dot(a,cross(b,c))
    assert abs(det)==1
    out=tuple(tuple(det*x for x in row) for row in zip(cross(b,c),cross(c,a),cross(a,b)))
    for e in [(1,0,0),(0,1,0),(0,0,1)]:
        assert transform(out,transform(matrix,e))==e
    return out


def box(k,cap):
    matrix=POS if k else ZERO
    inv=inverse(matrix)
    vertices=corners(k)
    axes=[]
    for u in matrix:
        h=[dot(u,v) for v in vertices]
        # Positive scale x is at most cap. A strict sign excludes zero.
        lower=1 if min(h)>0 else -(-cap*min(h)//1)
        upper=-1 if max(h)<0 else cap*max(h)//1
        axes.append(range(lower,upper+1))
    out=[]
    for v in product(*axes):
        price=transform(inv,v)
        assert transform(matrix,price)==v
        ok=min(price)>0 and price[0]<=cap and min(sides(k,price))>=0
        out.append((v,price,ok))
    return [(r.start,r.stop-1) for r in axes],out


def minima():
    assert (P,Q)==(17177479,740398)
    assert 500000*T<N and B*A<N*E
    assert (W-A)>(499000-m)*T
    for k in range(1,217):
        a,g=marks(k)
        b,h=marks(k-1)
        assert a>=b and g*b>=h*a
    out=[]
    for k,last,best in STEPS:
        axes,items=box(k,best[0])
        assert [v for u,v,ok in items if ok]==[best]
        assert gcd(*best)==1 and min(sides(last,best))>0
        if last<216:
            assert min(sides(last+1,best))<0
        out.append(dict(k=k,last=last,x=best[0],t=str(F(N*best[2],500000*best[0])),
                        box=axes,all_integer_points=items,
                        scaling=500000*B*best[0],at_last=sides(last,best)))
    assert sum(len(z['all_integer_points']) for z in out)==21
    top=(5182256985629,3408073460267,1073592437500)
    assert gcd(*top)==1
    assert all(corners(k)[-1]==tuple(F(j,top[0]) for j in top) for k in range(217))
    return dict(apex=top,zero_inverse=inverse(ZERO),positive_inverse=inverse(POS),minima=out)


def cutoff(price):
    x,y,z=price
    L,R,K=sides(1,price)
    assert min(L,R,K)>0
    top=L+200000*500000*B*x
    step=B*(47200*500000*x-2000*N*z)
    assert step>0
    limit=min(216,top//step)
    assert limit>=166 and min(sides(limit,price))>0
    if limit<216:
        assert min(sides(limit+1,price))<0
    return limit


def separate():
    cap=7372246
    axes,all_points=box(1,cap)
    assert len(all_points)==3744
    rows=sorted((price,u,cutoff(price)) for u,price,ok in all_points if ok)
    assert len(rows)==415
    first={0:STEPS[0][2]}
    digest=sha256()
    for price,u,cut in rows:
        first.setdefault(cut,price)
        assert price==first[cut] or price[0]>first[cut][0]
        digest.update((' '.join(map(str,(*price,*u,cut)))+'\n').encode())
    assert sorted(first)==[0,*range(166,217)]
    assert max((price[0],cut) for cut,price in first.items())==(cap,201)
    assert sum(v[0] for v in first.values())==185025974
    for k in range(217):
        price=min(v for cut,v in first.items() if cut>=k)
        assert price==next(v for lo,hi,v in STEPS if lo<=k<=hi)
    lines=['last_k,x,y,z,t_numerator,t_denominator']
    for cut,price in sorted(first.items()):
        t=F(N*price[2],500000*price[0])
        assert gcd(*price)==1
        lines.append(','.join(map(str,(cut,*price,t.numerator,t.denominator))))
    data=('\n'.join(lines)+'\n').encode()
    return data,first,dict(box=axes,total=len(all_points),admissible=len(rows),
                           stream_sha256=digest.hexdigest(),cuts_sha256=sha256(data).hexdigest(),
                           all_sum=sum(v[0] for v in first.values()),
                           restricted_sum=sum(v[0] for k,v in first.items() if k!=216))
