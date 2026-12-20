"""A fixed 500-task all-legal construction with two exposed words."""
import argparse
import gzip
from hashlib import sha256
from pathlib import Path

HERE=Path(__file__).resolve().parent
B=3408065080189
HOT=(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
TAIL=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
MARK=(2,5,18,19,228,229,230,231,232,233,234,236,237,238)
ORDER=(8,2,7,1,3,4,5,6,9,10,11,12,13,14)


def f(i):
    return i if i<=14 else (2*i-14 if i<=250 else i+236)


def dec(z):
    return f"{z//1000}.{z%1000:03d}"


def sample():
    low=tuple(range(1,501))
    cold=[f(i) for i in range(1,237)]+[f(236+i) for i in TAIL]
    def fill(loc,order):
        slots=dict(zip(loc,order,strict=True))
        it=iter(cold)
        q=list(low)
        for j in range(1,265):
            q[f(j)-1]=486+slots[j] if j in slots else next(it)
        return tuple(q)
    high=fill(range(1,15),HOT)
    mid=fill(MARK,ORDER)
    at={x:i for i,x in enumerate(high,1)}
    edges=list(zip(cold[:235],cold[1:236],strict=True))
    edges.extend((cold[235],q) for q in cold[236:])
    for group in (range(487,501),cold[236:]):
        edges.extend((i,j) for i in group for j in group if i<j and at[i]<at[j])
    windows=[(min(i,at[i]),max(i,at[i])) for i in low]
    windows[487]=(5,488)
    return (low,high,mid),edges,windows


def raw():
    (L,H,M),dag,limits=sample()
    marks={}
    def put(a,b,g,r):
        assert a!=b and (a,b) not in marks
        assert 0<=g<=100000 and 0<=r<=1000
        marks[a,b]=(g,r)
    def pulse(i,g,r):
        a,b,c=M[i-2:i+1]
        put(a,b,g//2,r//2)
        put(b,c,g-g//2,r-r//2)
    for a,b in zip(H,H[1:]):
        put(a,b,100000,1000)
    put(485,486,100000,0)
    put(486,487,100000,0)
    for j in range(237,250):
        put(f(j)-1,f(j),99916+(j<=240),0)
    for x in MARK[:4]:
        pulse(f(x),200000,2000)
    for j in range(13,16):
        assert M[f(j+2)-1]==f(j)
        pulse(f(j+2),28000,225)
    for j in range(16,224):
        assert M[f(j+4)-1]==f(j)
        pulse(f(j+4),56400,519)
    assert M[f(235)-1]==f(224)
    pulse(f(235),154000,1525)
    for h,i in enumerate(MARK[4:]):
        pulse(f(i),166125+(h<7),1631+(h<4))
    for q in (L,M):
        for a,b in zip(q,q[1:]):
            marks.setdefault((a,b),(0,0))
    lines=[f"500 1 {B}"]
    for i in L:
        price=(10000 if i<=487 else 1)-(i in (459,463,465))
        out=50000*(i>=487)-88*(i==487)-3*(i==488)
        lines.append(f"{dec(12188+(i<=284))} {out} {price} 1")
    for k in (0,1):
        for a in L:
            lines.append(" ".join(dec(0 if a==b else marks.get((a,b),(0,1000))[k]) for b in L))
    lines.append(str(len(dag)))
    lines.extend(f"{u} {v}" for u,v in dag+limits)
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    save=cli.parse_args().create
    data=raw()
    file=HERE/"pair.in.gz"
    if save and not file.exists():
        file.write_bytes(gzip.compress(data,mtime=0))
    assert gzip.decompress(file.read_bytes())==data
    print(file.name,sha256(data).hexdigest())
