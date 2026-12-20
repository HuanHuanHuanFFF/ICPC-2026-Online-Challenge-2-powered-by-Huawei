"""Direct local identities for all masks and selected distinct legal words for the two sums."""
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
import sys

from paired import HERE,generate
sys.path.insert(0,str(HERE.parents[1]))
from check import Instance


def run():
    with TemporaryDirectory(dir=HERE,prefix="native-") as folder:
        file=Path(folder)/"paired.in"
        raw=gzip.decompress((HERE/"distinct.in.gz").read_bytes())
        rebuilt,words,pairs=generate()
        assert rebuilt==raw
        file.write_bytes(raw)
        new=Instance(file)
        orig=gzip.decompress((HERE.parent/"nine.in.gz").read_bytes())
        file.write_bytes(orig)
        old=Instance(file)
    base=json.loads((HERE.parent/"menu.json").read_bytes())["final"]
    assert sha256(orig).hexdigest()==base["raw_sha"]
    assert old.n==new.n==500 and new.L==old.L and new.B==old.B
    assert new.items==old.items and new.windows==old.windows and new.edges==old.edges
    assert not new.edges and set(new.windows)=={(1,500)}
    assert all(0<=g<=100000 and 0<=r<=1000 for g,r in zip(new.S,new.R,strict=True))
    assert all(new.S[i*501]==new.R[i*501]==0 for i in range(500))
    def bill(g,a,b):
        i=(a-1)*500+b-1
        return g.S[i],g.R[i]
    tested=set()
    def check(name,mask):
        full=words[name].copy()
        for h,(i,j) in enumerate(pairs[name]):
            if (mask>>h)&1:
                full[i],full[j]=full[j],full[i]
        encoded=" ".join(map(str,full)).encode("ascii")
        verdict=new.judge(encoded)
        assert verdict["valid"]
        triple=(verdict["cost"],verdict["quality_milli"]-new.Q,verdict["risk_milli"])
        assert list(triple)==base["rows"][name]["triple"]
        tested.add((name,mask))
        return encoded,triple
    assert len({tuple(r["triple"]) for r in base["rows"].values()})==9
    for name,row in words.items():
        assert len(pairs[name])==120
        dual={}
        for i,j in pairs[name]:
            assert i!=j and 0<i<499 and 0<j<499
            assert new.items[row[i]-1][1:]==new.items[row[j]-1][1:]==(0,10000,1)
            dual[i],dual[j]=j,i
        assert len(dual)==240 and len({i%2 for i in dual})==1
        for i in range(499):
            a=row[dual.get(i,i)]
            b=row[dual.get(i+1,i+1)]
            expected=bill(old,row[i],row[i+1])
            assert bill(new,row[i],row[i+1])==bill(new,a,b)==expected
        for mask in (0,(1<<120)-1,*(1<<i for i in range(120))):
            check(name,mask)
    counts={}
    distinct=set()
    results=[]
    for n,groups in [(62,[("L",37),("H",17),("P",7),("Z",1)]),
                     (80,[("L",45),("H",18),("P",16),("L2",1)])]:
        values=[]
        for items in ([("M",n)],groups):
            seq=[]
            h=sha256()
            masks={}
            for name,num in items:
                lo=counts.get(name,0)
                masks[name]=[lo,lo+num-1]
                counts[name]=lo+num
                for mask in range(lo,lo+num):
                    raw_word,triple=check(name,mask)
                    assert raw_word not in distinct
                    distinct.add(raw_word)
                    seq.append(triple)
                    h.update(raw_word+b"\n")
            assert len(seq)==n
            values.append(dict(masks=masks,total=list(map(sum,zip(*seq))),word_sha=h.hexdigest()))
        assert values[0]["total"]==values[1]["total"]
        results.append(values)
    assert len(distinct)==284
    return dict(raw_sha=sha256(raw).hexdigest(),local_tests=9*499,legal_replays=len(tested),
                per_base=2**120,all_menu_rows=9*2**120,fixed_words=len(distinct),sums=results)


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
