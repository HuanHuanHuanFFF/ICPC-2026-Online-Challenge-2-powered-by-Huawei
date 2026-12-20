"""Deterministic receiver panels, each with the same specified list of words."""
from pathlib import Path
from hashlib import sha256
import argparse
import gzip

HERE=Path(__file__).resolve().parent
ALPHA=5*499995
CAPS={
    "peak":622810574302827,
    "both":626213115554242,
    "both_safe":ALPHA*500000*499003//997,
    "wide":1247512394233,
}


def sequence(tick):
    """Return one predeclared word for a risk level, numbered from 1."""
    high=tick>249500
    active=set()
    if high:
        active=set(range(1,491))
    if 0<tick<499000:
        amount=499000-tick if high else tick
        whole,part=divmod(amount,1000)
        digit,r=divmod(part-(2 if high else 3),5)
        if r or not 0<=digit<200:
            raise ValueError("not a specified row")
        changed={19 if high else 1}
        for i in range(8):
            if digit>>i & 1:
                changed.add((21 if high else 3)+2*i)
        changed.update(range(55,55+whole))
        active.symmetric_difference_update(changed)
    emit=list(range(491,501))
    if high:
        emit=emit[:5][::-1]+emit[5:][::-1]
    if 0<tick<499000:
        emit[4],emit[5]=emit[5],emit[4]
    return tuple([x for x in range(1,491) if x not in active]+emit+sorted(active,reverse=True))


def rows():
    yield 0
    yield from range(3,499000,5)
    yield 499000


def fixture(B,j):
    assert 1<=B<=10**15 and 0<=j<=100000
    tasks=[None]+[(0,5000)]*490+[(49999,1)]*5+[(50000,1)]*5
    first,second={},{}
    for start,unit,group in ((1,3,first),(19,2,second)):
        for pair,w in enumerate([unit]+[5<<v for v in range(8)]):
            a=start+2*pair
            group[a]=w
            tasks[a],tasks[a+1]=(0,5*w),(0,5*(2000-w))
    for a in range(37,55):
        tasks[a]=0,7500
    r=[[0]*501 for _ in range(501)]
    for a in range(1,501):
        for b in range(1,501):
            if b<=490 and a>b:
                r[a][b]=first[b] if b in first and a!=b+1 else 1000
            elif a in second and b>a+1:
                r[a][b]=1000-second[a]
    emitter_edges=set()
    for tick in (498998,499000):
        q=sequence(tick)
        emitter_edges.update((u,v) for u,v in zip(q,q[1:]) if min(u,v)>=491)
    for u,v in emitter_edges:
        r[u][v]=1000

    def dec(v):
        return f"{v//1000}.{v%1000:03d}"
    data=[f"500 1 {B}"]+[f"{dec(j)} {o} {p} 1"for o,p in tasks[1:]]
    for unit in (100,1):
        text=[dec(q*unit)for q in range(1001)]
        data+=[" ".join(text[v] for v in row[1:])for row in r[1:]]
    data+=["0"]+["1 500"]*500
    return ("\n".join(data)+"\n").encode()


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--create",action="store_true")
    args=parser.parse_args()
    data=fixture(CAPS["peak"],58081)
    file=HERE/"receivers.in.gz"
    if args.create and not file.exists():
        with file.open("xb") as f:
            f.write(gzip.compress(data,mtime=0))
    assert data==gzip.decompress(file.read_bytes())
    print(file.name,sha256(data).hexdigest())
