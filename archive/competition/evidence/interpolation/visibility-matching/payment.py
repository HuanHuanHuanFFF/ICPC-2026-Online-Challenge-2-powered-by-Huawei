"""Local four-state payment check on a small fixed rational grid."""
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import json

HERE=Path(__file__).resolve().parent
unit=4
faces=[(0,(0,1,2,3))]+[(1,(i,i^j)) for j in (1,2) for i in range(4) if not i&j]+[(2,(i,)) for i in range(4)]


def minimum(w,x,y):
    return min(2*cost*unit+max((x^z).bit_count()*unit+max(-unit,w[z]-w[x])-w[y]+w[x] for z in face)
               for cost,face in faces if max(w[z] for z in face)<w[y]+unit)


def classify(w,x):
    rank=sorted(range(4),key=w.__getitem__)
    return "opposite" if rank[0]^rank[1]==3 else "adjacent"


def run():
    upper={}
    for a,b,c in product(range(-12,13),repeat=3):
        w=(0,a,b,c)
        if len(set(w))!=4 or any(abs(u-v)==unit for u in w for v in w):
            continue
        for y in (0,1,3):
            if -w[y]>=unit:
                continue
            f=minimum(w,0,y)
            g=minimum(tuple(-v for v in w),y,0)
            kind=(classify(w,0),y,("large" if w[y]>unit else "small"))
            if kind not in upper or upper[kind][0]<f+g:
                upper[kind]=(f+g,w,(f,g))
    return {"/".join(map(str,key)):list(row) for key,row in sorted(upper.items())}


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    out=run()
    data=(json.dumps(dict(unit=unit,upper=out),indent=2)+"\n").encode()
    result=HERE/"payment.json"
    if args.create and not result.exists():
        with result.open("xb") as f:f.write(data)
    assert result.read_bytes()==data
    print(out,sha256(data).hexdigest())
