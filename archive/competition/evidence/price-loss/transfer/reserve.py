"""Fixed receiver words using a 20-task run between unmoved markers."""
from pathlib import Path
from hashlib import sha256
import argparse
import gzip

HERE=Path(__file__).resolve().parent
INPUT={
    "peak":(999999142328178,58081,446002),
    "both":(999999955303519,58082,443579),
    "sharp":(999999203840266,58082,453660),
    "wide":(3318382968659,15657,699993)
}
REGULAR=[22+21*a+t for a in range(12) for t in range(20)]


def risks(code):
    yield 0
    if code=="wide":
        yield from range(2,249755,2)
    else:
        yield from range(4,499000,5)
    yield 499000


def word(code,r):
    wide=code=="wide"
    m=486 if wide else 490 if code=="sharp" else 491
    high=r==499000 or (not wide and r>249500)
    changed=set()
    if 0<r<499000:
        count,v=divmod(499000-r if high else r,1040)
        changed.update(REGULAR[:count])
        if wide:
            if v>=1024:
                changed.add(19)
                v-=16
            v,mod=divmod(v,2)
            assert 0<=v<512 and not mod
            changed.update(1+2*j for j in range(9) if (v>>j)&1)
        else:
            changed.add(3 if high else 1)
            v,mod=divmod(v-(1 if high else 4),5)
            assert 0<=v<208 and not mod
            changed.update(5+2*j for j in range(8) if (v>>j)&1)
    emit=list(range(m+1,501))
    if high:
        if wide:
            emit=emit[:7][::-1]+emit[7:][::-1]
        else:
            emit=emit[:1]+emit[1:3][::-1]+emit[3:][::-1]
    if 0<r<499000:
        if code=="sharp":
            emit=emit[1:3]+emit[:1]+emit[3:]
        else:
            k=7 if wide else 3
            emit[k-1],emit[k]=emit[k],emit[k-1]
    early=[x for x in range(1,m+1) if (x in changed)==high]
    late=[x for x in range(m,0,-1) if (x in changed)!=high]
    return tuple(early+emit+late)


def make(code):
    B,j,E=INPUT[code]
    wide=code=="wide"
    m=486 if wide else 490 if code=="sharp" else 491
    rate=95 if wide else 88 if code=="sharp" else 90
    small=[2<<t for t in range(9)]+[16] if wide else [4,1]+[5<<t for t in range(8)]
    price={q:rate*1040//10 for q in REGULAR}
    for i,w in enumerate(small):
        price[1+2*i]=rate*w//10
    if code=="sharp":
        price[3]=9
    left=rate*499000//10-sum(price.values())
    remaining=[x for x in range(1,m+1) if x not in price]
    for i,x in enumerate(remaining):
        price[x]=left//len(remaining)+(i<left%len(remaining))
    opens=[49999]*7+[50000]*7 if wide else [E-399998,49999,49999]+[50000]*6
    if code=="sharp":
        opens=[4308,49676,49676]+[50000]*7
    jobs=[(0,price[x]) for x in range(1,m+1)]+[(e,1) for e in opens]
    assert sum(opens)==E and len(jobs)==500
    r=[[0]*501 for _ in range(501)]
    for i in range(1,501):
        for k in range(1,min(i,m+1)):
            r[i][k]=1000
    for j0,w in enumerate(small):
        x=1+2*j0
        for b in range(x+2,501):
            r[b][x]=w
            r[x][b]=1000-w
    for t in range(12):
        x=21+21*t
        for h in range(1,21):
            r[x][x+h+1]=40*h
            r[x+h+1][x]=1000-40*h
    for val in ([499000] if wide else [498999,499000]):
        q=word(code,val)
        for a,b in zip(q,q[1:]):
            if min(a,b)>m:
                r[a][b]=1000
    def dec(z):
        return f"{z//1000}.{z%1000:03d}"
    data=[f"500 1 {B}"]+[f"{dec(j)} {o} {p} 1" for o,p in jobs]
    for unit in (100,1):
        txt=[dec(z*unit) for z in range(1001)]
        data.extend(" ".join(txt[z] for z in row[1:]) for row in r[1:])
    data+=["0"]+["1 500"]*500
    return ("\n".join(data)+"\n").encode()


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    for code in INPUT:
        raw=make(code)
        path=HERE/f"reserve-{code}.in.gz"
        if args.create and not path.exists():
            path.write_bytes(gzip.compress(raw,mtime=0))
        assert gzip.decompress(path.read_bytes())==raw
        print(code,sha256(raw).hexdigest())
