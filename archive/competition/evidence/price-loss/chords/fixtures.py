"""Two explicit 500-task input families, plus small versions solely for exhaustive checking."""
import gzip
from hashlib import sha256
from pathlib import Path

HERE=Path(__file__).resolve().parent


def millidecimal(n):
    return f"{n//1000}.{n%1000:03d}"


def render(even,mini=False,variant=None):
    size = (9 if even else 8) if mini else 250
    n = 2*size
    slots = [2*i-int(not even) for i in range(1,size+1)]
    pins = [2*i-int(even) for i in range(1,size+1)]
    r = (3 if mini else 8) if even else size//2
    x,y = slots[:r],slots[r:]
    b = len(y)
    peak = 3 if mini else 86
    output = [0]*(n+1)
    price = [1]*(n+1)
    risk = [[0]*(n+1) for _ in range(n+1)]
    if even:
        total = 10000*n if mini else 7828362
        for v in x:
            output[v]=50000
        for i,v in enumerate(pins,1):
            if 2<=i<=b+1:
                price[v]=10000
        p = ([4000]*3+[10000]*3 if mini else
             [5744]*116+[5745]*40+[4881]*3+[4882]*75+[10000]*8)
        assert len(p)==b
        bonus=467
        if variant:
            assert not mini
            for i,h in enumerate(pins,1):
                price[h]=10000 if 9<=i<=243 else 1
            if variant=="token":
                p=[5971]*50+[5972]*106+[4886]*74+[4887]*4+[10000]*8
                price[pins[157]]=9995
                bonus=473
            elif variant=="tight":
                p=[5973]*114+[5974]*42+[4904]*46+[4905]*32+[10000]*8
                price[pins[163]]=8309
                output[x[0]]=49999
            else:
                raise ValueError(variant)
        for v,value in zip(y,p,strict=True):
            price[v]=value
        for i in range(1,n):
            risk[i][i+1]=1000
        risk[pins[size-peak-1]][x[-1]]=bonus
    else:
        total = 10000*n if mini else 7830315
        output[x[0]]=50000
        for j,v in enumerate(y,1):
            price[v]=7498 if j==1 else 9999
        for i in range(size):
            group = x if i<r else y
            for v in group:
                if i:
                    risk[pins[i-1]][v]=1000
                risk[v][pins[i]]=1000
    tokens,budget=1,0
    for v in range(1,n+1):
        budget += price[v]*tokens + output[v]
        tokens += output[v]
    if variant=="tight":
        assert budget==1497079200001
        budget=1497079289853
    lines=[f"{n} 1 {budget}"]
    for v in range(1,n+1):
        qual=total//n + int(v<=total%n)
        lines.append(f"{millidecimal(qual)} {output[v]} {price[v]} 1")
    for scale in (100,1):
        for v in range(1,n+1):
            lines.append(" ".join(millidecimal(scale*w) if w else "0" for w in risk[v][1:]))
    edges=list(zip(x,x[1:]))+list(zip(y,y[1:]))
    lines.append(str(len(edges)))
    lines += [f"{a} {b}" for a,b in edges]
    lines += [f"{v} {v}" if v in pins else f"1 {n}" for v in range(1,n+1)]
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__ == "__main__":
    for name in ("odd","even","token","tight"):
        data=render(name!="odd",variant=name if name in ("token","tight") else None)
        path=HERE/(name+".in.gz")
        if path.exists():
            assert gzip.decompress(path.read_bytes())==data
        else:
            with path.open("xb") as f:
                f.write(gzip.compress(data,mtime=0))
        print(name,sha256(data).hexdigest())
