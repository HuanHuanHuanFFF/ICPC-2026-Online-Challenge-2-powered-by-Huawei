"""A specified 50-by-200 rectangle in the native scoring domain."""
import gzip
from hashlib import sha256
from pathlib import Path
import argparse
HERE=Path(__file__).resolve().parent
S=150
A=(0,45,0,5,5,10)+(10,)*38+(52,)+(333,)*6
U=(0,)*45+(1,)*5+(0,)
B=748514921689
J=15657
assert len(A)==len(U)==51 and sum(A)==2495 and sum(U)==5


def vectors():
    yield (0,)*50
    for a in range(9,186):
        for b in range(1,10):
            yield a,9,b,1,*([0]*46)
    for c in range(121):
        for a in range(132,186):
            for b in range(124,133):
                yield a,132,b,122,121,*([c]*45)
    yield (200,)*50


def word(u):
    ys=iter(range(301,501))
    xs=iter((i+200-v,i+250) for i,v in enumerate(u,1))
    at,task=next(xs)
    out=[]
    for j in range(1,251):
        out.append(j)
        if j==at:
            out.append(task)
            at,task=next(xs,(-1,None))
        else:
            out.append(next(ys))
    return tuple(out)


def make():
    tasks=[(0,1)]*250+[(a*S+(i==4)-(i==5),1) for i,a in enumerate(A[1:],1)]+[(0,9999)]*200
    windows=[(2*i-1,2*i-1) for i in range(1,251)]+[(1,500)]*250
    locks=[(i,i+1) for i in range(251,500) if i!=300]
    # Closed list of allowed coordinates, expressed as four boxes.
    allowed=set()
    spans=[
        [(0,0)]*50,[(200,200)]*50,
        [(9,185),(9,9),(1,9),(1,1)]+[(0,0)]*46,
        [(132,185),(132,132),(124,132),(122,122),(121,121)]+[(0,120)]*45
    ]
    for box in spans:
        for i,(lo,hi) in enumerate(box,1):
            for y in range(lo,hi+1):
                allowed.add((250+i,i+200-y))
        box=[(200,200)]+box+[(0,0)]
        for k in range(51):
            if 5<k<50:
                continue
            for y in range(box[k+1][0]+1,box[k][1]+1):
                allowed.add((501-y,201-y+k))
    gain=[[0]*501 for _ in range(501)]
    risk=[[0]*501 for _ in range(501)]
    def set_pair(t,pos,e):
        assert 0<=e<=1000*(1+(pos<250))
        good=(t,pos) in allowed
        for (x,y),amount in zip(((pos,t),(t,pos+1)),(min(e,1000),max(0,e-1000))):
            if x==t and pos==250:
                continue
            gain[x][y]=100*amount if good else 0
            risk[x][y]=amount if good else 1000
    for i in range(1,51):
        for y in range(201):
            e=10*y+(200-y)*U[i]*(y>0)
            set_pair(250+i,i+200-y,e)
    for k in range(51):
        for y in range(1,201):
            e=sum(A[:k+1])-10*k+(1-200*(y==1))*sum(U[:k+1])
            set_pair(501-y,201-y+k,e)
    def dec(a):
        return f"{a//1000}.{a%1000:03d}"
    data=[f"500 1 {B}"]+[f"{dec(J)} {o} {p} 1" for o,p in tasks]
    for t in (gain,risk):
        data.extend(" ".join(map(dec,row[1:])) for row in t[1:])
    data+=[str(len(locks))]+[f"{i} {j}" for i,j in locks+windows]
    return ("\n".join(data)+"\n").encode()


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    raw=make()
    file=HERE/"stripe.in.gz"
    if args.create and not file.exists():
        file.write_bytes(gzip.compress(raw,mtime=0))
    assert gzip.decompress(file.read_bytes())==raw
    print(sha256(raw).hexdigest())
