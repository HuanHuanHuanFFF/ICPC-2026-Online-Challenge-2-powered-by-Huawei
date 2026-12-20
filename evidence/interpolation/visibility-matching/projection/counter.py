"""Physical four-switch test of the proposed small-mixed-difference substitution."""
from hashlib import sha256
from pathlib import Path
import argparse
import gzip


def material():
    rows=["500 1 1000000000000000","99.35 0 1 1"]+["100 0 1 1"]*499
    G=[["0"]*500 for _ in range(500)]
    R=[["0"]*500 for _ in range(500)]
    G[0][2],G[0][3]="0.5","0.499"
    R[1][0]="0.005"
    for j in (4,6):
        G[j+1][j]="0.4"
        R[j+1][j]="0.004"
    for table in G,R:
        rows.extend(" ".join(line) for line in table)
    rows.append("0")
    rows += [f"{j} {j+1}" for j in (1,3,5,7) for _ in range(2)]
    rows += [f"{i} {i}" for i in range(9,501)]
    return ("\n".join(rows)+"\n").encode("ascii")


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    blob=material()
    path=Path(__file__).with_name("counter.in.gz")
    if args.create and not path.exists():
        with path.open("xb") as stream:
            stream.write(gzip.compress(blob,mtime=0))
    assert gzip.decompress(path.read_bytes())==blob
    print(sha256(blob).hexdigest())
