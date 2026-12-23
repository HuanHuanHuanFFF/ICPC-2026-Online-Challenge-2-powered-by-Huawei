"""Read both native 24-task panels. Verify every edge by rational enclosures."""
from itertools import permutations,product
from pathlib import Path
from fractions import Fraction as F
from decimal import Decimal as D, localcontext
from math import factorial
import sys


def milli(x):
    return f"{x//1000}.{x%1000:03d}"


def instance(aligned):
    n=24
    s=[[0]*n for i in range(n)]
    r=[[0]*n for i in range(n)]
    win=[]
    for a in range(0,n,6):
        for x,y,z in product(range(2),repeat=3):
            i,j=a+5*x,a+1+y
            s[i][j]=500*(x^y)
            r[i][j]=1000*(x^y)
            r[a+2-y][a+3+z]=y*z
            s[a+3+z][a+4-z]=500*z
            r[a+3+z][a+4-z]=999*z
            r[a+4-z][a+5-5*x]=x*z
        win.extend((i+1+a,j+1+a) for i,j in [(0,5),(1,2),(1,2),(3,4),(3,4),(0,5)])
    lines=[f"24 {200000 if aligned else 1} 375000000"]
    for j,out in enumerate([100,500,0,0,1,0]*4):
        quality=100 if j<2 else 48 if j==2 else 0
        price=3624 if aligned and j==1 else 411 if aligned and j==4 else 1
        lines.append(f"{quality} {out} 1 {price}")
    for matrix in (s,r):
        lines.extend(" ".join(milli(v) for v in row) for row in matrix)
    lines.append("0")
    lines.extend(f"{x} {y}" for x,y in win)
    return "\n".join(lines)+"\n"


def verify(path):
    it=iter(path.read_text(encoding="ascii").split())
    def units():
        qty=1000*F(next(it))
        assert qty.denominator==1
        return int(qty)
    n,L,B=[int(next(it)) for _ in range(3)]
    assert n==24 and 0<L<=200000 and B==375000000
    tasks=[(units(),int(next(it)),int(next(it)),int(next(it))) for i in range(n)]
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=t<=10000
               for q,o,p,t in tasks)
    S,R=[[[units() for _ in range(n)] for _ in range(n)] for _ in range(2)]
    for table,size in [(S,100000),(R,1000)]:
        assert all(0<=v<=size for row in table for v in row)
        assert all(table[i][i]==0 for i in range(n))
    assert int(next(it))==0
    win=[(int(next(it))-1,int(next(it))-1) for _ in range(n)]
    assert next(it,None) is None
    labels=[]
    for a in range(0,24,6):
        ids=range(a,a+6)
        assert all(a<=win[i][0]<=win[i][1]<a+6 for i in ids)
        allowed={}
        for word in permutations(ids):
            if all(win[x][0]<=pos<=win[x][1] for x,pos in zip(word,ids)):
                bits=tuple(int(word[j]!=a+j) for j in (0,1,3))
                assert bits not in allowed
                allowed[bits]=word
        assert len(allowed)==8
        labels.append(allowed)
    Q=sum(t[0] for t in tasks)
    U=Q+100000*(n-1)
    data={}
    base=None
    critical=set()
    # Common denominator for raw rational bounds, degree 19 below, 20 above.
    den=U*B**20*factorial(20)
    for local in product(*labels):
        path0=sum((d[v] for d,v in zip(labels,local)),())
        assert sorted(path0)==list(range(n))
        bill,tokens,gain,risk=0,L,0,0
        for pos,x in enumerate(path0):
            assert win[x][0]<=pos<=win[x][1]
            q,o,p,t=tasks[x]
            bill+=tokens*p+o*t
            tokens+=o
            gain+=q
            if pos:
                gain+=S[path0[pos-1]][x]
                risk+=R[path0[pos-1]][x]
        assert bill<=B
        cost_delta=sum(-500*(x+y)+z for x,y,z in local)
        if base is None: base=bill-cost_delta
        assert bill==base+cost_delta
        w=sum((x^y)+z for x,y,z in local)
        assert gain==248000+500*w
        assert risk==sum(1000*(x^y)+999*z+(x+y)*z for x,y,z in local)
        a=bill+750*risk
        assert 0<=a<B
        p=num=1
        for j in range(1,21):
            p*=-a
            num=num*B*j+p
        bottom,top=100*gain*(num-p),100*gain*num
        def rounded(z): return (2*z*10**10+den)//(2*den)
        assert rounded(bottom)==rounded(top)
        mask=sum(bit<<i for i,bit in enumerate(sum(local,())))
        data[mask]=(bottom,top,rounded(bottom),w,gain,risk)
        if w==4 and any(x==y==z for x,y,z in local):
            critical.add(a-base-750*4000)
    for i,j in combinations12():
        mixed=any(data[0][p]+data[(1<<i)+(1<<j)][p]!=data[1<<i][p]+data[1<<j][p]
                  for p in (4,5))
        assert mixed==(i//3==j//3)
    gap=den
    true=ten=0
    for v,(lo,hi,r,w,gain,risk) in data.items():
        near=[data[v^(1<<j)] for j in range(12)]
        for below,above,_,value,_,_ in near:
            if abs(w-4)<abs(value-4):
                gap=min(gap,lo-above)
                assert lo>above
            else:
                assert hi<below
        true+=int(all(lo>x[1] for x in near))
        ten+=int(all(r>x[2] for x in near))
    assert true==1120
    assert ten==(1120 if L==200000 else 514)
    assert len(critical)==19 and min(critical)==-2497 and max(critical)==-996
    print(path.name,"base",base,"words",len(data),"real peaks",true,
          "rounded peaks",ten,"real gap lower",float(F(gap,den)))
    if L==200000:
        with localcontext() as ctx:
            ctx.prec=50
            middle=D(10)**10*25000/2548*(-D(".008")-D(base-1746)/B).exp()
            print("scaled center",middle,"absolute slope",middle/B)


def combinations12():
    for i in range(12):
        for j in range(i+1,12):yield i,j


if __name__=="__main__":
    for tag in ("plain","aligned"):
        path=Path(__file__).with_name(tag+"24.in")
        physical=instance(tag=="aligned")
        if "--fixtures" in sys.argv and not path.exists():
            path.write_text(physical,encoding="ascii",newline="\n")
        assert physical==path.read_text(encoding="ascii")
        verify(path)
