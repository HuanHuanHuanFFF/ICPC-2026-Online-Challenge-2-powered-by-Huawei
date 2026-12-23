"""One fixed CF2291A input with four-marker windows. No route search."""
import argparse
import gzip
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
B = 153_845_353_846_153
WEIGHTS = (2,5,10,20,40,80,160,320,640,1280)
BONUS = (1,1,1,1,1,1,1,1,2,5)


def milli(a):
    return f"{a//1000}.{a%1000:03}"


def fixture(quality=58082):
    assert type(quality) is int and 0<=quality<=100000
    starts = list(range(1,121,3))+list(range(121,501,2))
    jobs, windows, edges = {}, {}, {}
    charge = [1000]*230

    def put(a,b,v):
        assert a!=b and (a,b) not in edges and 0<=v<=1000
        edges[a,b]=v

    for a in starts:
        put(a,a+1,0)
        put(a+1,a,1000)
        windows[a]=windows[a+1]=(a,a+1)

    for group,(w,e) in enumerate(zip(WEIGHTS,BONUS)):
        begin = 12*group+3
        markers = [begin+3*j for j in range(4)]
        for label,output in zip(markers,(0,e,8*w,8*w+e)):
            jobs[label]=(output,1)
            windows[label]=(begin,begin+9)
        h=(3*w+3)//4
        parts=(1,0,1,2) if group==0 else (h,w-h,w-h,h)
        for i,a in enumerate(parts):
            j = 4*group+i
            left,right = a//2,a-a//2
            charge[j] += 1000-left
            charge[j+1] += 1000-right
            for index,label in enumerate(markers):
                color = int((index-i)%4 >= 2)
                crossed = (index<2)!=(i<2)
                put(starts[j]+1-color,label,(1000-left)*color+left*crossed)
                put(label,starts[j+1]+color,(1000-right)*color+right*crossed)

    for i in range(40,229):
        charge[i]+=5
        charge[i+1]+=995
        for left,right in ((0,0),(1,1),(0,1) if i==40 else (1,0)):
            tick = 5*left+995*right-3*(i==40 and left!=right)
            put(starts[i]+1-left, starts[i+1]+right, tick)

    for i,a in enumerate(starts):
        change = 1600*charge[i]+40*(i==41)-40*(i==229)
        y=(change+97)//98
        x=98*y-change
        assert 0<=x<=50000 and 0<=y<=50000
        jobs[a],jobs[a+1]=(x,98),(y,1)

    data=[f"500 1 {B}"]
    for i in range(1,501):
        o,p=jobs[i]
        data.append(f"{milli(quality)} {o} {p} 1")
    for is_gain in (True,False):
        for i in range(1,501):
            row=["0" if is_gain else "1"]*500
            row[i-1]="0"
            for j in range(1,501):
                if (i,j) in edges:
                    row[j-1]=milli((100 if is_gain else 1)*edges[i,j])
            data.append(" ".join(row))
    data.append("0")
    data.extend(f"{windows[i][0]} {windows[i][1]}" for i in range(1,501))
    return ("\n".join(data)+"\n").encode("ascii")


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--create",action="store_true")
    args=parser.parse_args()
    raw=fixture()
    file=HERE/"markers.in.gz"
    if args.create and not file.exists():
        with file.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    assert gzip.decompress(file.read_bytes())==raw
    print(file.name,sha256(raw).hexdigest())
