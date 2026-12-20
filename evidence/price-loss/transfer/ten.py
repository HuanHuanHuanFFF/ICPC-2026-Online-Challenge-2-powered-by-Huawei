"""Four extra Y outputs separate equal-gain words without a big carry in the fee."""
import argparse
import gzip
from hashlib import sha256
from pathlib import Path

HERE=Path(__file__).resolve().parent
BUDGET={"peak":(627799720318110,58081),"both":(631111778173035,58082)}
K=(98,98,98,98,97)
DELTA=(1,0,0,0,-1)
MARKS=(1,98,103,200)


def parameters():
    # Position zero is padding for the 1-based job names.
    a,o,d=[0],[0],[0]
    for s,(k,e) in enumerate(zip(K,DELTA)):
        weights=[5]+[70]*6+[5*k-420]
        output=[(3000+e)*(w//5) for w in weights]
        price=round(sum(output[1:])/300)
        priced=[22 if s!=4 else 28]+[price//7+(t<price%7) for t in range(7)]
        if s!=4:
            weights+=[5,0]
            output+=[3000+e,0]
            priced+=[4,6]
        else:
            weights+=[4,1]
            output+=[2399,600]
            priced+=[2,2]
        a+=weights
        o+=output
        d+=priced
    return a,o,d


def make(B,j):
    a,o,d=parameters()
    jobs=[(0,1)]*250+[(o[i],d[i]-1) for i in range(1,51)]
    jobs+=[(300*(y in MARKS),4199+(y in MARKS)) for y in range(200,0,-1)]
    edge=[(i,i+1) for i in range(251,500) if i!=300]
    gate=[(2*i,2*i) for i in range(1,251)]+[(1,500)]*250
    g=[[0]*501 for _ in range(501)]
    r=[[0]*501 for _ in range(501)]
    def pair(job,k,v,ok):
        assert 0<=v<=1000*(1+(k>1))
        out=min(1000,v)
        g[job][k]=100*out if ok else 0
        r[job][k]=out if ok else 1000
        if k>1:
            g[k-1][job]=100*(v-out) if ok else 0
            r[k-1][job]=v-out if ok else 1000
    rate=[0,5]+[10]*40+[12]*6+[13,4,1]
    for i in range(1,51):
        for y in range(201):
            val=rate[i]*y
            if i>=42 and y>=97:
                val+=200*(10-rate[i])
            pair(250+i,i+200-y,val,i not in (10,20,30,40) or y in (0,200))
    for j0 in range(1,201):
        for i in range(51):
            val=sum(a[:i+1])-sum(rate[:i+1])
            allowed=i%10 in (0,1,8,9) and (i!=49 or j0==1)
            pair(300+j0,j0+i,val,allowed)
    def dec(z):
        return f"{z//1000}.{z%1000:03d}"
    lines=[f"500 1 {B}"]+[f"{dec(j)} {u} {v} 1" for u,v in jobs]
    for matrix in (g,r):
        lines.extend(" ".join(map(dec,row[1:])) for row in matrix[1:])
    lines+=[str(len(edge))]+[f"{u} {v}" for u,v in edge+gate]
    return ("\n".join(lines)+"\n").encode()


if __name__=="__main__":
    cli=argparse.ArgumentParser()
    cli.add_argument("--create",action="store_true")
    args=cli.parse_args()
    for name,pair in BUDGET.items():
        raw=make(*pair)
        path=HERE/("ten-"+name+".in.gz")
        if args.create and not path.exists():
            path.write_bytes(gzip.compress(raw,mtime=0))
        assert gzip.decompress(path.read_bytes())==raw
        print(path.name,sha256(raw).hexdigest())
