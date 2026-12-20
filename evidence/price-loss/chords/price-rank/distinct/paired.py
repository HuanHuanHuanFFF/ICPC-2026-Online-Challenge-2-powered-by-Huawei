"""Nine fixed sets of 120 disjoint switches. All pair shifts are constants."""
from hashlib import sha256
from pathlib import Path
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from menu import build

OFFSETS={"L":0,"H":0,"U":0,"M":6,"L2":4,"P":4,"Z":2,"A":4,"T":1}


def pairs(row,shift):
    groups=[[i for i in range(1,499) if i%2==parity and row[i]<=486 and row[i] not in (1,2,3,16)]
            for parity in (0,1)]
    chosen=max(groups,key=len)[:240]
    assert len(chosen)==240
    return [(chosen[i],chosen[120+(i+shift)%120]) for i in range(120)]


def generate():
    raw,words=build()
    assert gzip.decompress((HERE.parent/"nine.in.gz").read_bytes())==raw
    lines=raw.splitlines()
    cells=[a.split() for a in lines[501:1501]]
    occupied=set()
    for row in words.values():
        occupied.update(zip(row,row[1:]))
    switches={}
    for name,word in words.items():
        chosen=pairs(word,OFFSETS[name])
        switches[name]=chosen
        for a,b in chosen:
            for i,j in ((a,b),(b,a)):
                for old,new in (((word[i-1],word[i]),(word[i-1],word[j])),
                                ((word[i],word[i+1]),(word[j],word[i+1]))):
                    assert new not in occupied and new[0]!=new[1]
                    occupied.add(new)
                    for offset in (0,500):
                        target=cells[offset+new[0]-1]
                        assert target[new[1]-1]==b"0"
                        target[new[1]-1]=cells[offset+old[0]-1][old[1]-1]
    lines[501:1501]=[b" ".join(arr) for arr in cells]
    return b"\n".join(lines)+b"\n",words,switches


if __name__=="__main__":
    raw,*_=generate()
    out=HERE/"distinct.in.gz"
    if out.exists():
        assert gzip.decompress(out.read_bytes())==raw
    else:
        with out.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    print(sha256(raw).hexdigest())
