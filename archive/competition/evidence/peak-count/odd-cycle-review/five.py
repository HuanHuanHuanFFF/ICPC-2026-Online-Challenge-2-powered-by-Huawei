"""All twelve-peak shapes on a five-cycle. No input is optimized."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations
from directions import forbidden


def eligible():
    shifts={0}|{(1<<i)^(1<<((i+2)%5)) for i in range(5)}
    assert len({x^y for x,y in combinations(shifts,2)})==15
    total=set()
    for p in (0,1):
        side={i for i in range(32) if i.bit_count()%2==p}
        balls={w:{w^j for j in shifts} for w in side}
        candidate=set()
        for omit in combinations(side,4):
            if set.union(*(balls[w] for w in omit))==side:
                candidate.add(frozenset(side-set(omit)))
        predicted={frozenset(side-{v,v^a^b,v^a^c,v^b^c})
                   for a,b,c in combinations(shifts,3) for v in side}
        assert candidate==predicted
        print(f"parity={p} covering shapes={len(candidate)} "
              f"sign constraints={dict(Counter(forbidden(group) for group in candidate))}")
        total.update(group for group in candidate if forbidden(group)=="open")
    return total


def instantiate(k,rotate,preflip):
    def bit(x,i):
        return ((x^preflip)>>i)&1
    # Each entry is a physical contact i -> i+1 modulo 5.
    pairs=[(0,2),(0,),(0,1,3)][k]
    one=[(4,),(2,3,4),(1,)][k]
    pairs={(j+rotate)%5 for j in pairs}
    one={(j+rotate)%5 for j in one}
    target=(1,2,2)[k]
    # A fixed start and then 0 1 1 2 2 3 3 4 4 0.
    labels=[-1,0,1,1,2,2,3,3,4,4,0]
    slots=[[j for j,y in enumerate(labels) if y==i] for i in range(5)]
    windows=[(0,0)]+[tuple(slots[i]) for i in labels[1:]]
    s,r={},{}
    for w in range(32):
        route=list(range(11))
        for i,(a,b) in enumerate(slots):
            if w>>i&1: route[a],route[b]=route[b],route[a]
        for pos in range(10):
            x,y=labels[pos:pos+2]
            if x==-1 or x==y:
                q=500*int(y in one)*bit(w,y)
            else:
                assert y==(x+1)%5
                q=(500 if x in pairs else 1)*(bit(w,x)^bit(w,y))
            e=tuple(route[pos:pos+2])
            assert s.setdefault(e,q)==q and r.setdefault(e,2*q)==2*q
            assert 0<=r[e]<=1000 and e[0]!=e[1]
    Q=250000-500*target-(5-len(pairs))//2
    base=[min(100000,max(0,Q-100000*i)) for i in range(11)]
    scores={}
    values={}
    expected=set()
    for w in range(32):
        # Independently recover a route by assigning each window's first task.
        route=[0]*11
        for i,(a,b) in enumerate(slots):
            route[a],route[b]=(b,a) if w>>i&1 else (a,b)
        assert sorted(route)==list(range(11))
        bill=tokens=0
        tokens+=1
        quality=risk=0
        for j,v in enumerate(route):
            assert windows[v][0]<=j<=windows[v][1]
            bill+=tokens
            tokens+=0
            quality+=base[v]
            if j:
                quality+=s[route[j-1],v]
                risk+=r[route[j-1],v]
        assert bill==11
        values[w]=quality
        scores[w]=D(100)*quality/(Q+1000000)*(-D(1)-D(risk)/500000).exp()
        if sum(bit(w,j)^bit(w,(j+1)%5) for j in pairs)+sum(bit(w,j) for j in one)==target:
            expected.add(w)
    for i,j in combinations(range(5),2):
        mixed=values[0]+values[(1<<i)+(1<<j)]-values[1<<i]-values[1<<j]
        assert bool(mixed)==(j-i in (1,4))
    for z in [scores,{w:v.quantize(D("1e-10")) for w,v in scores.items()}]:
        actual={w for w,s0 in z.items() if all(s0>z[w^(1<<j)] for j in range(5))}
        assert actual==expected and len(actual)==12
    return frozenset(expected),min(z[w]-z[w^(1<<j)] for w in actual for j in range(5))


if __name__=="__main__":
    combinatorial=eligible()
    with localcontext() as ctx:
        ctx.prec=55
        got=set()
        for k in (0,1,2):
            rows=[instantiate(k,j,mask) for j in range(5) for mask in range(32)]
            shapes={v for v,d in rows}
            assert len(shapes)==40 and not shapes&got
            print(f"family={k} physical instances={len(rows)} distinct={len(shapes)} "
                  f"smallest rounded peak gap={min(d for v,d in rows)}")
            got.update(shapes)
        assert len(got)==120 and got==combinatorial
