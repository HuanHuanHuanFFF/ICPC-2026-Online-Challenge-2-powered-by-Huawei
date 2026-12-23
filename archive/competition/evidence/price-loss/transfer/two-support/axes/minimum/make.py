"""Physical 500-task construction. Read the fixed integer signal labels."""
from frame import labels,rails,at,HERE,FIXED
from hashlib import sha256
import gzip
import argparse


def make():
    words=labels()
    windows,edges=rails()
    high=set(zip(words[1],words[1][1:]))
    sign={q:(100000,1000) for q in high}
    for line in (HERE/"edge.tsv").read_text(encoding="ascii").splitlines():
        u,v,g,r=map(int,line.split())
        assert 1<=u<=500 and 1<=v<=500 and u!=v and (u,v) not in sign
        assert 0<=g<=100000 and 0<=r<=1000
        sign[u,v]=g,r
    assert set(sign)==set().union(*(set(zip(w,w[1:]))for w in words))
    def fmt(a):
        return f"{a//1000}.{a%1000:03d}"
    lines=["500 1 3408073460267"]
    for i in range(1,501):
        p,o=at(i)
        lines.append(f"{fmt(12188+(i<=284))} {o} {p} 1")
    for k in range(2):
        for i in range(1,501):
            lines.append(" ".join(fmt(0 if i==j else sign.get((i,j),(0,1000))[k]) for j in range(1,501)))
    lines.append(str(len(edges)))
    for u,v in edges+windows[1:]:
        lines.append(f"{u} {v}")
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    raw=make()
    path=HERE/"edge.in.gz"
    if args.create and not path.exists():
        path.write_bytes(gzip.compress(raw,mtime=0))
    assert raw==gzip.decompress(path.read_bytes())
    print(path.name,sha256(raw).hexdigest())
