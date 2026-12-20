"""A family on the same physical words as the pinned three-support graph."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import gzip
import argparse
from support import L,H,P,N,Q,G0,W,eta,beta,alpha,nexp

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]/"chords"/"rigidity"
SOURCE="a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2"
S0=10242400
RATE=W*(1-alpha)/P
TEST=((397562,10722483),(397562,10722485),(434000,11993785),(436000,11614257),(436000,12066282))


def bounds(r):
    assert 397562<=r<=436000
    lo,hi=nexp(eta+beta*(1-F(r,P)))
    assert lo*N//1==hi*N//1
    return G0+int(RATE*r)+1,hi*N//1-Q


def prefix(n,r,S):
    if r>434000:
        return max(0,S-200000*(217-n)),2000*n
    return max(0,47200*n+min(0,S-S0),S-200000*(217-n)),(n*r+216)//217


def raw(r,g):
    lower,upper=bounds(r)
    assert lower<=g<=upper
    source=gzip.decompress((ROOT/"attain.in.gz").read_bytes())
    assert sha256(source).hexdigest()==SOURCE
    rows=source.splitlines()
    arcs=[line.split() for line in rows[501:1501]]
    def dec(u):
        return f"{u//1000}.{u%1000:03d}".encode()
    S=g-G0
    earlier=(0,0)
    for i in range(1,218):
        whole=prefix(i,r,S)
        vertex=2*(16+i)-15
        at=vertex-2
        for k,total in enumerate(whole):
            v=total-earlier[k]
            assert 0<=v<=(200000,2000)[k]
            arcs[500*k+at-2][vertex-1]=dec(v//2)
            arcs[500*k+vertex-1][at]=dec(v-v//2)
        earlier=whole
    assert whole==(S,min(r,434000))
    if r>434000:
        gate=r-434000
        # Y16=17 at physical position 451, the free index 233.
        arcs[500+450-1][17-1]=dec(gate//2)
        arcs[500+17-1][452-1]=dec(gate-gate//2)
    rows[501:1501]=[b" ".join(row) for row in arcs]
    return b"\n".join(rows)+b"\n"


def file(r,g):
    return HERE/f"third-{r}-{g}.in.gz"


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    for r,g in TEST:
        data=raw(r,g)
        path=file(r,g)
        if args.create and not path.exists():
            path.write_bytes(gzip.compress(data,mtime=0))
        assert gzip.decompress(path.read_bytes())==data
        print(path.name,sha256(data).hexdigest())
