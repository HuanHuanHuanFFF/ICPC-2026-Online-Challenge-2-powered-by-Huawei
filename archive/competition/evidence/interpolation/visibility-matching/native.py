"""Two nonzero contacts. Only the predeclared parameter family is rendered."""
from hashlib import sha256
from pathlib import Path
import argparse
import gzip

HOME=Path(__file__).resolve().parent
DATA=HOME/"inputs"
EXAMPLES=((7,4),(8,4),(9,5),(10,5),(249,125),(250,125),(250,64),(250,4))


def fixed(m):
    return str(m//1000) if m%1000==0 else f"{m//1000}.{m%1000:03d}"


def render(k,d):
    assert 4<=d and 2*d-1<=k<=250
    J=k-d+2
    Q=50000000-400*J-100*(2*d-1)
    lines=["500 1 1000000000000000"]
    for i in range(500):
        q=Q//500+int(i<Q%500)
        lines.append(f"{fixed(q)} 0 1 1")
    for amount in (400,4):
        mat=[[0]*500 for _ in range(500)]
        for i in range(k):
            mat[2*i+1][2*i]=amount
        for x in (0,1):
            for y in (0,1):
                if x*y==0:
                    mat[1-x][2+y]=amount*J
                else:
                    mat[5-x][6+y]=amount//4
        lines.extend(" ".join(map(fixed,row)) for row in mat)
    lines.append("0")
    for i in range(500):
        lines.append(f"{i//2*2+1} {i//2*2+2}" if i<2*k else f"{i+1} {i+1}")
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    if args.create:
        DATA.mkdir(exist_ok=True)
    for k,d in EXAMPLES:
        raw=render(k,d)
        f=DATA/f"matching-{k}-{d}.in.gz"
        if args.create and not f.exists():
            with f.open("xb") as out:
                out.write(gzip.compress(raw,mtime=0))
        assert raw==gzip.decompress(f.read_bytes())
        print(k,d,sha256(raw).hexdigest())
