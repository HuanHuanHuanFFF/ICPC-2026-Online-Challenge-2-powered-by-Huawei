"""Three fixed contact patterns for the critical-price word, in four-word menus."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import argparse
import gzip
from unique import rows
from support import G0,W,H,L,D,N,P,Q,eta,beta,alpha,nexp


HERE=Path(__file__).resolve().parent
END=319835610552
TEST=((0,498000,14000000),(2,499000,14000000),(END,499000,16531701))


def range_at(extra,r):
    a=F(extra,D)
    lo,hi=nexp(eta*(1-a)+beta*(1-F(r,P)))
    assert lo*N//1==hi*N//1
    return int(G0+W*(alpha*a+(1-alpha)*F(r,P)))+1,lo*N//1-Q


def words(extra):
    assert extra in (0,2,END)
    Lw,Hw,Mw,_=rows()
    if extra==END:
        cold=[i for k in (1,2,3) for i in range(k,487,3) if i not in (1,3,5,13)]
        cold.insert(300,13)
        cold+=[5,3,1]
        Fv=[186]*3+[20]+[6]*10
        hot=dict(zip([486+i-f for i,f in enumerate(Fv,1)],[14,13,1,12,11,10,9,8,7,6,5,4,3,2],strict=True))
        it=iter(cold)
        Uw=[486+hot[j] if j in hot else next(it) for j in Lw]
    else:
        cold=[v for k in (3,1,2) for v in range(k,487,3)]
        order=[1,2,13,11,9,7,5,3,14,12,10,8,6,4]
        if extra:
            order[1],order[2]=order[2],order[1]
        Uw=cold+[486+i for i in order]
    return Lw,Hw,Mw,Uw


def build(extra,r,g):
    lo,hi=range_at(extra,r)
    assert lo<=g<=hi and 397562<=r<=498000+1000*(extra>0)
    a,b,c,u=(set(zip(q,q[1:])) for q in words(extra))
    assert a&b==a&c==b&c==set()
    assert a&u==({(487,488)} if extra==0 else set())
    assert b&u==({(494,493)} if extra==END else set())
    assert not c&u
    gain=[[0]*501 for _ in range(501)]
    risk=[[0]*501 for _ in range(501)]
    for contacts,x,y in ((a-u,G0,0),(b,49900000,P),(c,18130457,171466),
                         (u-a-b-c,g-100000*len(u&b),r-1000*len(u&b))):
        for i,j in sorted(contacts):
            gain[i][j]=min(100000,x)
            risk[i][j]=min(1000,y)
            x-=gain[i][j]
            y-=risk[i][j]
        assert x==y==0
    def dec(z):
        return f"{z//1000}.{z%1000:03d}"
    data=[f"500 1 {H}"]
    for i in range(1,501):
        o=50000*(i>=487)-87*(i==487)-2*(i==488)
        p=(10000 if i<=487 else 1)-(i in (1,3,5,13,487))
        data.append(f"{dec(12188+(i<=284))} {o} {p} 1")
    for table in (gain,risk):
        data.extend(" ".join(map(dec,row[1:])) for row in table[1:])
    data+=["0"]+["1 500"]*500
    return ("\n".join(data)+"\n").encode()


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    for case in TEST:
        raw=build(*case)
        path=HERE/f"menu-{case[0]}.in.gz"
        if args.create and not path.exists():
            path.write_bytes(gzip.compress(raw,mtime=0))
        assert gzip.decompress(path.read_bytes())==raw
        print(path.name,sha256(raw).hexdigest())
