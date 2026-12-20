"""Explicit same-input pairs realizing every integer in the declared interval."""
from pathlib import Path
import gzip
import hashlib
import json

HERE = Path(__file__).resolve().parent
D = 166
STOPS = ((1,2),(3,4),(5,6),(7,7),(8,9))


def native():
    n = 500
    lines = [f"{n} 1 247380000"] + ["50 2 2 1"]*n
    for i in range(n):
        lines.append(" ".join(["50"]*i + ["0"] + ["50"]*(n-i-1)))
    for i in range(1,n+1):
        row = ["0"]*n
        if i == 2*D+2:
            row[D+3-1] = "0.500"
        lines.append(" ".join(row))
    dag = [(i,499) for i in range(1,499)] + [(499,500)]
    dag += [(v+i,v+j) for v in (0,D,2*D) for i,j in STOPS if i!=j]
    lines.extend([str(len(dag))] + [f"{i} {j}" for i,j in dag])
    lines.extend(["1 498"]*498 + ["499 499","500 500"])
    return ("\n".join(lines)+"\n").encode()


def runs(lengths):
    blocks = []
    tail = 10
    for (i,j),s in zip(STOPS,lengths):
        if i==j:
            blocks.append([i])
            continue
        blocks.append([i]+list(range(tail,tail+s-2))+[j])
        tail += s-2
    assert tail==D+1
    return blocks


def pair(lengths):
    blocks = runs(lengths)
    for x,y in ((0,D),(D,0)):
        word = []
        for row in ((2*D,x),(x,y),(y,2*D)):
            for j,block in enumerate(blocks):
                word.extend(v+row[j%2] for v in block)
        yield word+[499,500]


def write(name,text):
    folder = HERE/"fixtures"
    folder.mkdir(exist_ok=True)
    (folder/name).write_bytes(gzip.compress(text,compresslevel=6,mtime=0))
    return hashlib.sha256(text).hexdigest()


if __name__ == "__main__":
    representatives = {}
    for a in range(2,81):
        for total in range(a+3,D-2-a):
            r = D-1-a-total
            for e in range(2,total-1):
                m = a*total+e
                representatives.setdefault(m,(r,a,total-e,1,e))
    assert set(representatives)==set(range(12,6722))
    raw = bytearray()
    for m in sorted(representatives):
        for word in pair(representatives[m]):
            raw.extend((" ".join(map(str,word))+"\n").encode("ascii"))
    meta = dict(input_sha256=write("spectrum500.in.gz",native()),
                words_sha256=write("spectrum500.words.gz",raw),
                count=len(representatives),first=min(representatives),last=max(representatives))
    (HERE/"spectrum.json").write_bytes((json.dumps(meta,indent=2)+"\n").encode())
    print(meta)
