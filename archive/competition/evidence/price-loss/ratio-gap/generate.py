"""Specified inputs and their four constant-state words. No search."""
from pathlib import Path
from hashlib import sha256
import gzip
import sys

HERE=Path(__file__).resolve().parent
FIXED={
    "A":((800,6200,43000),73000,173000,888,123014875853),
    "B":((800,14800,34400),73500,151200,410,123014893053),
    "C":((1,6749,43250),72950,175800,900,125012500000),
    "D":((1,10744,39255),34961,98295,821,123014931746),
    "E":((1,17956,32043),72950,150580,310,125012500000),
    "F":((1,22467,27532),72960,150508,129,125012500000),
}


def show(m):
    assert 0<=m<=100000
    return str(m//1000) if m%1000==0 else f"{m//1000}.{m%1000:03d}"


def diagram(tag):
    outputs,low,middle,mrisk,budget=FIXED[tag]
    n=500 if tag in "CDEF" else 499
    lines=[f"{n} 1 {budget}"]+["0 0 1 1"]*250+["0 0 10000 1"]*246
    lines.extend(f"0 {o} 1 1" for o in outputs)
    if n==500:
        lines.append("0 0 1 1")
    for layer in ((low,middle if tag=="D"else 199997,middle,199997),(0,2000,mrisk,1382 if tag=="D"else 0)):
        matrix=[["0"]*n for _ in range(n)]
        if n==500 and layer[0]:
            matrix[249][499]="100"
            for t in (497,498,499):
                for s in range(1,250):
                    matrix[s-1][t-1]=matrix[t-1][s]="100"
        for j,total in enumerate(layer):
            for i in range(1,247):
                g=total
                if layer[0]:
                    g+=j*((i==1)-(i==246))
                v=i+j
                task=250+i
                matrix[v-1][task-1]=show(g//2)
                matrix[task-1][v]=show(g-g//2)
        lines.extend(" ".join(row)for row in matrix)
    lines.append("247")
    lines.extend(f"{i} {i+1}"for i in range(251,496))
    lines.extend(["497 498","498 499"])
    lines.extend(f"{i} {i}"for i in range(1,500,2))
    lines.extend([f"1 {n}"]*249)
    if n==500:
        lines.append("500 500")
    return ("\n".join(lines)+"\n").encode("ascii")


def words(extra=False):
    out=[]
    for j in range(4):
        free=[*range(497,497+j),*range(251,497),*range(497+j,500)]
        order=[1]
        for k,x in enumerate(free,2):
            order.extend([x,k])
        if extra:
            order.append(500)
        out.append(" ".join(map(str,order)))
    return ("\n".join(out)+"\n").encode("ascii")


def compare(name,content):
    path=HERE/name
    if "--record" in sys.argv and not path.exists():
        with path.open("xb")as f:
            f.write(gzip.compress(content,mtime=0)if name.endswith(".gz")else content)
    actual=path.read_bytes()
    assert content==(gzip.decompress(actual)if name.endswith(".gz")else actual)
    print(name,sha256(content).hexdigest())


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification enabled")
    for tag in FIXED:
        compare(tag+".in.gz",diagram(tag))
    compare("words.txt",words())
    compare("words500.txt",words(True))
