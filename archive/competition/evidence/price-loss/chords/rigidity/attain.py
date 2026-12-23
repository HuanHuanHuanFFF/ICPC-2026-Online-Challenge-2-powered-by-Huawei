"""The explicit 500-task example with three supporting words."""
from pathlib import Path
from hashlib import sha256
import gzip

HERE=Path(__file__).resolve().parent
HOT=(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
TAIL=(8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)
SLOTS=(184,185,186,187,188,190,191,192,193,194,195,196)
B=3408073460267


def f(j):
    return j if j<=15 else (2*j-15 if j<=250 else j+235)


def emit(q):
    return str(q//1000) if q%1000==0 else f"{q//1000}.{q%1000:03d}"


def build(initial=False):
    X=[486+i for i in HOT]
    Y=[f(j) for j in range(1,252)]
    Z=Y[:236]+[f(236+i) for i in TAIL]
    low=list(range(1,501))
    def place(seq):
        row=low.copy()
        for j,x in enumerate(seq,1):
            row[f(j)-1]=x
        return row
    high=place(X+Z)
    side=place(Y[:15]+Y[16:233]+[f(16)]+Y[233:]+list(range(487,501)))
    other=[v for v in X if v not in (487,488)]
    markers=dict(zip((7,96,*SLOTS),(487,488,*other),strict=True))
    cold=iter(Z)
    middle=place([markers[j] if j in markers else next(cold) for j in range(1,266)])
    at={v:i for i,v in enumerate(high,1)}
    first=Y[:15]+Y[16:236]
    edges=list(zip(first,first[1:]))+[(f(15),f(16)),(f(16),f(236))]
    edges.extend((f(236),v) for v in Y[236:])
    for group in (range(487,501),Y[236:]):
        edges.extend((i,j) for i in group for j in group if i<j and at[i]<at[j])
    rewards={}
    def arc(i,j,g,r):
        assert i!=j and (i,j) not in rewards and 0<=g<=100000 and 0<=r<=1000
        rewards[i,j]=g,r
    def mark(j,v,g,r):
        k=f(j)
        assert 16<=j<250
        arc(k-1,v,g//2,r//2)
        arc(v,k+1,g-g//2,r-r//2)
    for u,v in zip(high,high[1:]):
        arc(u,v,100000,1000)
    for j in range(237,250):
        arc(f(j)-1,f(j),76839+int(j<=241),0)
    for j in range(484,487):
        arc(j,j+1,100000,0)
    mark(16,f(16),90000,0)
    mark(30,f(30),110000,0)
    mark(233,f(16),200000,0)
    for j in range(17,234):
        mark(j-1,f(j),47200,2000)
    arc(6,487,87500,675)
    arc(487,7,87500,675)
    mark(16,f(15),50000,350)
    mark(17,f(16),98000,400)
    for j in range(17,95):
        gain,risk=(21200,154) if j<=30 else (22800,234)
        mark(j+1,f(j),gain-1200*initial,risk-12*initial)
    for j in range(95,182):
        mark(j+2,f(j),22800-1200*initial,234-12*initial)
    mark(96,488,130000,900)
    for h,j in enumerate(SLOTS):
        mark(j,markers[j],144821+16500*initial+int(h<5),748+165*initial)
    rows=[f"500 1 {B}"]
    for i in low:
        q=12188+int(i<=284)
        price=(10000 if i<=487 else 1)-int(i in (1,2,3,16,487))
        output=50000*int(i>=487)-87*int(i==487)-2*int(i==488)
        rows.append(f"{emit(q)} {output} {price} 1")
    for j in (0,1):
        for x in low:
            rows.append(" ".join(emit(rewards.get((x,y),(0,0))[j]) for y in low))
    rows.append(str(len(edges)))
    rows.extend(f"{i} {j}" for i,j in edges)
    for i in low:
        a,b=min(i,at[i]),max(i,at[i])
        if i==487:
            a=7
        if i==f(16):
            b=f(233)
        rows.append(f"{a} {b}")
    for j in range(17,234):
        rows[-501+f(j)]=f"{f(j-1)} {f(j+14)}"
    return ("\n".join(rows)+"\n").encode("ascii"),(low,high,side,middle)


if __name__=="__main__":
    raw,_=build()
    file=HERE/"attain.in.gz"
    if file.exists():
        assert gzip.decompress(file.read_bytes())==raw
    else:
        with file.open("xb") as out:
            out.write(gzip.compress(raw,mtime=0))
    print(sha256(raw).hexdigest())

