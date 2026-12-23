"""Remove the saturation condition using a one-edge change. No search."""
import argparse
from dataclasses import replace
from fractions import Fraction as F
import gzip
import hashlib
import json

from audit import HERE, certify
import check_graph
from given_routes import Graph
from native_input import native_bytes


def bounds():
    M,N = 50_000_000,500_000
    # For a chord of slope >=100, every interior row loses at least one milli-unit.
    assert 500*220+49900000==M+10000
    assert 4*50*N == 10000**2
    # For the opposite slope: the quadratic discriminant is negative.
    assert 9999**2 - 2*(M-9999)==-1
    upper = (M-9999)*F(1000*499,500)/(N+F(1,2))
    assert 99779<upper<99780
    assert all((M-9999)*F(1000*(n-1),n)/(N+F(1,2))<=upper for n in range(2,501))
    return str(upper)


def changed(raw,kind):
    lines=raw.splitlines()
    channel, entries = ((1, [(501,b"99.999")]) if kind=="high" else
                        (2, [(501,b"0.099"),(1001,b"0.001")]))
    for row,val in entries:
        words=lines[row].split()
        words[channel]=val
        lines[row]=b" ".join(words)
    return b"\n".join(lines)+b"\n"


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--record",action="store_true")
    args=parser.parse_args()
    if not __debug__:
        raise RuntimeError("run without -O")
    original=gzip.decompress((HERE/"rotations.in.gz").read_bytes())
    _,g,literal = check_graph.audit()
    out={"interval_units_upper":bounds()}
    for kind,target in (("high",2),("low",3)):
        data=changed(original,kind)
        file=HERE/(kind+".in.gz")
        if args.record and not file.exists():
            with file.open("xb") as f:
                f.write(gzip.compress(data,mtime=0))
        assert gzip.decompress(file.read_bytes())==data
        assert native_bytes(data,tuple(range(1,501)))==(data,(0,0))
        a=Graph.parse(data)
        assert replace(a,G=g.G,R=g.R)==g
        differences = [(u,v) for u in range(1,501) for v in range(1,501)
                      if a.G[u][v]!=g.G[u][v] or a.R[u][v]!=g.R[u][v]]
        assert differences==[(1,target)] and literal(kind)[1]==target
        assert 100*a.R[1][target]-a.G[1][target]==1
        assert a.R[1][target]==(1000 if kind=="high" else 1)
        result=certify(a,literal,int(kind=="low"),int(kind=="high"))
        result.update(changed_edge=[1,target],input_sha256=hashlib.sha256(data).hexdigest())
        out[kind]=result
        print(kind,{k:v for k,v in result.items() if k!="examples"})
    report=(json.dumps(out,indent=2)+"\n").encode()
    path=HERE/"free.json"
    if args.record and not path.exists():
        with path.open("xb") as f:
            f.write(report)
    assert path.read_bytes()==report


if __name__=="__main__":
    main()
