"""A single explicit 500-task graph with markers for 156 one-seat shifts."""
import gzip
from hashlib import sha256
from native import HERE, HOT, END, emit, slot

BLOCK=(175,176,177,*range(179,189))
N=55994284
W=48401088
LOW=49900000-W
A=16631545
B=3408059550285


def build():
    X=[486+i for i in HOT]
    Y=[slot(i) for i in range(1,237)]+[slot(i+236) for i in END]
    low=list(range(1,501))
    def place(ranks,hot):
        row=low.copy()
        mark=dict(zip(ranks,hot,strict=True))
        others=iter(Y)
        for j in range(1,265):
            row[slot(j)-1]=mark[j] if j in mark else next(others)
        return row
    high=place(range(1,15),X)
    middle=place((18,*BLOCK),(487,*X[:-1]))
    high_at={v:i for i,v in enumerate(high,1)}
    arrows=list(zip(Y[:235],Y[1:236],strict=True))
    arrows.extend((Y[235],v) for v in Y[236:])
    for group in (range(487,501),sorted(Y[236:])):
        arrows.extend((a,b) for a in group for b in group if a<b and high_at[a]<high_at[b])
    rewards={}
    def set_pair(a,b,g,r):
        assert a!=b and (a,b) not in rewards and 0<=g<=100000 and 0<=r<=1000
        rewards[a,b]=g,r
    def marker(j,g,r):
        k=slot(j)
        v=middle[k-1]
        set_pair(k-1,v,g//2,r//2)
        set_pair(v,k+1,g-g//2,r-r//2)
    for a,b in zip(high,high[1:]):
        set_pair(a,b,100000,1000)
    for j in range(237,250):
        set_pair(slot(j)-1,slot(j),99916+int(j<=240),0)
    set_pair(485,486,100000,0)
    set_pair(486,487,100000,0)
    marker(18,125000,1200)
    for j in range(18,174):
        assert middle[slot(j+1)-1]==slot(j)
        marker(j+1,14100,145)
    for j in BLOCK:
        marker(j,161989,818+int(j!=BLOCK[-1]))
    rows=[f"500 1 {B}"]
    for i in low:
        q=(N-49900000)//500+int(i<=N%500)
        price=10000 if i<=487 else 1
        price-={341:3,345:1}.get(i,0)
        size=50000*int(i>486)-92*int(i==487)
        rows.append(f"{emit(q)} {size} {price} 1")
    for coord in (0,1):
        for i in low:
            rows.append(" ".join(emit(rewards.get((i,j),(0,0))[coord]) for j in low))
    rows.append(str(len(arrows)))
    rows.extend(f"{a} {b}" for a,b in arrows)
    rows.extend(f"{min(i,high_at[i])} {max(i,high_at[i])}" for i in low)
    return ("\n".join(rows)+"\n").encode("ascii"),(low,high,middle)


if __name__=="__main__":
    raw,_=build()
    path=HERE/"staircase.in.gz"
    if path.exists():
        assert gzip.decompress(path.read_bytes())==raw
    else:
        with path.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    print(sha256(raw).hexdigest())
