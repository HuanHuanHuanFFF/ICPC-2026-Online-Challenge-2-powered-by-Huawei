"""Finite integer checks on two prescribed oriented triangles. No solver or input generation."""
from collections import Counter
from functools import lru_cache
from itertools import combinations,permutations,product
from json import dumps


P=tuple(range(8))
H=(1,2,4)
M=(0,6,5,3)
PLUS=H+(7,)
Z=(0,-1,-1,0,-1,0,0,1)
Q=(0,-1,-1,0,-1,0,0,3)
UP=tuple((a,b) for a,b in product(P,repeat=2) if (a^b).bit_count()==1 and Q[a]<Q[b])


def bits(x):
    return [i for i in P if x>>i&1]


def marks():
    for n in range(1,5):
        for rows in combinations(M,n):
            for cols in combinations(M,5-n):
                yield sum(1<<x for x in rows),sum(1<<y for y in cols)


def audit(name,sign,mode,forbidden,require,minimum):
    # Scan all row sections on H,L, and (when needed) all 56 rectangles in the complement.
    full=255
    masks=[m for m in range(256) if all((m>>x&1)<=(m>>y&1) for x,y in UP)]
    if sign<0:
        masks=[m^full for m in masks]
    assert len(masks)==28
    marked=list(marks()) if forbidden else [(0,0)]
    rights=PLUS if sign>0 else M
    weights={}
    for x in P:
        for mask in masks:
            # mode 0 treats the complement as the selected negative layer.
            weights[x,mask]=sum((2*mode-1+2*(Z[x]+sign*Z[y])) if mode
                                else 1-2*(Z[x]+sign*Z[y]) for y in bits(mask if mode else mask^full))

    @lru_cache(None)
    def row_bounds(low,high):
        legal=[v for v in masks if low&v==low and high&v==v]
        if not legal:
            return None
        best=min(weights[0,v] for v in legal)
        return best,[v for v in legal if weights[0,v]==best],len(legal)

    layouts=set()
    visited=accepted=0
    lower=10**6
    all_upper=0
    for last in masks:
        possible=[m for m in masks if m&last==m]
        for h1,h2,h3 in product(possible,repeat=3):
            fixed={1:h1,2:h2,4:h3,7:last}
            minima=[h1|h2|h3,h2|h3,h1|h3,h1|h2]
            caps=[full,last,last,last]
            num=1
            for u,v in zip(minima,caps):
                num*=row_bounds(u,v)[2]
            all_upper+=num
            if require and any(all(not(fixed[x]>>y&1) for x,y in zip(PLUS,p)) for p in permutations(rights)):
                continue
            base=sum(weights[x,fixed[x]] for x in fixed)
            for restricted,banned in marked:
                visited+=1
                cost=base
                choices=[]
                for x,low,high in zip(M,minima,caps):
                    ans=row_bounds(low,high&~banned if restricted>>x&1 else high)
                    if ans is None:
                        break
                    cost+=ans[0]
                    choices.append(ans[1])
                else:
                    accepted+=1
                    lower=min(lower,cost)
                    assert cost>=minimum,(name,cost,fixed,restricted,banned)
                    if cost==minimum:
                        for stars in product(*choices):
                            rows=fixed|dict(zip(M,stars))
                            assert all(rows[x]&rows[y]==rows[x] for x,y in UP)
                            layouts.add(tuple(rows[x] for x in P))
    assert all_upper>=1 and lower>=minimum
    return dict(name=name,total_upsets=all_upper,marked_slices=visited,possible_slices=accepted,
                lower=lower,at_target=sorted(layouts))


def square(x,y,sign,transpose):
    first,second=(y,x) if transpose else (x,y)
    if sign==1:
        return (Z[first]+Z[second]+int(first==7),6*Q[first]+4*Q[second]-3,8)
    rank=Z[first]-Z[second]+int(first==7 and second!=7)
    mass=11*Q[first]-9*Q[second]+2
    return (-rank,-mass,17) if transpose else (rank,mass,17)


def candidates(sign):
    data=[]
    for transpose in (False,True):
        ranks={}
        table={}
        for x,y in product(P,repeat=2):
            rank,s,d=square(x,y,sign,transpose)
            assert 2*abs(rank*d-s)<d
            ranks[x,y]=rank
            table[x,y]=s
        for x in P:
            for a,b in UP:
                assert ranks[a,x]<ranks[b,x] and sign*(ranks[x,b]-ranks[x,a])>0
            for vec in ([table[x,j] for j in P],[table[j,x] for j in P]):
                assert sum(vec[j] for j in PLUS)==sum(vec[j] for j in M)
        assert all(table[x,y]==table[x,0]+table[0,y]-table[0,0] for x,y in product(P,repeat=2))
        data.append(dict(transpose=transpose,square=sum(t*t for t in ranks.values()),
                         ranks=sorted(Counter(ranks.values()).items()),max_error=max(abs(table[p]-d*ranks[p])
                         for p in ranks),units=d))
    return data


def run():
    # Check single-level minima separately, so higher integer values need no enumeration.
    result={}
    for params in [('opposite',-1,1,False,True,27),
                   ('same',1,1,True,True,20),
                   ('same_above',1,2,False,True,21),
                   ('same_below',1,0,True,False,36)]:
        row=audit(*params)
        result[params[0]]=row
    assert len(result['opposite']['at_target'])==1
    assert result['opposite']['at_target'][0]==(0,0,0,0,0,0,0,127)
    allowed=[]
    for rows in result['same']['at_target']:
        a=min(sum(rows[x]>>y&1 for x,y in zip(PLUS,p)) for p in permutations(PLUS))
        b=max(sum(rows[x]>>y&1 for x,y in zip(M,p)) for p in permutations(M))
        if a>b:
            allowed.append(rows)
    assert set(allowed)=={(0,0,0,0,0,0,0,255),(128,)*8}
    result['same']['permitted']=allowed
    result['realized']={str(s):candidates(s) for s in (1,-1)}
    return result


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('Enable assertions')
    print(dumps(run(),indent=2))
