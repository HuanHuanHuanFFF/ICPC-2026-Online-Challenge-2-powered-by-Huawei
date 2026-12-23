"""Fixed 500-job graph. Vary only the common base quality, in milli-units."""
import argparse
import gzip
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
STATES = ("low","high","00","01","10","11")


def cells():
    for i in range(11):
        remaining = 5 << i
        while remaining:
            payment = min(remaining,1000)
            yield 17 if i==0 else 9, i, payment
            remaining -= payment
    for i in range(11,16):
        q,r = divmod(5 << i,1000)
        yield q+1,i,r


def coordinates(state,bit):
    if state=="low":
        return 0,0,0
    if state=="high":
        return 1,1,0
    band,value = map(int,state)
    return band,value,1+(value if bit<=10 else band)


def text(milli):
    return f"{milli//1000}.{milli%1000:03d}" if milli%1000 else str(milli//1000)


def graph(j=58082,equal=False):
    if not 0 <= j <= 100000:
        raise ValueError("quality grid")
    # Unspecified directed edges are costly in risk and give no gain.
    edges = {}
    def place(u,v,risk,toll=0):
        gain = 100*risk-toll
        assert 1<=u<=500 and 1<=v<=500 and u!=v and (u,v) not in edges
        assert 0<=risk<=1000 and 0<=gain<=100000
        edges[u,v] = gain,risk

    windows = [(1,1)]
    previous = {}
    last_bit = None
    for width,bit,amount in cells():
        left = len(windows)+1
        right = left+width-1
        windows.extend([(left,right)]*width)
        for u in range(left,right+1):
            v = left if u==right else u+1
            place(u,v,0)
            place(v,u,1000)
        following = {}
        for state in STATES:
            band,value,index = coordinates(state,bit)
            backwards = band if bit<=10 else value
            if equal and not previous and backwards and index<2:
                index = 1-index
            first = left+3*index+(1-backwards)
            tail = left+3*index+backwards
            following[state] = (tail,amount*value+(1000-amount)*band)
            if not previous:
                risk = {"low":0,"high":1000}.get(state,998 if band else 5)
                place(1,first,risk,int(index!=0 and not equal))
            for origin,(u,risk) in previous.items():
                if (origin==state or
                    (index and origin[0]==state[0] and last_bit!=bit)):
                    place(u,first,risk)
        previous,last_bit = following,bit
    assert len(windows)==499
    windows.append((500,500))
    for u,risk in previous.values():
        place(u,500,risk)
    jobs = [int(equal and 2<=i<=18 and i not in (3,4,5)) for i in range(1,501)]
    lines = ["500 1 1000000000000000"]+[f"{text(j)} {o} 1 1" for o in jobs]
    for channel,default in enumerate(("0","1")):
        for i in range(1,501):
            row = [default]*500
            row[i-1] = "0"
            for k in range(1,501):
                if (i,k) in edges:
                    row[k-1] = text(edges[i,k][channel])
            lines.append(" ".join(row))
    lines.append("0")
    lines.extend(f"{a} {b}" for a,b in windows)
    return ("\n".join(lines)+"\n").encode("ascii")


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--create",action="store_true")
    parser.add_argument("--equal",action="store_true")
    args=parser.parse_args()
    p=HERE/("equal.in.gz" if args.equal else "rotations.in.gz")
    data=graph(equal=args.equal)
    if args.create and not p.exists():
        with p.open("xb") as f:
            f.write(gzip.compress(data,mtime=0))
    assert gzip.decompress(p.read_bytes())==data
    print(p.name,sha256(data).hexdigest())
