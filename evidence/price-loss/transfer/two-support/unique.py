"""Explicit four native words with 120 transitions unique to the third supporter."""
from pathlib import Path
from hashlib import sha256
import gzip
import argparse

HERE=Path(__file__).resolve().parent


def rows():
    L=list(range(1,501))
    H=[486+i for i in (8,7,9,6,10,5,11,2,12,3,13,4,14,1)]+list(range(486,0,-1))
    U=[*range(1,90),*range(197,89,-1),*range(198,487,2),*range(199,486,2),*range(487,501)]
    cold=[*range(1,12,2),*range(198,487,2),*range(13,62,2),*range(199,254,2),
          *range(63,198,2),*range(2,197,2),*range(485,254,-2)]
    positions=(7,177,353,355,357,359,361,365,367,369,371,373,375,377)
    tasks=(1,2,8,7,9,6,10,5,11,12,3,13,4,14)
    hot=dict(zip(positions,tasks,strict=True))
    it=iter(cold)
    M=[486+hot[k] if k in hot else next(it) for k in range(1,501)]
    for word in (H,M,U):
        assert sorted(word)==L
    return L,H,M,U


def sample():
    l,h,m,u=[set(zip(q,q[1:])) for q in rows()]
    assert not (l&h or l&m or h&m)
    assert (len(u&l),len(u&h),len(u&m),len(u-l-h-m))==(101,107,171,120)
    gain=[[0]*501 for _ in range(501)]
    risk=[[0]*501 for _ in range(501)]
    for arcs,g,r in ((h,49900000,499000),(l-u,1498912,0),(m-u,18130457,466),
                     (m&u,0,171000),(u-l-h-m,22483,119562)):
        for a,b in sorted(arcs):
            gain[a][b]=min(100000,g)
            risk[a][b]=min(1000,r)
            g-=gain[a][b]
            r-=risk[a][b]
        assert g==r==0
    def dec(z):
        return f"{z//1000}.{z%1000:03d}"
    lines=["500 1 3408073460267"]
    for i in range(1,501):
        o=50000*(i>=487)-87*(i==487)-2*(i==488)
        p=(10000 if i<=487 else 1)-(i in (1,3,5,13,487))
        lines.append(f"{dec(12188+(i<=284))} {o} {p} 1")
    for a in (gain,risk):
        lines.extend(" ".join(map(dec,r[1:])) for r in a[1:])
    lines+=["0"]+["1 500"]*500
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    data=sample()
    file=HERE/"unique.in.gz"
    if args.create and not file.exists():
        file.write_bytes(gzip.compress(data,mtime=0))
    assert gzip.decompress(file.read_bytes())==data
    print(file.name,sha256(data).hexdigest())
