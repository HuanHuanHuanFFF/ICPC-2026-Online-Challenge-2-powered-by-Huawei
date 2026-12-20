"""The two fixed native 500-task graphs. All G and R entries in milli-units."""
from pathlib import Path
from hashlib import sha256
from itertools import pairwise
import gzip
import sys

HERE=Path(__file__).resolve().parent
HOT=(8,6,9,5,10,4,11,3,12,7,2,14,13,1)
OLD=(8,7,9,6,10,5,11,4,12,3,2,14,13,1)
Y=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
S=(185,186,187,189,190,191,192,193,194,195,196,197)
L,H,M=10118764,3408073460273,1171086248853
W,N=48401088,55994284
G0=1498912
U=20164573


def milli(v):
    return str(v//1000) if v%1000==0 else f"{v//1000}.{v%1000:03}"


def f(j):
    return j if j<=14 else 2*j-14 if j<=250 else j+236


def instance(old=False):
    lo=list(range(1,501))
    cold=[f(j) for j in range(1,237)]
    tail=[f(236+j) for j in Y]
    hot=[486+i for i in (OLD if old else HOT)]
    high=lo.copy()
    mid=lo.copy()
    for j,x in enumerate(hot+cold+tail,1):
        high[f(j)-1]=x
    marks=dict(zip((8,75,*S),[487,488]+[x for x in hot if x>488],strict=True))
    cells=iter(cold+tail)
    for j in range(1,265):
        mid[f(j)-1]=marks[j] if j in marks else next(cells)
    bad=lo[:485]+[486+i for i in (1,3,2,4,5,6,8,7,9,10,11,12,14,13,0)]
    edges={}
    def add(x,y,g,r):
        assert x!=y and (x,y) not in edges
        edges[x,y]=(g,r)
    def mark(slot,x,g,r):
        u=f(slot)
        assert 15<=slot<=249
        add(u-1,x,g//2,r//2)
        add(x,u+1,g-g//2,r-r//2)
    for x,y in pairwise(high):
        add(x,y,100000,1000)
    for x in (485,486):
        add(x,x+1,100000,0)
    for j in range(237,250):
        add(f(j)-1,f(j),99916+int(j<=240),0)
    add(7,487,85000,650)
    add(487,8,85000,650)
    mark(75,488,170000,1300)
    for j in range(14,183):
        mark(j+1+int(j>=74),f(j),23500,235)
    for slot in S:
        mark(slot,marks[slot],159913+int(slot==185),846-int(slot==197))
    rows=[f"500 1 {H}"]
    for i in lo:
        q=12188+int(i<=284)
        o=(50000 if i>=487 else 0)-{487:87,488:2}.get(i,0)
        p=(10000 if i<=487 else 1)-int(i in (1,2,3,141,487))
        rows.append(f"{milli(q)} {o} {p} 1")
    for k in (0,1):
        for i in lo:
            rows.append(" ".join(milli(edges.get((i,j),(0,0))[k]) for j in lo))
    arrows=list(pairwise(cold))+[(cold[-1],i) for i in tail]
    for seq in (hot,tail):
        arrows.extend((x,y) for index,x in enumerate(seq) for y in seq[index+1:] if x<y)
    rows.append(str(len(arrows)))
    rows.extend(f"{x} {y}" for x,y in arrows)
    at={x:j for j,x in enumerate(high,1)}
    rows.extend(f"{8 if x==487 else min(x,at[x])} {max(x,at[x])}" for x in lo)
    return ("\n".join(rows)+"\n").encode("ascii"),[lo,high,mid,bad]


if __name__=="__main__":
    for tag in ("initial","final"):
        raw,words=instance(old=(tag=="initial"))
        path=HERE/f"{tag}.in.gz"
        text="".join(" ".join(map(str,w))+"\n" for w in words).encode("ascii")
        if "--record" in sys.argv:
            with path.open("xb") as writer:
                writer.write(gzip.compress(raw,mtime=0))
            with (HERE/f"{tag}.txt").open("xb") as writer:
                writer.write(text)
        assert gzip.decompress(path.read_bytes())==raw
        assert (HERE/f"{tag}.txt").read_bytes()==text
        print(tag,sha256(raw).hexdigest(),sha256(text).hexdigest())

