"""Only use the physical fixture texts. Reconstruct the words from windows."""
from collections import Counter
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
from hashlib import sha256
from itertools import permutations, product
from pathlib import Path


def compare(a,b):
    # Compare X exp(-E/500) by rational bounds, independent of the decimal score.
    (x,e),(y,f)=a,b
    if e==f: return (x>y)-(x<y)
    if e<f: return -compare(b,a)
    t=F(e-f,500)
    term=lo=F(1)
    for j in range(1,10):
        term*=t/j
        lo+=term
    hi=lo+term*t/10/(1-t/11)
    if x>y*hi: return 1
    if x<y*lo: return -1
    raise ValueError((a,b))


def check(text,g):
    tokens=iter(text.split())
    n,l,b=[int(next(tokens)) for _ in range(3)]
    def milli():
        v=F(next(tokens))*1000
        assert v.denominator==1
        return int(v)
    data=[(milli(),int(next(tokens)),int(next(tokens)),int(next(tokens))) for _ in range(n)]
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=w<=10000
               for q,o,p,w in data)
    s,r=[[[milli() for j in range(n)] for i in range(n)] for _ in range(2)]
    for a,limit in [(s,100000),(r,1000)]:
        assert all(0<=v<=limit for row in a for v in row)
        assert all(a[i][i]==0 for i in range(n))
    assert int(next(tokens))==0
    win=[(int(next(tokens))-1,int(next(tokens))-1) for _ in range(n)]
    assert next(tokens,None) is None
    assert win[0]==(0,0) and n==6*g+1
    base=sum(q for q,o,p,w in data)
    groups=[]
    for start in range(1,n,6):
        block=range(start,start+6)
        assert all(start<=win[i][0]<=win[i][1]<start+6 for i in block)
        words={}
        for perm in permutations(block):
            if not all(win[v][0]<=pos<=win[v][1] for pos,v in enumerate(perm,start)):
                continue
            key=tuple(int(perm[i]!=start+i) for i in (0,1,3))
            assert key not in words
            words[key]=perm
        assert len(words)==8
        groups.append(words)
    entries={}
    points={}
    labels={}
    for keys in product(*groups):
        route=(0,)+sum((m[k] for m,k in zip(groups,keys)),())
        assert sorted(route)==list(range(n))
        c,history,x,e=0,l,0,0
        for pos,v in enumerate(route):
            q,o,p,w=data[v]
            assert win[v][0]<=pos<=win[v][1]
            c+=history*p+o*w
            history+=o
            x+=q
            if pos:
                x+=s[route[pos-1]][v]
                e+=r[route[pos-1]][v]
        assert c==b and e%1000==0
        e//=1000
        key=sum(keys,())
        entries[key]=(x,e)
        pts=D(100)*x/(base+100000*(n-1))*(-D(c)/b-D(e)/500).exp()
        points[key]=pts.quantize(D("0.0000000001"))
        labels[key]="".join("MHML"[sum(k)] for k in keys)
        f=[(0,-1,0,3)[sum(k)] for k in keys]
        W=sum(f) if g!=2 else f[0]-f[1]
        assert x==500000+(1000 if g<=2 else 999)*W and e==3*g+W
    winners=Counter()
    gap=None
    failures=Counter()
    for key in entries:
        directions=[]
        rounded=[]
        for j in range(3*g):
            neighbor=key[:j]+(1-key[j],)+key[j+1:]
            directions.append(compare(entries[key],entries[neighbor]))
            rounded.append(points[key]-points[neighbor])
        assert all(x*((y>0)-(y<0))==1 for x,y in zip(directions,rounded))
        name="".join(sorted(labels[key]))
        if min(directions)>0:
            winners[name]+=1
            gap=min(rounded) if gap is None else min(gap,min(rounded))
        if name=="HHLM":
            j=labels[key].index("M")
            improvements=sum(d<0 for d in directions[3*j:3*j+3])
            failures[improvements]+=1
    assert sum(winners.values())==[0,4,26,171,876][g]
    if g==4:
        assert failures=={2:324,3:108}
    print(f"g={g} input={sha256(text.encode()).hexdigest()} states={len(entries)} "
          f"peaks={dict(winners)} min_gap_10={gap} HHLM corrections={dict(failures)}")


if __name__=="__main__":
    path=Path(__file__).resolve().parent.parent/"cactus"
    with localcontext() as ctx:
        ctx.prec=54
        for g in range(1,5):
            check((path/f"triangle{g}.in").read_text(encoding="ascii"),g)
