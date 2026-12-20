"""Two specific local changes to the complete-domain attainment graph, and their exact effects."""
import gzip
from hashlib import sha256
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from menu import HERE,LOW
from attain import build,f
from verify import FINAL,check_word,Instance
from lattice import H,L,D,C,A,M,N,W,NU

BASE=HERE.parent/"rigidity"


def changed():
    raw=gzip.decompress((BASE/"attain.in.gz").read_bytes())
    assert sha256(raw).hexdigest()==FINAL and raw==build()[0]
    rows=raw.decode("ascii").splitlines()
    m=int(rows[1501])
    assert m==352 and len(rows)==1502+m+500
    arrows=rows[1502:1502+m]
    assert arrows.count("488 489")==1
    arrows.remove("488 489")
    windows=rows[-500:]
    assert windows[487]=="8 488"
    windows[487]="8 489"
    return ("\n".join(rows[:1501]+[str(m-1)]+arrows+windows)+"\n").encode("ascii")


def read(path):
    data=changed()
    assert gzip.decompress((HERE/"adjacent.in.gz").read_bytes())==data
    path.write_bytes(data)
    doc=Instance(path)
    assert doc.n==500 and doc.Q==N-49900000 and doc.B==H
    assert doc.windows[487]==(8,489) and (487,488) not in doc.edges
    assert [(doc.windows[485+i][1]-486) for i in range(1,8)]==[1,3,3,4,5,6,7]
    low,high,side,mid=build()[1]
    for row,(c,g,r) in zip((low,high,side,mid),
                            ((L,LOW,0),(H,49900000,NU),(L,LOW+10242400,434000),(L+C,LOW+A,M)),
                            strict=True):
        obs,_,_=check_word(doc,row)
        assert (obs["judge"]["cost"],obs["g"],obs["judge"]["risk_milli"])==(c,g,r)
    results={}
    for c in range(16,234):
        word=low.copy()
        for j in range(16,c):
            word[f(j)-1]=f(j+1)
        word[f(c)-1]=f(16)
        if c==16:
            assert word==low
        if c==233:
            assert word==side
        swapped=word.copy()
        swapped[487:489]=[489,488]
        first,score1,planes=check_word(doc,word)
        second,score2,_=check_word(doc,swapped)
        assert (first["judge"]["cost"],second["judge"]["cost"])==(L,L+2)
        assert first["g"]==second["g"] and first["judge"]["risk_milli"]==second["judge"]["risk_milli"]
        assert score1[0]>score2[1]
        if c not in (16,233):
            assert min(planes)>1000
        for row in (first,second):
            row["loss"]=40*(row["judge"]["cost"]-L)+188739707*row["judge"]["risk_milli"]-4762365*(row["g"]-LOW)
        assert second["loss"]-first["loss"]==80
        if c in (16,233):
            results["L2" if c==16 else "U2"]=second
    assert results["L2"]["loss"]==80
    return {"raw_sha":sha256(data).hexdigest(),"no_crossing_rows":436,"swapped":results}


def run():
    with TemporaryDirectory(dir=HERE,prefix="cross-") as folder:
        return read(Path(folder)/"case.in")


if __name__=="__main__":
    out=HERE/"adjacent.in.gz"
    if not out.exists():
        with out.open("xb") as handle:
            handle.write(gzip.compress(changed(),mtime=0))
    print(json.dumps(run(),indent=2))
