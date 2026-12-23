"""Explicit CF2291A matrices and disjoint position windows, no search."""
from pathlib import Path
import argparse
import gzip
import hashlib
from fractions import Fraction as F
from itertools import accumulate

CASES = {"separated":167, "adjacent":250, "three":83, "charge":167}
TRIALS = (10000,30000,36000,40000,45000,48000,50000,50400,60000,120000)
HERE = Path(__file__).resolve().parent


def prices(delta):
    """Explicit table of descending divisors and integer multiplicities."""
    p = [v for v in range(1,10001) if delta%v == 0 and delta//v <= 50000]
    mass = [F(v,u+v+2)-F(v,v+w+2) for u,v,w in zip([0]+p,p,p[1:])]
    mass.append(F(p[-1],p[-2]+p[-1]+2))
    total = sum(mass)
    cut = [round(167*t/total) for t in accumulate(mass)]
    return [v for v,i,j in zip(p,[0]+cut,cut) for _ in range(j-i)][::-1]


def inputs(kind, pairs):
    widths = [2]*pairs
    if kind == "three":
        if pairs != 83:
            raise ValueError("fixed three-factor chart")
        widths[1:1] = [130,120]
    gaps = int(kind != "adjacent")
    n = sum(widths)+gaps*(len(widths)-1)
    windows = [(i,i) for i in range(n+1)]
    jobs = [0]*(n+1)
    pin = [1]*(n+1)
    gain = [["100" if i!=j else "0" for j in range(n+1)] for i in range(n+1)]
    risk = [["0"]*(n+1) for _ in range(n+1)]
    start = 1
    for width in widths:
        end = start+width-1
        for i in range(start,end+1):
            windows[i] = start,end
        if width == 2:
            jobs[end] = 1
            if kind in ("separated","adjacent"):
                gain[end][start] = "99.999"
                risk[end][start] = "0.001"
        else:
            # Only the reversed long block and its contacts differ from the natural word.
            edges = [(start-1,end),(start,end+1)]+[(i,i-1) for i in range(start+1,end+1)]
            for u,v in edges:
                if width == 130:
                    gain[u][v] = "0"
                else:
                    risk[u][v] = "1"
        start = end+1+gaps
    delta = 30000 if kind=="charge" else 1
    if kind=="charge":
        for v,i in zip(prices(delta), range(1,n,3)):
            pin[i], jobs[i+1] = v,delta//v
    base = sum(pin[1:])+sum(o*(1+sum(pin[i+1:])) for i,o in enumerate(jobs) if o)
    body = [f"0 {o} {p} 1" for o,p in zip(jobs[1:],pin[1:])]
    for matrix in (gain,risk):
        body.extend(" ".join(r[1:]) for r in matrix[1:])
    body.append("0")
    body.extend(f"{l} {r}" for l,r in windows[1:])
    payload = ("\n".join(body)+"\n").encode("ascii")
    for label,extra in (("full",pairs*delta),("gate",((pairs-1)//2+1)*delta-1)):
        yield label, f"{n} 1 {base+extra}\n".encode("ascii")+payload


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--create", action="store_true", help="create missing fixtures only")
    args = parser.parse_args()
    for kind,k in CASES.items():
        for label,raw in inputs(kind,k):
            file = HERE / f"{kind}-{label}.in.gz"
            if args.create and not file.exists():
                with file.open("xb") as out:
                    out.write(gzip.compress(raw,mtime=0))
            if raw != gzip.decompress(file.read_bytes()):
                raise ValueError(file.name)
            print(file.name,hashlib.sha256(raw).hexdigest())
