"""Two named 500-task fixtures with no fixed seats in the first and last fourteen positions."""
from pathlib import Path
from hashlib import sha256
import gzip

HERE=Path(__file__).resolve().parent
HOT=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
END=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)


def slot(j):
    return j if j<=14 else (2*j-14 if j<=250 else j+236)


def emit(q):
    return str(q//1000) if q%1000==0 else f"{q//1000}.{q%1000:03d}"


def fixture(discount,initial=False):
    x=[486+i for i in range(1,15)]
    y=list(map(slot,range(1,251)))
    X=[486+i for i in HOT]
    Y=y[:236]+[y[235+j] for j in END]
    def actual(variable):
        z=list(range(1,501))
        for j,item in enumerate(variable,1):
            z[slot(j)-1]=item
        return z
    cheap=actual(y+x)
    high=actual(X+Y)
    center=X if initial else X[:12]+[X[-1],X[-2]]
    mid=actual(Y[:163]+center+Y[163:])
    assert cheap==list(range(1,501))
    position={v:j for j,v in enumerate(high,1)}
    edges=[]
    edges.extend(zip(y[:235],y[1:236]))
    edges.extend((y[235],v) for v in y[236:])
    for group in (x,y[236:]):
        edges.extend((a,b) for a in group for b in group if a<b and position[a]<position[b])
    assert len(set(edges))==len(edges)<=5000
    price=[0]+[10000]*487+[1]*13
    if discount:
        price[slot(175)-1]-=340+int(initial)
        price[slot(176)-1]-=468-int(initial)
    budget=3407943869717 if discount else 3408509470013
    quality=6369654
    rows=[f"500 1 {budget}"]
    for i in cheap:
        q=quality//500+int(i<=quality%500)
        rows.append(f"{emit(q)} {50000*int(i>486)} {price[i]} 1")
    tags={}
    def assign(a,b,g,r):
        assert a!=b and (a,b) not in tags
        assert 0<=g<=100000 and 0<=r<=1000
        tags[a,b]=(g,r)
    for a,b in zip(high,high[1:]):
        assign(a,b,100000,1000)
    for i in range(237,250):
        assign(slot(i)-1,slot(i),81606+int(i<=242),0)
    assign(485,486,100000,0)
    assign(486,487,100000,0)
    for i,v in enumerate(center):
        t=slot(164+i)
        gain=148158+int(i<8)
        risk=890+int(i<6)
        assign(t-1,v,gain//2,risk//2)
        assign(v,t+1,(gain+1)//2,(risk+1)//2)
    for coord in (0,1):
        for u in cheap:
            rows.append(" ".join(emit(tags.get((u,v),(0,0))[coord]) for v in cheap))
    rows.append(str(len(edges)))
    rows.extend(f"{u} {v}" for u,v in edges)
    rows.extend(f"{min(v,position[v])} {max(v,position[v])}" for v in cheap)
    return ("\n".join(rows)+"\n").encode("ascii"),(cheap,high,mid)


if __name__=="__main__":
    for case in ("full","adjusted"):
        raw,_=fixture(case=="adjusted")
        path=HERE/(case+".in.gz")
        with path.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
        print(case,sha256(raw).hexdigest())
