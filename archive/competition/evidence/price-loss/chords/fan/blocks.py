"""Two actual 500-task instances. Only gain(16,19) differs."""
from hashlib import sha256
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/"multiplicity"))
from many import f,make,START,ORDER,SLOTS,HOT,TAIL,VARS
from attain import emit

P=(*range(17,29,3),*range(31,94,3))
Q=tuple(range(96,180,3))
THREES=(*P,*Q)
MEMBERS={j+i:(j,j+1,j+2) for j in THREES for i in range(3)}


def build(one):
    original,words=make("one" if one else "flat")
    lines=original.splitlines()
    cells=[line.split() for line in lines[501:1501]]
    def mark(k,v,g,r):
        a=f(k)
        for delta,value in ((0,g),(500,r)):
            before=cells[delta+a-2]
            after=cells[delta+v-1]
            if value:
                assert before[v-1]==after[a]==b"0"
            else:
                assert before[v-1]!=b"0" and after[a]!=b"0"
            before[v-1]=emit(value//2).encode("ascii")
            after[a]=emit(value-value//2).encode("ascii")
    for j in range(17,182):
        k=j+1+int(j>=95)+int(j in START)
        mark(k,f(j),0,0)
    for j in range(17,182):
        block=MEMBERS.get(j,(j,))
        k=block[-1]+1+int(j>=95)
        g,r=(21200,154) if j<=30 else (22800,234)
        mark(k,f(j),len(block)*g,len(block)*r)
    lines[501:1501]=[b" ".join(cell) for cell in cells]
    blocks=[MEMBERS.get(j,(j,)) for j in range(1,237) if j!=16 and
            (j not in MEMBERS or j in THREES)]
    arrows=[(f(i),f(j)) for a,b in zip(blocks,blocks[1:]) for i in a for j in b]
    arrows.extend(((f(15),f(16)),(f(16),f(236))))
    arrows.extend((f(236),f(j)) for j in range(237,252))
    arrows.extend(ORDER)
    at={v:i for i,v in enumerate(words[1],1)}
    tail=[f(i) for i in range(237,252)]
    arrows.extend((a,b) for a in tail for b in tail if a<b and at[a]<at[b])
    lines[1501:-500]=[str(len(arrows)).encode("ascii")]+[f"{a} {b}".encode("ascii") for a,b in arrows]
    return b"\n".join(lines)+b"\n",words


if __name__=="__main__":
    for flag,name in ((False,"flat"),(True,"one")):
        data,_=build(flag)
        out=HERE/(name+".in.gz")
        if out.exists():
            assert gzip.decompress(out.read_bytes())==data
        else:
            with out.open("xb") as file:
                file.write(gzip.compress(data,mtime=0))
        print(name,sha256(data).hexdigest())
