"""Write explicit, typed, histogram-preserving examples. No permutation search."""
from hashlib import sha256
from pathlib import Path
import gzip
import json

HERE = Path(__file__).resolve().parent


def family(n):
    a = n//4
    b = n//2-a
    tasks = []
    def labels(size):
        return list(range(len(tasks)+1,len(tasks)+1+size))
    # Q in thousandths, O, p, q, x, y.
    X = labels(a)
    tasks.extend((50001+i,0,2,1,1,0) for i in range(a))
    Xdonor = labels(a)
    tasks.extend((50001+i,1,2,1,-1,0) for i in range(a))
    rates = [2]*b
    if n%2==0:
        rates[-1]=b-1
    Y = labels(b)
    tasks.extend((50001+a+i,0,p,1,0,1) for i,p in enumerate(rates))
    donors = labels(b)
    tasks.extend((50001+a+i,0,p+1,1,0,-1) for i,p in enumerate(rates))
    if n%2:
        w = labels(1)
        tasks.append((50001+a+b,0,b,1,0,0))
        A = donors+X+Y+w+Xdonor
        B = Y+w+X+donors+Xdonor
    else:
        A = donors[:-1]+X+Y+donors[-1:]+Xdonor
        B = Y+X+donors+Xdonor
    gap = a*(2*b-int(n%2==0))
    risk = min(set(zip(B,B[1:]))-set(zip(A,A[1:])))
    edges = [p for w in (X,Xdonor,Y,donors) for p in zip(w,w[1:])]
    windows = [(1,n-a)]*n
    for j,i in enumerate(Xdonor,n-a+1):
        windows[i-1] = (j,j)
    return dict(n=n,budget=250*gap,tasks=tasks,A=A,B=B,risk=risk,edges=edges,windows=windows)


def emit(data,corner):
    n = data["n"]
    lines = [f"{n} 1 {data['budget']}"]
    for q,o,p,h,x,y in data["tasks"]:
        lines.append(f"{q//1000}.{q%1000:03d} {o+int(corner[0])*x} {p+int(corner[1])*y} {h}")
    for i in range(n):
        lines.append(" ".join(["50"]*i+["0"]+["50"]*(n-i-1)))
    u,v = data["risk"]
    for i in range(1,n+1):
        row = ["0"]*n
        if i==u:
            row[v-1] = "1"
        lines.append(" ".join(row))
    lines.append(str(len(data["edges"])))
    lines.extend(f"{i} {j}" for i,j in data["edges"]+data["windows"])
    raw = ("\n".join(lines)+"\n").encode()
    (HERE/f"native-{n}-{corner}.in.gz").write_bytes(gzip.compress(raw,mtime=0))
    return sha256(raw).hexdigest()


if __name__=="__main__":
    output = bytearray()
    for n in range(5,501):
        row=family(n)
        if n in (5,6,10,499,500):
            row["input_sha256"] = {c:emit(row,c) for c in ("00","10","01","11")}
        output.extend((json.dumps(row,separators=(",",":"))+"\n").encode())
    (HERE/"cases.jsonl.gz").write_bytes(gzip.compress(output,mtime=0))
    print(sha256(output).hexdigest())
