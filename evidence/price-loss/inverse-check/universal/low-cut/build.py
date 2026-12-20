"""Explicit 500-task threshold graph. The three rows are prescribed."""
from hashlib import sha256
from itertools import pairwise,combinations
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
A=(8,3,9,6,2,10,5,11,4,12,7,14,13,1)
Z=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
S=tuple(range(191,203))
B=3408089380295


def fmt(z):
    return str(z//1000) if z%1000==0 else f"{z//1000}.{z%1000:03d}"


def build():
    L=list(range(1,501))
    fixed=set(range(15,486,2))
    free=[None]+[i for i in L if i not in fixed]
    cold=free[1:237]
    tail=[free[236+i] for i in Z]
    hot=[486+i for i in A]
    H=L.copy()
    M=L.copy()
    for i,v in enumerate(hot+cold+tail,1):
        H[free[i]-1]=v
    pinned=dict(zip((2,15,*S),[487,489]+[x for x in hot if x>=490]+[488],strict=True))
    stream=iter(cold+tail)
    for i in range(1,265):
        M[free[i]-1]=pinned[i] if i in pinned else next(stream)
    p={i:j for j,i in enumerate(H,1)}
    m={i:j for j,i in enumerate(M,1)}
    edges=list(pairwise(cold))+[(cold[-1],i) for i in tail]
    for group in (hot,tail):
        edges.extend((i,j) for i,j in combinations(group,2) if i<j and m[i]<m[j])
    colors={}
    def add(i,j,g,r):
        assert i!=j and (i,j) not in colors
        colors[i,j]=(g,r)
    def mark(j,i,g,r):
        k=free[j]
        assert k-1 in fixed and k+1 in fixed and M[k-1]==i
        add(k-1,i,g//2,r//2)
        add(i,k+1,g-g//2,r-r//2)
    for i,j in pairwise(H):
        add(i,j,100000,1000)
    for i in free[237:250]:
        add(i-1,i,100000,0)
    add(free[237],free[237]+1,9863,0)
    add(485,486,100000,0)
    add(486,487,100000,0)
    add(1,487,99000,985)
    add(487,2,99000,985)
    mark(15,489,96000,950)
    for j in range(14,189):
        mark(j+2,free[j],27300,275)
    for r,j in enumerate(S):
        mark(j,pinned[j],180520+int(r<2),951+int(r<10))
    lines=[f"500 1 {B}"]
    for x in L:
        q=12163+int(x<=115)
        o=(50000 if x>=487 else 0)-{487:83,488:2,489:1}.get(x,0)
        a=(10000 if x<=487 else 1)-int(x in (401,403,405))
        lines.append(f"{fmt(q)} {o} {a} 1")
    for k in (0,1):
        for i in L:
            lines.append(" ".join(fmt(colors.get((i,j),(0,0))[k]) for j in L))
    lines.append(str(len(edges)))
    lines.extend(f"{i} {j}" for i,j in edges)
    lines.extend(f"{min(i,p[i],m[i])} {max(i,p[i],m[i])}" for i in L)
    return ("\n".join(lines)+"\n").encode("ascii"),[L,H,M]

if __name__=="__main__":
    raw,orders=build()
    words="".join(" ".join(map(str,w))+"\n" for w in orders).encode("ascii")
    if "--record" in sys.argv:
        with (HERE/"left.in.gz").open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
        with (HERE/"words.txt").open("xb") as f:
            f.write(words)
    assert gzip.decompress((HERE/"left.in.gz").read_bytes())==raw
    assert (HERE/"words.txt").read_bytes()==words
    print(sha256(raw).hexdigest(),sha256(words).hexdigest())
