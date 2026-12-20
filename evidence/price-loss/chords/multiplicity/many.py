"""A fixed instance with independently permutable pairs and a partially ordered twelve-label block."""
from hashlib import sha256
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/"rigidity"))
from attain import B,HOT,TAIL,SLOTS,f,build,emit

START=(*range(17,29,2),*range(31,95,2),*range(96,180,2))
END=tuple(j+1 for j in START)
VARS=tuple(range(489,501))
ORDER=tuple([(494,495),(494,496)]+[(i,j) for i in (495,496) for j in range(497,501)])


def make(mode="paired"):
    assert mode in ("paired","flat","one")
    base,words=build()
    assert gzip.decompress((HERE.parent/"rigidity"/"attain.in.gz").read_bytes())==base
    low,high,side,middle=words
    rows=base.splitlines()
    lines=[line.decode("ascii") for line in rows[:501]]
    chain=[f(j) for j in range(1,237) if j!=16]
    blocks=[]
    for v in chain:
        if v in [f(j) for j in END]:
            blocks[-1].append(v)
        else:
            blocks.append([v])
    edges=[(i,j) for p,q in zip(blocks,blocks[1:]) for i in p for j in q]
    edges.extend(((f(15),f(16)),(f(16),f(236))))
    edges.extend((f(236),f(i)) for i in range(237,252))
    edges.extend(ORDER)
    at={v:i for i,v in enumerate(high,1)}
    tail=[f(k) for k in range(237,252)]
    edges.extend((i,j) for i in tail for j in tail if i<j and at[i]<at[j])
    tags={}
    def arc(u,v,g,r):
        assert (u,v) not in tags and u!=v and 0<=g<=100000 and 0<=r<=1000
        tags[u,v]=g,r
    def mark(j,v,g,r):
        k=f(j)
        arc(k-1,v,g//2,r//2)
        arc(v,k+1,g-g//2,r-r//2)
    for u,v in zip(high,high[1:]):
        arc(u,v,100000,1000)
    for i in range(237,250):
        arc(f(i)-1,f(i),76839+int(i<=241),0)
    for i in range(484,487):
        arc(i,i+1,100000,0)
    mark(16,f(16),90000,0)
    mark(30,f(30),110000,0)
    mark(233,f(16),200000,0)
    for i in range(17,234):
        mark(i-1,f(i),47200+(int(i in START)-int(i in END))*(mode=="paired"),2000)
    if mode=="one":
        assert tags[16,19]==(23600,1000)
        tags[16,19]=23601,1000
    arc(6,487,87500,675)
    arc(487,7,87500,675)
    mark(16,f(15),50000,350)
    mark(17,f(16),98000,400)
    for i in range(17,182):
        if i in START:
            continue
        g,r=(21200,154) if i<=30 else (22800,234)
        group=(i-1,i) if i in END else (i,)
        for k in group:
            mark(i+1+int(i>=95),f(k),len(group)*g,len(group)*r)
    mark(96,488,130000,900)
    for j in SLOTS:
        for v in VARS:
            mark(j,v,144821+int(j<=188),748)
    for t in (0,1):
        for u in low:
            lines.append(" ".join(emit(tags.get((u,v),(0,0))[t]) for v in low))
    lines.append(str(len(edges)))
    lines.extend(f"{i} {j}" for i,j in edges)
    lines.extend(t.decode("ascii") for t in rows[-500:])
    return ("\n".join(lines)+"\n").encode("ascii"),words


if __name__=="__main__":
    for mode,name in (("paired","many"),("flat","flat"),("one","one")):
        raw,_=make(mode)
        file=HERE/(name+".in.gz")
        if file.exists():
            assert gzip.decompress(file.read_bytes())==raw
        else:
            with file.open("xb") as out:
                out.write(gzip.compress(raw,mtime=0))
        print(name,sha256(raw).hexdigest())
