"""One 500-task graph with two colorings of two prescribed hot markers."""
from hashlib import sha256
from itertools import combinations,pairwise
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
A=(8,6,9,5,10,4,11,2,12,3,13,7,14,1)
Z=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
S=(180,181,182,183,184,185,186,187,189,190,191,192)
B=3408048520423


def fmt(k):
    if k%1000:
        return f"{k//1000}.{k%1000:03}"
    return str(k//1000)


def generate(initial=False):
    allids=list(range(1,501))
    fixed=set(range(15,486,2))
    free=[None]+[j for j in allids if j not in fixed]
    cold=free[1:237]
    tail=[free[236+j] for j in Z]
    hot=[486+j for j in A]
    def put(xs):
        result=allids.copy()
        for i,v in zip(free[1:],xs,strict=True):
            result[i-1]=v
        return result
    high=put(hot+cold+tail)
    others=[x for x in hot if x>488]
    middle=dict(zip((23,128,*S),[487,488,*others],strict=True))
    ys=iter(cold+tail)
    champion=put(middle[j] if j in middle else next(ys) for j in range(1,265))
    # Hold the highest-cost pattern except for delaying hot job 487 to free slot 23.
    bad=put(hot[:-1]+cold[:9]+[487]+cold[9:]+tail)
    pos={x:i for i,x in enumerate(high,1)}
    edges=list(pairwise(cold))+[(cold[-1],j) for j in tail]
    for xs in (hot,tail):
        edges.extend((i,j) for i,j in combinations(xs,2) if i<j)
    tags={}
    def setedge(i,j,g,r):
        assert i!=j and (i,j) not in tags
        tags[i,j]=(g,r)
    for x,y in pairwise(high):
        setedge(x,y,100000,1000)
    for i in (485,486):
        setedge(i,i+1,100000,0)
    for x in free[237:250]:
        setedge(x-1,x,100000,0)
    setedge(free[237],free[237]+1,9863,0)
    def mark(j,x,g,r):
        site=free[j]
        assert site-1 in fixed and site+1 in fixed
        setedge(site-1,x,g//2,r//2)
        setedge(x,site+1,g-g//2,r-r//2)
    mark(23,487,170000 if initial else 160000,1100)
    mark(128,488,170000 if initial else 180000,1100)
    for s in S:
        mark(s,middle[s],157561+int(s<=190),811)
    for j in range(23,178):
        mark(j+1+int(j>=127),free[j],19400,197)
    text=[f"500 1 {B}"]
    for i in allids:
        q=12163+int(i<=115)
        o=50000*int(i>=487)-93*int(i==487)-int(i==488)
        p=(10000 if i<=487 else 1)-int(i<=4)-2*int(i==487)
        text.append(f"{fmt(q)} {o} {p} 1")
    for r in (0,1):
        for i in allids:
            text.append(" ".join(fmt(tags.get((i,j),(0,0))[r]) for j in allids))
    text.append(str(len(edges)))
    text.extend(f"{x} {y}" for x,y in edges)
    text.extend(f"{min(i,pos[i])} {max(i,pos[i])}" for i in allids)
    return ("\n".join(text)+"\n").encode("ascii"),[allids,high,champion,bad]


if __name__=="__main__":
    for name in ("initial","final"):
        raw,words=generate(name=="initial")
        data="".join(" ".join(map(str,w))+"\n" for w in words).encode("ascii")
        source=HERE/f"{name}.in.gz"
        routes=HERE/"words.txt"
        if "--record" in sys.argv:
            with source.open("xb") as f:
                f.write(gzip.compress(raw,mtime=0))
            if name=="initial":
                with routes.open("xb") as f:
                    f.write(data)
        assert gzip.decompress(source.read_bytes())==raw and routes.read_bytes()==data
        print(name,sha256(raw).hexdigest(),sha256(data).hexdigest())
