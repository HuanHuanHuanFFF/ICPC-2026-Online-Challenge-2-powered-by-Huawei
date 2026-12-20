"""Only the explicit small-count chain tables, indexed by the desired theorem row."""
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
from fractions import Fraction as F

HERE=Path(__file__).resolve().parent
REF=(1,9,10,99,100,5506,5507,49867)
CORE=(0,11,22,33,44,55,67,78,89,98)
ORDER=CORE+tuple(i for i in range(99) if i not in CORE)
assert len(ORDER)==99


def shape(M):
    assert 1<=M<=49867
    if M<=9:
        return (138,),(125,),tuple(range(67,67+M)),(),0,0
    if M<=99:
        return (138,),(125,),ORDER[:M],(),0,0
    if M<5507:
        a=max(1,(M-123+891)//892)
        n=min(99,(M-a)//(9*a))
        t=M-a-9*a*n
        return tuple(range(138,138+a)),tuple(range(124,133)),ORDER[:n],tuple(range(9,9+t)),1,0
    n=min(99,(M-647)//486)
    t,e=divmod(M-647-486*n,9)
    return tuple(range(132,186)),tuple(range(124,133)),ORDER[:n]+(99,),tuple(range(9,9+t)),9,e


def budget(e):
    if e==0:
        return 748514921689
    x=249750+5*e
    return round(F(1500000*500000*x,500000-x))


def allowed(M):
    a,b,c,tail,n,e=shape(M)
    # Every retained crossing already occurs in the original short or main band.
    su=[set(),set(a+tail),{132},set(b),{122},{121}]+[set(c) for _ in range(45)]
    if n:
        su[2].add(9)
        su[3].update(range(1,n+1))
        su[4].add(1)
    for row in su[1:]:
        row.update((0,200))
    sy=[set() for _ in range(51)]
    sy[0].update(range(1,201))
    sy[50].update(range(1,201))
    sy[1].update(range(133,max(a)+1))
    sy[2].update(range(min(b)+1,133))
    sy[3].update(range(123,max(b)+1))
    sy[4].add(122)
    sy[5].update(range(min(c)+1,122))
    if n:
        sy[1].update(range(10,max(a)+1))
        sy[2].update(range(2,10))
        sy[3].update(range(2,n+1))
        sy[4].add(1)
    return su,sy


def data(M):
    rows=gzip.decompress((HERE/"stripe.in.gz").read_bytes()).decode().splitlines()
    rows[0]=f"500 1 {budget(shape(M)[-1])}"
    a=[row.split() for row in rows[501:1001]]
    b=[row.split() for row in rows[1001:1501]]
    def omit(job,pos):
        assert 1<=pos<250
        for x,y in ((pos,job),(job,pos+1)):
            a[x-1][y-1]="0.000"
            b[x-1][y-1]="1.000"
    su,sy=allowed(M)
    for i in range(1,51):
        for y in range(201):
            if y not in su[i]:
                omit(250+i,200+i-y)
    for k in range(51):
        for y in range(1,201):
            if y not in sy[k]:
                omit(501-y,201+k-y)
    rows[501:1501]=[" ".join(row) for row in a+b]
    return ("\n".join(rows)+"\n").encode()


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--m",type=int)
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    for m in (REF if args.m is None else (args.m,)):
        raw=data(m)
        file=HERE/f"thin-{m}.in.gz"
        if args.create and not file.exists():
            assert m in REF
            file.write_bytes(gzip.compress(raw,mtime=0))
        if m in REF:
            assert raw==gzip.decompress(file.read_bytes())
        print(m,sha256(raw).hexdigest())
