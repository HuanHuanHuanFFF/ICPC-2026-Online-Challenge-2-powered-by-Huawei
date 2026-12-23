"""Fixed types at all four corners. Explicit examples at every native size."""
from pathlib import Path
from hashlib import sha256
import gzip
import json

HERE = Path(__file__).resolve().parent


def build(n):
    tasks = []

    def add(o,p,x=0,y=0,count=1):
        old = len(tasks)
        tasks.extend([[o,p,x,y]]*count)
        return list(range(old+1,old+1+count))

    a,b = [],[]
    if n%2:
        # Reverse orientation: x and y have opposite signs inside each rectangle.
        i = (n-3)//4
        j = (n-3)//2-i
        left = add(2,3*j+2)
        x = add(2,2,1,0,i)
        Y = add(2,3,0,-1,j)
        X = add(3,2,-1,0,i)
        y = add(2,2,0,1,j)
        pivot = add(i,j)
        right = add(2*i+2,2)
        b = left+x+Y+X+y+pivot+right
        a = right+Y+x+pivot+y+X+left
        gain = 2*i*j
    elif n%4==0:
        size = n//4-1
        for value,delta in ((2,1),(3,-1)):
            left = add(2,size*value+2)
            x = add(value,2,delta,0,size)
            y = add(2,value,0,delta,size)
            right = add(size*value+2,2)
            a += left+x+y+right
            b += right+y+x+left
        gain = 2*size*size
    else:
        u = (n-2)//4
        if n==6:
            units = 2
            groups = [(add(2,2,1),add(2,2,0,1))]
            tail = add(3,2,-1)+add(2,3,0,-1)
        elif n==10:
            units = 2
            groups = [(add(1,2,1,0,2),add(2,1,0,1,2))]
            for _ in range(2):
                groups.append((add(2,2,-1),add(2,2,0,-1)))
            tail = []
        else:
            units = 3*(u-1)
            x = add(2,2,1,0,u-1)+add(u-1,2,1)
            y = add(2,2,0,1,u-1)+add(2,u-1,0,1)
            X = add(3,2,-1,0,u-1)
            Y = add(2,3,0,-1,u-1)
            groups = [(x,y),(X,Y)]
            tail = add(u,2,-1)+add(2,u,0,-1)
        left = add(2,units+2)
        right = add(units+2,2)
        a = left+sum((x+y for x,y in groups),[])+right+tail
        b = right+sum((y+x for x,y in groups),[])+left+tail
        gain = sum(len(x)*len(y) for x,y in groups)

    assert len(tasks)==n
    def charge(w):
        c = rate = 0
        for i in reversed(w):
            o,p,_,_ = tasks[i-1]
            c += (1+rate)*o
            rate += p
        return c+rate
    twice = 2*(charge(a)-charge(b))+gain
    assert twice
    h,k = (a,b) if twice<0 else (b,a)
    risk = min(set(zip(h,h[1:]))-set(zip(k,k[1:])))
    return dict(n=n,tasks=tasks,A=a,B=b,budget=250*abs(twice),risk=risk)


def emit(row,dx,dy):
    n = row["n"]
    lines = [f"{n} 1 {row['budget']}"]
    for o,p,x,y in row["tasks"]:
        lines.append(f"50 {o+dx*x} {p+dy*y} 1")
    for i in range(n):
        lines.append(" ".join(["50"]*i+["0"]+["50"]*(n-1-i)))
    ri,rj = row["risk"]
    for i in range(1,n+1):
        words = ["0"]*n
        if i==ri:
            words[rj-1] = "1"
        lines.append(" ".join(words))
    lines += ["0"]+[f"1 {n}"]*n
    raw = ("\n".join(lines)+"\n").encode()
    path = HERE/f"case-{n}-{dx}{dy}.in.gz"
    path.write_bytes(gzip.compress(raw,mtime=0))
    return sha256(raw).hexdigest()


if __name__=="__main__":
    raw = bytearray()
    for n in range(6,501):
        row = build(n)
        if n in (6,7,10,14,500):
            row["input_sha256"] = {f"{i}{j}":emit(row,i,j) for i in (0,1) for j in (0,1)}
        raw.extend((json.dumps(row,separators=(",",":"))+"\n").encode())
    (HERE/"exchange.jsonl.gz").write_bytes(gzip.compress(raw,mtime=0))
    print(sha256(raw).hexdigest())
