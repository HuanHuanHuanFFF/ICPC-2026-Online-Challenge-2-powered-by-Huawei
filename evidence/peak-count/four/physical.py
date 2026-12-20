"""Read back the exact 11-slot four-leaf panels used for the parity transition."""
from decimal import Decimal as D, localcontext
from pathlib import Path
from hashlib import sha256
import gzip
import sys
from parity import exact,recorded,score


def item(x):
    return str(x//1000) if x%1000==0 else f"{x//1000}.{x%1000:03d}"


def source(g,r):
    n=11*g
    q=250//r if r else 0
    Q=250000-500*g-q*(g//2)
    table=[[0]*n for _ in range(n)]
    windows=[None]*n
    for offset in range(0,n,11):
        windows[offset]=(offset,offset)
        for a,b in ((1,2),(3,8),(4,5),(6,7),(9,10)):
            windows[offset+a]=windows[offset+b]=(offset+a,offset+b)
        for center in (0,1):
            lo,hi=offset+3+5*center,offset+8-5*center
            for bit in (0,1):
                value=250*(bit^center)
                table[offset+2-bit][lo]=value+q*center
                table[lo][offset+4+bit]=value
                table[offset+7-bit][hi]=value
                table[hi][offset+9+bit]=value
    lines=[f"{n} 1 {n}"]
    for i in range(n):
        lines.append(item(min(100000,max(0,Q-100000*i)))+" 0 1 1")
    for factor in [1,2]:
        lines+=[" ".join(item(factor*x) for x in row) for row in table]
    lines.append("0")
    lines.extend(f"{a+1} {b+1}" for a,b in windows)
    return ("\n".join(lines)+"\n").encode("ascii")


def check(g,r,real):
    items=iter(real.split())
    def milli():
        num=next(items).decode()
        if "." in num:
            a,b=num.split(".")
            assert 1<=len(b)<=3
            return int(a)*1000+int(b.ljust(3,"0"))
        return 1000*int(num)
    n,history,budget=[int(next(items)) for _ in range(3)]
    tasks=[(milli(),int(next(items)),int(next(items)),int(next(items))) for i in range(n)]
    assert n==11*g<=500 and all(0<=v<=100000 and o==0 and p==q==1 for v,o,p,q in tasks)
    S,R=[[[milli() for _ in range(n)] for _ in range(n)] for _ in range(2)]
    for a,limit in [(S,100000),(R,1000)]:
        assert all(0<=v<=limit for row in a for v in row)
        assert all(a[i][i]==0 for i in range(n))
    assert int(next(items))==0
    windows=[(int(next(items))-1,int(next(items))-1) for _ in range(n)]
    assert next(items,None) is None
    pairs=sorted({(a,b) for a,b in windows if a!=b},key=lambda p:(p[0]//11,p[0]-p[1],p[0]))
    assert len(pairs)==5*g
    for i,(a,b) in enumerate(windows):
        assert i in (a,b) and a//11==b//11 and windows[a]==windows[b]
    assert all(windows[i]==(i,i) for i in range(0,n,11))
    Q=sum(v for v,o,p,q in tasks)
    def one(state):
        word=list(range(n))
        Y=Z=0
        for j,(a,b) in enumerate(pairs):
            flag=state>>j & 1
            if j%5: Y+=flag^(state>>(j-j%5)&1)
            else: Z+=flag
            if flag:word[a],word[b]=word[b],word[a]
        assert sorted(word)==list(range(n))
        initial=history
        c=x=e=0
        for i,v in enumerate(word):
            assert windows[v][0]<=i<=windows[v][1]
            a,o,p,q=tasks[v]
            c+=initial*p+o*q
            initial+=o
            x+=a
            if i:
                x+=S[word[i-1]][v]
                e+=R[word[i-1]][v]
        assert c==budget
        Dval=(r*(Y-2*g)+Z-g//2 if r else Y-2*g)
        assert x==250000+Dval*(250//(r or 1))
        assert e==500*Y+(500//r if r else 0)*Z
        with localcontext() as ctx:
            ctx.prec=60
            point=D(100)*x/(Q+100000*(n-1))*(-D(c)/budget-D(e)/500000).exp()
            assert abs(point-score(g,r,Dval))<D("1e-50")
            rounded=int(point.quantize(D("1e-10"))*10**10)
            assert rounded==recorded(g,r,Dval)
        return point,rounded
    if g==2:
        words=[one(mask) for mask in range(1<<(5*g))]
        numbers=tuple(sum(all(row[j]>words[i^(1<<bit)][j] for bit in range(5*g))
                          for i,row in enumerate(words)) for j in [0,1])
        assert numbers==exact(g,r)[:2]
        print(f"g={g} r={r} full words={len(words)} raw,rounded={numbers}")
    else:
        for group in range(g):
            for local in range(32):
                one(local<<(5*group))
        print(f"g={g} r={r} local words={32*g} expanded bytes hash={sha256(real).hexdigest()}")


if __name__=="__main__":
    root=Path(__file__).resolve().parent
    for g in [2,44]:
        for r in ([0,1,2,5,10,25,50,125,250] if g==2 else [50,125,250]):
            panel=source(g,r)
            if g==44:
                path=root/f"star484-r{r}.in.gz"
                if "--fixtures" in sys.argv and not path.exists():
                    path.write_bytes(gzip.compress(panel,compresslevel=9,mtime=0))
                assert gzip.decompress(path.read_bytes())==panel
            check(g,r,panel)
