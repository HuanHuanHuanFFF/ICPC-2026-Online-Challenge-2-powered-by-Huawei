"""Fixed CF2291A tail fixture. No candidate search or external input."""
from hashlib import sha256
import gzip
from pathlib import Path

BASE = Path(__file__).resolve().parent
N, M, R = 500, 243, 14
Z = list(range(2, 487, 2))
X = list(range(487, 501))
A = list(range(1, 486, 2))
fold = [i for j in range(7) for i in (1+j, 14-j)]
F = Z[:229]+[Z[228+i] for i in fold]


def physical(v):
    assert len(v)==257
    return [j for t in zip(A,v[:M]) for j in t]+v[M:]


low = physical(Z+X)
high = physical(X+F)
mid = physical(F[:157]+X+F[157:])
p = {i:10000 for i in Z+A}
p.update({i:1 for i in X+A[:5]})
p.update({A[5]:72, A[158]:9996, A[179]:3241})
o = {v:50000*int(v in X) for v in high}
prices = [p[v] for v in A]
gains = {(l,h):(100000,1000) for l,h in zip(high,high[1:])}
gains[Z[-1],X[0]] = (13314,0)
gains[A[157],X[0]] = (8739,0)
gains[A[163],X[6]] = (46800,468)
for i in range(7,14):
    gains[A[157+i],X[i]] = gains[X[i],A[158+i]] = (100000,1000)
assert len(gains)==516
edges = list(zip(X,X[1:]))+list(zip(Z[:228],Z[1:229]))+[(Z[228],x) for x in Z[229:]]
QUALITY = 7812944


def readouts(w):
    c, length = 0,1
    for v in w:
        c += length*p[v]+o[v]
        length += o[v]
    g,h = map(sum,zip(*(gains.get(e,(0,0)) for e in zip(w,w[1:]))))
    return c,g,h


def data():
    def milli(v):
        return f"{v//1000}.{v%1000:03d}" if v else "0"
    lines = [f"{N} 1 {readouts(high)[0]}"]
    for i in low:
        q = QUALITY//N + (i<=QUALITY%N)
        lines.append(f"{milli(q)} {o[i]} {p[i]} 1")
    for h in range(2):
        for i in low:
            lines.append(' '.join(milli(gains.get((i,j),(0,0))[h]) for j in low))
    lines.append(str(len(edges)))
    lines.extend(f"{i} {j}" for i,j in edges)
    lines.extend(f"{i} {i}" if i in A else f"{i if i in Z else 1} 500" for i in low)
    return ('\n'.join(lines)+'\n').encode('ascii')


if __name__=="__main__":
    raw = data()
    fp = BASE/'tail.in.gz'
    if not fp.exists():
        fp.write_bytes(gzip.compress(raw,mtime=0))
    assert gzip.decompress(fp.read_bytes())==raw
    print(sha256(raw).hexdigest())
    for w in (low,high,mid):
        print(readouts(w))
