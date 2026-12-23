"""One real window endpoint suffices, and all 218 toggles can be combined."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import gzip
import json
import sys
import tempfile
from unittest.mock import patch

HERE = Path(__file__).resolve().parent
UP = HERE.parents[1]/"chords"/"rigidity"
sys.path.insert(0,str(UP))
import attain
import planes
from verify import CL,CH,CM,geometry,check_word,FINAL,Instance
from planes import HI,W,D,LOW,STEP,N

def endpoints():
    raw,words = attain.build()
    assert sha256(raw).hexdigest()==FINAL
    assert gzip.decompress((UP/"attain.in.gz").read_bytes())==raw
    f = attain.f
    assert f(16)==17 and f(233)==451
    table = raw.splitlines()
    i = len(table)-500
    changes = [f(16)]+[f(j) for j in range(17,234)]
    def edit(ids):
        lines = table.copy()
        for t in ids:
            j = i+t-1
            low,high = map(int,lines[j].split())
            if t==17:
                assert high==451
                high -= 1
            else:
                assert low==t-2
                low += 1
            assert 1<=low<=high<=500
            lines[j] = f"{low} {high}".encode("ascii")
        return b"\n".join(lines)+b"\n"
    single = edit([17])
    smallest = edit(changes)
    return raw,words,changes,single,smallest


def judge():
    raw,words,ids,single,smallest = endpoints()
    assert gzip.decompress((HERE/"one.in.gz").read_bytes())==single
    assert gzip.decompress((HERE/"all.in.gz").read_bytes())==smallest
    low,high,side,middle = words
    f = attain.f
    def result(g,w):
        return g.judge(" ".join(map(str,w)).encode("ascii"))["valid"]
    records = []
    with tempfile.TemporaryDirectory() as t:
        path = Path(t)/"sample.in"
        path.write_bytes(raw)
        full = Instance(path)
        geometry(full,raw,words,False)
        assert all(result(full,w) for w in words)
        for data in (single,smallest):
            path.write_bytes(data)
            current = Instance(path)
            assert all(result(current,w) for w in (low,high,middle))
            assert not result(current,side)
            assert all(1<=l<=h<=500 for l,h in current.windows)
        for w in (low,high,middle):
            a,score,_ = check_word(current,w)
            records.append([a["word_sha"],a["judge"]["cost"],a["g"],
                            a["judge"]["risk_milli"],a["score"]])
        assert [x[1:4] for x in records]==[[CL,LOW,0],[CH,49900000,499000],
                                            [CM,18130457,171466]]
        hits = set()
        for label in range(1,501):
            src = full.windows[label-1]
            pos = [w.index(label)+1 for w in (low,high,middle)]
            u = side.index(label)+1
            if min(pos)>src[0] and u==src[0]:
                hits.add((label,0))
            if max(pos)<src[1] and u==src[1]:
                hits.add((label,1))
        assert hits=={(t,int(t==17)) for t in ids}
        slots = [f(j)-1 for j in range(1,266)]
        def move(w,j,k):
            v = [w[h] for h in slots]
            v.insert(k-1,v.pop(j-1))
            z = w.copy()
            for h,r in zip(slots,v,strict=True):
                z[h] = r
            return z
        for n in range(218):
            z = move(low,16,16+n)
            assert result(full,z)
            assert sum(z[f(j-1)-1]==f(j) for j in range(17,234))==n
        z = move(high,30,233)
        assert z[f(233)-1]==f(16)
        assert result(full,z)
        assert all(current.windows[x-1][0]<=j for j,x in enumerate(z,1))
    return dict(original=FINAL,one=sha256(single).hexdigest(),all=sha256(smallest).hexdigest(),
                coordinates=len(ids),domains=218+217,readings=records)


def section(table,name,desc,hot_edges,step,markers,extra,side_max):
    # Reuse the old counts, but not the old bound for the early Y marks.
    pp,front = extra
    g = 100000*hot_edges+markers[0]+22800*pp-1600*front
    r = 1000*hot_edges+markers[1]+234*pp-80*front
    # 10 times the surplus with 23.2 as the risk coefficient.
    val = 5402*max(0,10*step-9)+10*(LOW-g)+232*r
    if name=="zero":
        val -= 8000*side_max
    if name=="ordinary_0":
        x,y,t,m,c,o,p,q,*_ = desc
        n = min(216,c-16 if c else 216,236-y,
                80 if m else 217,13 if o else 217,181-t if t else 217)
        val -= 8000*max(0,n)
    if name=="bare":
        z,a,v,u,f = desc
        if z>=3:
            assert f>=1
            val = min(val,val+54020*max(10,38-f)-8000*216)
    if name=="marked_tail":
        z,x,m,t,o,p,q,f,h,n = desc
        if x==0:
            n = min(216,13 if o else 217,80 if m else 217,181-t if t else 217)
            val = min(val,val-8000*n+768000*(2 if z<=4 else 0))
    assert val>0,(name,desc,val)
    row = table.setdefault(name,[0,10**30,None])
    row[0] += 1
    if val<row[1]:
        row[1:] = [val,desc]


def thresholds():
    m,A = 171466,16631545
    r0 = F(118,5)
    r1 = F(116,5)
    stop = F(A*D-W*(CM-CL),m*D-HI*(CM-CL))
    def om(c):
        return (W-c*HI)*CH/(D*500000*c)
    def surplus(c):
        return (W-c*HI)*(CM-CL)/D+c*m-A
    assert r1<stop<r0
    assert surplus(stop)==0 and surplus(r1)<0<surplus(r0)
    assert 5402<(W-r1*HI)*STEP/D<5403
    assert 22800-234*r1>2*5402
    assert 21200-154*r1>22800-234*r1
    assert 47200-2000*r1==800
    assert 98000+110000-400*r1+800<200000
    assert 110000+13*800<200000
    assert 200000-2000*r1+14*800<200000
    assert F("2.712")<om(r0)<om(stop)<om(r1)
    return dict(original_limit=str(om(r0)),middle_limit=str(om(stop)),
                tie=str(stop),expose=str(om(r1)),strict_gain=str(-surplus(r1)))


def run():
    with patch.object(planes,"record",section):
        counts = planes.run()
    return dict(positions=judge(),thresholds=thresholds(),minimum=counts)


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
