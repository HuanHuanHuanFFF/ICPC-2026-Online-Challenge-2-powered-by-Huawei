"""Independent direct scoring, native parser, and integer size bounds."""
from collections import Counter
from decimal import Decimal as D, getcontext
from hashlib import sha256
from pathlib import Path
import gzip
import json

getcontext().prec = 65
HERE = Path(__file__).resolve().parent


def bound(n):
    if n<=5:
        return 0
    if n==10:
        return 6
    if n%2:
        return (n-3)**2//8
    return ((n-4)**2+7)//8


def count_maxima(n):
    # Work only with aggregate counting restrictions, distinct from the examples.
    if n<=5:
        return 0
    m = (n-2)//2
    biggest = 0
    for h in range(1,m-1):
        imbalance = max(i*(h-i) for i in range(h+1))
        for r in range(1,m-h):
            biggest = max(biggest,2*(r*(m-h-r)+imbalance))
    if n%2:
        return max(biggest,2*max(i*(m-i) for i in range(m+1)))
    # Even n, with at least four exterior tasks or a missing full sign class.
    biggest = max(biggest,2*max(i*(m-1-i) for i in range(m)))
    for i in range(1,m):
        j = m-i
        biggest = max(biggest,i*j+(i-1)*(j-1))
        if i%2==0 and j%2==0:
            biggest = max(biggest,i*j+2*(i//2)*(j//2))
    return biggest


def check_bytes(n,flag,expected,z,types):
    raw = gzip.decompress((HERE/f"case-{n}-{flag}.in.gz").read_bytes())
    assert sha256(raw).hexdigest()==expected
    lines = raw.splitlines()
    assert len(lines)==2+4*n
    assert all(tok.isdigit() for tok in raw.split())
    assert list(map(int,lines[0].split()))==[n,1,z["budget"]]
    for i,(o,p) in enumerate(types):
        assert list(map(int,lines[1+i].split()))==[50,o,p,1]
        assert list(map(int,lines[1+n+i].split()))==[50*int(i!=j) for j in range(n)]
        assert list(map(int,lines[1+2*n+i].split()))==[
            int([i+1,j+1]==z["risk"]) for j in range(n)]
        assert list(map(int,lines[2+3*n+i].split()))==[1,n]
    assert lines[1+3*n]==b"0"


def judge(z):
    n,b = z["n"],z["budget"]
    a,c = ([i-1 for i in z[key]] for key in ("A","B"))
    assert 1<=b<=10**15 and sorted(a)==sorted(c)==list(range(n))
    assert len(z["tasks"])==n
    o,p,x,y = zip(*z["tasks"])
    assert set(x+y)<={-1,0,1}
    assert min(o)>0
    common = Counter(zip(o,p))
    def before(w,f):
        s = [0]*n
        acc = 0
        for i in w:
            s[i] = acc
            acc += f[i]
        return s
    checks = 0
    for shift,other in ((x,p),(y,o)):
        for change,u,v in zip(shift,before(a,other),before(c,other)):
            if change:
                assert u==v
                checks += 1
    assert sum(x)==sum(y)==sum(i*j for i,j in zip(x,y))==0
    r = tuple(i-1 for i in z["risk"])
    assert 0<=r[0]<n and 0<=r[1]<n and r[0]!=r[1]
    records = {}
    gaps = []
    for flag in ("00","10","01","11"):
        types = [(u+int(flag[0])*i,v+int(flag[1])*j) for u,v,i,j in z["tasks"]]
        assert Counter(types)==common
        assert all(1<=u<=50000 and 1<=v<=10000 for u,v in types)
        if "input_sha256" in z:
            check_bytes(n,flag,z["input_sha256"][flag],z,types)
        costs,scores = [],[]
        for w in (a,c):
            cur,tokens = 0,1
            for idx in w:
                u,v = types[idx]
                cur += v*tokens+u
                tokens += u
            assert cur<=b
            risk = sum(1 for edge in zip(w,w[1:]) if edge==r)
            points = D(100)*(100*n-50)/(150*n-100)*(-D(cur)/b-D(risk)/500).exp()
            costs.append(cur)
            scores.append(points)
        assert (scores[0]>scores[1])==(flag!="11")
        assert abs(scores[0]-scores[1])>D("1e-10")
        rounded = [f"{score:.10f}" for score in scores]
        assert rounded[0]!=rounded[1]
        gaps.append(abs(scores[0]-scores[1]))
        records[flag] = dict(costs=costs,score10=rounded,delta=costs[0]-costs[1])
    assert records["10"]["delta"]==records["01"]["delta"]==records["00"]["delta"]
    assert records["11"]["delta"]-records["00"]["delta"]==bound(n)
    return records,min(gaps),checks


if __name__=="__main__":
    assert __debug__
    raw = gzip.decompress((HERE/"exchange.jsonl.gz").read_bytes())
    rows = [json.loads(line) for line in raw.splitlines()]
    assert [z["n"] for z in rows]==list(range(6,501))
    for n in range(1,501):
        assert count_maxima(n)==bound(n)
    out = dict(data_sha256=sha256(raw).hexdigest(),sizes=len(rows),corners=4*len(rows),
               active_derivatives=0,native_files=0,samples={})
    smallest = D(100)
    for z in rows:
        records,gap,checks = judge(z)
        smallest = min(smallest,gap)
        out["active_derivatives"] += checks
        if "input_sha256" in z:
            out["native_files"] += 4
            out["samples"][z["n"]] = dict(maximum=bound(z["n"]),budget=z["budget"],
                                            records=records,inputs=z["input_sha256"])
    out["minimum_abs_gap"] = f"{smallest:.12f}"
    (HERE/"exchange-audit.json").write_bytes((json.dumps(out,indent=2)+"\n").encode())
    print({k:v for k,v in out.items() if k!="samples"})
    print(out["samples"][500])
