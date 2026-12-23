"""Encode short integer chains and incompatible tuples in 38 fixed scale sectors."""
from collections import Counter
from pathlib import Path
from scale_test import Table,distinct,sorted_rays,split
from ranks import cover
import json
import gzip


def compact(table,r,sign,anchor=None):
    optimum,rows=table.bound(r,explain=True,anchor=anchor)
    m=table.m
    scale=100000
    weights=list(cover(sign)[0].values())
    coeff=[0]*(2*m)
    upper=0
    diagonal=Counter()
    encoded=[]
    for multiplier,(rhs,entries) in zip(optimum.ineqlin.marginals,rows):
        n=round(-multiplier*scale)
        if not n:continue
        assert n>0
        upper+=n*rhs
        for col,y in entries:coeff[col]+=y*n
        if len(entries)==1:
            assert sign=="+++-" and entries[0]==(85,(-1 if anchor else 1))
            encoded.append([3,int(anchor),n])
        elif rhs==0:
            i=entries[0][0]
            j=entries[-1][0]-m
            assert list(entries)==[(i,1),(i+m,1),(j+m,-1)]
            encoded.append([0,int(i),int(j),n])
        elif entries[1][0]>=m:
            diagonal[entries[0][0]]+=n
        else:
            assert all(col<m and y==1 for col,y in entries)
            encoded.append([1,*[int(col) for col,y in entries],n])
    for i,w in enumerate(weights):
        bump=max(0,w*scale-coeff[i],-coeff[m+i])
        upper+=bump
        diagonal[i]+=bump
    encoded+=[[2,int(i),n] for i,n in diagonal.items() if n]
    assert upper<1121*scale,(sign,upper)
    return [upper,encoded]


if __name__=="__main__":
    cases={}
    whole=sorted_rays(range(4))
    small,large=split(whole,(1,1,0,-1))
    tight,wide=split(small,(3,0,-1,-1))
    for family in ("+-00","+++0","++-0","++++","+++-","++--"):
        for _,sign in distinct(family):
            table=Table(sign)
            pieces={"*":whole}
            if sign in ("+-00","+++0","++-0","++--"):
                pieces={"0":large,"1":small}
            if sign in ("+-+-","+--+"):
                pieces={"0":large,"10":wide,"11":tight}
            cases[sign]={part:compact(table,r,sign) for part,r in pieces.items()}
            print(sign,{part:x[0]/100000 for part,x in cases[sign].items()},flush=True)
    data=(json.dumps(cases,separators=(",",":"))+"\n").encode("ascii")
    target=Path(__file__).with_name("scaled.json.gz")
    target.write_bytes(gzip.compress(data,compresslevel=9,mtime=0))
