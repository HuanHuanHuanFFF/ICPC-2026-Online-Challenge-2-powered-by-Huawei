"""Physical witnesses for the strict-peak theorem. No solver, synthetic inputs only."""
from decimal import Decimal as D, localcontext
from functools import lru_cache
from itertools import product
from math import comb
from pathlib import Path
import gzip
import hashlib
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent/'given-routes'))
from given_routes import Graph
from native_input import native_bytes


def parts(k, edges):
    free,held=[],[]
    odd=True
    for i in range(k):
        if i-1 not in edges: odd=True
        (free if odd else held).append(i)
        odd=not odd
    return free,held


def encode(free, assign, polarity, target, mask):
    total = 0
    for i,j in enumerate(assign):
        high=(mask>>free[i])&1
        if j is not None: high^=(mask>>j)&1
        total+=high^((polarity>>i)&1)
    if target[1] is not None:
        total+=((mask>>target[1])&1)^((polarity>>len(free))&1)
    return total


def representative(k, edges):
    free,held=parts(k,edges)
    assign=[i+1 if i+1 in held else None for i in free]
    return free,assign,0,(len(free)//2,None)


def models(k, edges):
    free,held=parts(k,edges)
    a=len(free)
    opts=[[None]+[j for j in held if abs(i-j)==1 and min(i,j) in edges] for i in free]
    for assign in product(*opts):
        exceptional=[j for j in held if assign.count(j)!=1]
        if len(exceptional)>a%2: continue
        targets=([(a//2+1,exceptional[0])] if exceptional else
                 [(q,None) for q in sorted({a//2,(a+1)//2})])
        for target in targets:
            for polarity in range(1<<(a+len(exceptional))):
                yield free,assign,polarity,target


def rows(n, Q, G, R):
    yield f'{n} 1 {n}'
    for i in range(n):
        base=max(0,min(Q-100000*i,100000))
        yield f'{base//1000}.{base%1000:03d} 0 1 1'
    for mat in [G,R]:
        for i in range(n):
            yield ' '.join('0' if not x else f'{x//1000}.{x%1000:03d}' for x in mat[i])
    yield '0'
    for i in range(n): yield f'{i//2*2+1} {i//2*2+2}'


def make(k, edges, config=None):
    n=2*k
    G,R=([[0]*n for _ in range(n)] for _ in range(2))
    if config is None:
        assert k==3
        Q=49900
        for b in (0,1):
            G[2+b][3-b]=100*b
            R[2+b][3-b]=1000*b
            for x in (0,1):
                G[1-x][2+b]=100*(x^b)
                R[1-x][2+b]=(x^b)*(1000-2*b)
                G[4+x][5-x]=100*x
                R[3-b][4+x]=x*(1000-2*b)+b
        return Q,G,R
    free,assign,sign,target=config
    def unary(i, flip):
        G[2*i+1-flip][2*i+flip]=500
        R[2*i+1-flip][2*i+flip]=1000
    def binary(i, flip, w):
        for a,b in product(range(2),repeat=2):
            if (a^b)^flip:
                G[2*i+1-a][2*i+2+b]=w
                R[2*i+1-a][2*i+2+b]=2*w
    unused=set(edges)
    for idx,(i,j) in enumerate(zip(free,assign)):
        e=(sign>>idx)&1
        if j is None:
            unary(i,e)
        else:
            z=min(i,j)
            unused.remove(z)
            binary(z,e,500)
    if target[1] is not None:
        unary(target[1],(sign>>len(free))&1)
    for z in unused: binary(z,0,1)
    Q=250000-500*target[0]-len(unused)//2
    return Q,G,R


def order(k,m):
    return tuple((i^((m>>(i//2))&1))+1 for i in range(2*k))


@lru_cache(None)
def score(den,H,E):
    return D(100)*H/den*(-D(1)-D(E)/500000).exp()


def actual(instance,k,m):
    Q,G,R=instance
    w=order(k,m)
    assert all((t-1)//2==i//2 for i,t in enumerate(w)) and len(set(w))==2*k
    s,r=Q,0
    for x,y in zip(w,w[1:]):
        s+=G[x-1][y-1]
        r+=R[x-1][y-1]
    return score(Q+100000*(2*k-1),s,r)


def masks(instance,k):
    values=[actual(instance,k,j) for j in range(1<<k)]
    peaks=[]
    for i,p in enumerate(values):
        if p>max(values[i^(1<<j)] for j in range(k)):
            assert round(p,10)>max(round(values[i^(1<<j)],10) for j in range(k))
            peaks.append(i)
    return peaks


def mixed(instance,k):
    ans=set()
    for i in range(k-1):
        for M in instance[1:]:
            t=2*i
            if M[t][t+2]+M[t+1][t+3]!=M[t][t+3]+M[t+1][t+2]:
                ans.add(i)
    return ans


def check():
    small=[]
    for k in range(2,9):
        cases=0
        distinct=0
        for edgecode in range(1<<(k-1)):
            E={i for i in range(k-1) if edgecode>>i&1}
            a=len(parts(k,E)[0])
            total=comb(a,a//2) << (k-a)
            families=set()
            for setup in models(k,E):
                # All representatives for k<=6; remove identical peak sets before scoring.
                if k>=7:
                    setup=representative(k,E)
                group=tuple(m for m in range(1<<k) if encode(*setup,m)==setup[3][0])
                assert len(group)==total
                cases+=1
                if group not in families:
                    inst=make(k,E,setup)
                    assert mixed(inst,k)==E
                    assert tuple(masks(inst,k))==group
                    families.add(group)
                if k>=7: break
            if k<=6:
                assert len(families)==(2 if a<=2 else sum(1 for _ in models(k,E))//2)
            distinct+=len(families)
        small.append(dict(k=k,diagrams=1<<(k-1),configurations=cases,physical=distinct,
                          full_path_families=len(families) if k<=6 else None))
    special=make(3,{0,1})
    assert masks(special,3)==[1,2,4,7]
    assert mixed(special,3)=={0,1}
    example=[]
    for k,E,config in [(3,{0,1},None),(5,set(range(4)),([0,2,4],[1,1,3],8,(2,1))),
                       (250,set(range(249)),representative(250,set(range(249)))),
                       (250,set(),representative(250,set()))]:
        a=len(parts(k,E)[0])
        inst=make(k,E,config)
        data=('\n'.join(rows(2*k,*inst))+'\n').encode('ascii')
        assert native_bytes(data,order(k,0))[0]==data
        G=Graph.parse(data)
        mlist=range(2**k) if k<=5 else [0,(1<<k)-1,*[1<<i for i in range(k)],
            *[(1<<(2*j))-1 for j in range(1,k//2)]]
        for m in mlist:
            read=G.judge(order(k,m))
            assert read.legal and read.C==2*k and abs(read.score-actual(inst,k,m))<D('1e-45')
        name=f'k{k}-edges{len(E)}'
        example.append(dict(name=name,sha256=hashlib.sha256(data).hexdigest(),n=2*k,
                            words_reread=len(mlist),peaks=comb(a,a//2) << (k-a)))
        if k<=5:
            (HERE/(name+'.in')).write_bytes(data)
        else:
            (HERE/(name+'.in.gz')).write_bytes(gzip.compress(data,mtime=0))
    sep=D('.375')**2/(2*D('250.375')**2)-D('.125')**2/(2*D('249.875')**2)
    assert sep>D('9.9e-7')
    assert 100*D(249)/50150*D(-2).exp()*(1-(-sep).exp())>D('6e-8')
    ans=dict(small=small,example=example,weak_crossing=[str(actual(special,3,i)) for i in range(8)],
             log_bound=str(sep))
    (HERE/'peak.json').write_bytes((json.dumps(ans,indent=2)+'\n').encode())
    print(small)
    print(example)


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=54
        check()
