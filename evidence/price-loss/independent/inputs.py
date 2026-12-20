"""Emit only the explicitly stated price-loss fixtures."""
from pathlib import Path
import argparse
import json
import sys

sys.dont_write_bytecode=True
ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parents[1]/"mosaic"))
from fixtures import stream

MAX_B=10**15


def certificate(n):
    table=json.loads((ROOT/"constant.json").read_text("ascii"))["classes"]
    return next(c for c in table if c["first"]<=n<=c["last"])


def pair_input(n,variable=False,close=False):
    assert 4<=n<=500
    budget=MAX_B
    agents={i:[0,0,1,1] for i in range(1,n+1)}
    windows={i:(i,i) for i in agents}
    edges={}
    # Position slots encode G,R by a state-independent part and at most
    # two additive contributions from the two active pairs.
    if variable:
        assert n>=8
        a,b=n-(4 if close else 5),n-1
        T,H,L,W=3000,1153,300000,115256 if close else 115254
        agents[a+1][1],agents[a][2]=(898 if close else 885),10000
        agents[b+1][1],agents[b][2]=50000,69 if close else 68
        budget=12555223 if close else 12374286
        initial=283827 if close else 283853
    else:
        T,m,side,L,W,X,U=certificate(n)["tuple"].values()
        H=T-m if side else m
        W=L-W if side else W
        a,b={4:(1,3),5:(2,4),6:(4,1)}.get(n,(5,1))
        q=U-100000*(n-1)
        initial=X-(W if side else 0)-q
        for job in agents.values():
            job[0]=min(100000,q)
            q-=job[0]
        assert q==0
    for i in (a,b):
        windows[i]=windows[i+1]=(i,i+1)
    if n>=7 and (not variable or (n%2==0 and not close)):
        for i in range(1,n,2):
            windows[i]=windows[i+1]=(i,i+1)
    elif close:
        for i in range(1,a-1,2):
            windows[i]=windows[i+1]=(i,i+1)

    slots=[[0,0,0,0] for _ in range(n)]
    for i,g,r,offset in ((a,L,T,0),(b,W,H,2)):
        for j in (i,i-1,i+1):
            if not 1<=j<n:
                continue
            line=slots[j]
            dg=min(g,100000-line[0]-line[2])
            dr=min(r,1000-line[1]-line[3])
            line[offset:offset+2]=[dg,dr]
            g-=dg
            r-=dr
        assert g==r==0
    for i in range(1,n):
        g,r,h,s=slots[i]
        const=min(initial,100000-g-h)
        initial-=const
        assert const>=0
        for j in set(windows[i]):
            for k in set(windows[i+1]):
                if j==k:
                    continue
                left=(i in (a,a+1) and i!=j) or (i+1 in (a,a+1) and i+1!=k)
                right=(i in (b,b+1) and i!=j) or (i+1 in (b,b+1) and i+1!=k)
                edges[j,k]=(const+g*left+h*right,r*left+s*right)
    assert initial==0
    return n,budget,agents,edges,windows


def triple_input(n=500):
    assert 8<=n<=500
    agents={i:[0,0,1,1] for i in range(1,n+1)}
    windows={i:(i,i) for i in agents}
    a,b,c=n-3,n-2,n-1
    windows[a]=windows[c]=(a,c)
    windows[b]=(a,b)
    agents[a][2]=10000
    agents[b][1],agents[c][1]=35000,49000
    edges={(a-1,c):(100000,1000),(c,b):(100000,1000),
           (b,a):(100000,1000),(a,n):(100000,1000),
           (a,c):(66663,667)}
    if n==500:
        for i in range(1,495,2):
            windows[i]=windows[i+1]=(i,i+1)
        for (a,b),g in [((1,2),100000),((3,4),100000),((5,6),29962)]:
            edges[a,b]=edges[b,a]=(g,0)
    else:
        for i,g in enumerate((100000,100000,29962),1):
            edges[i,i+1]=(g,0)
    return n,840227499,agents,edges,windows


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode",choices=("pair","close","triple","constant"))
    parser.add_argument("file",type=Path)
    parser.add_argument("--n",type=int,default=500)
    args=parser.parse_args()
    if args.mode!="constant" and args.n<8:
        parser.error("The two variable-fee series are defined for n >= 8.")
    data=triple_input(args.n) if args.mode=="triple" else pair_input(
        args.n,args.mode in ("pair","close"),args.mode=="close")
    with args.file.open("xb") as out:
        out.write(stream(data))
