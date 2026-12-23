"""Read back all actual task entries and fixed-step examples independently."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import product
from pathlib import Path
import argparse
import gzip
import json
import sys

HOME=Path(__file__).resolve().parent
sys.path.insert(0,str(HOME.parents[1]/"seam-amplitude"))
from audit import exp_minus, milli, show


def shape(d,w):
    s=F(w-2*d+1,500000)
    lo,hi=exp_minus(abs(s))
    return ((1+s)*lo,(1+s)*hi) if s>=0 else ((1+s)/hi,(1+s)/lo)


def all_parameters():
    guaranteed=[]
    count=0
    for d in range(4,126):
        old=shape(d,0)
        assert old[1]<shape(d,4*d-3)[0]
        assert old[1]<shape(d,4*d-7)[0]
        low=max(shape(d,w)[1] for w in (-3,4*d))
        assert old[0]>low
        guaranteed.append((49*(old[0]-low),d))
        for k in range(2*d-1,251):
            J=k-d+2
            q=50000000-400*J-100*(2*d-1)
            assert 0<q<=50000000 and 0<4*J<=1000
            assert F(4*J+2*d-1,500000)+F(500,10**15)<F(1,250)
            count+=1
    # Lower bound on the common normalization factor.
    assert F(100*50000000,99900000)*exp_minus(F(1,250))[0]>49
    gap,d=min(guaranteed)
    assert gap>F(1,10**9)
    return dict(parameter_pairs=count,centers=len(guaranteed),least_d=d,
                gap_lower_times_1e20=int(gap*10**20))


class Native:
    def __init__(self,source):
        raw=gzip.decompress(source.read_bytes())
        self.digest=sha256(raw).hexdigest()
        tokens=iter(raw.split())
        n,l,B=[int(next(tokens)) for _ in range(3)]
        assert (n,l,B)==(500,1,10**15)
        self.jobs=[(milli(next(tokens),100000),*(int(next(tokens)) for _ in range(3))) for _ in range(n)]
        assert all(q>0 and o==0 and p==r==1 for q,o,p,r in self.jobs)
        self.Q=sum(j[0] for j in self.jobs)
        self.G,self.R=([[milli(next(tokens),cap) for _ in range(n)] for _ in range(n)] for cap in (100000,1000))
        assert all(self.G[i][i]==self.R[i][i]==0 for i in range(n))
        assert all(g==100*r for g_row,r_row in zip(self.G,self.R) for g,r in zip(g_row,r_row))
        assert int(next(tokens))==0
        self.win=[(int(next(tokens))-1,int(next(tokens))-1) for _ in range(n)]
        assert next(tokens,None) is None
        self.k=k=sum(a!=b for a,b in self.win)//2
        assert self.win==[(2*(i//2),2*(i//2)+1) if i<2*k else (i,i) for i in range(n)]
        mixed=[]
        for j in range(n-1):
            if self.win[j]==self.win[j+1]:
                assert self.R[j][j+1]==0 and self.R[j+1][j]==4
                continue
            left,right=self.win[j],self.win[j+1]
            matrix=[[self.R[x][y] for y in right] for x in left[::-1]]
            effect=matrix[0][0]+matrix[1][1]-matrix[0][1]-matrix[1][0]
            if effect:
                mixed.append((j,matrix,effect))
            else:
                assert not any(n for line in matrix for n in line)
        assert len(mixed)==2
        j,mat,c=mixed[0]
        assert j==1 and c%4==0
        self.J=J=-c//4
        assert mat==[[4*J,4*J],[4*J,0]]
        assert mixed[1]==(5,[[0,0],[0,1]],1)
        self.d=d=k-J+2
        assert d>=4 and k>=2*d-1 and k<=250
        assert self.Q==50000000-400*J-100*(2*d-1)

    def read(self,mask):
        seq=[v ^ (mask>>(v//2)&1) for v in range(500)]
        assert sorted(seq)==list(range(500))
        C=G=R=0
        ctx=1
        for j,v in enumerate(seq):
            assert self.win[v][0]<=j<=self.win[v][1]
            _,o,p,r=self.jobs[v]
            C+=ctx*p+o*r
            ctx+=o
            if j:
                G+=self.G[seq[j-1]][v]
                R+=self.R[seq[j-1]][v]
        assert C==500 and G==100*R
        z=mask.bit_count()-self.J*int(mask&3==3)
        assert R==4*(self.J+z)+int(mask&12==12)
        lo,hi=exp_minus(F(C,10**15)+F(R,500000))
        base=F(100*(self.Q+G),self.Q+49900000)
        return base*lo,base*hi

    def panel(self):
        k,d=self.k,self.d
        old=self.read(0)
        count=0
        for x,j in product(range(k-3),range(16)):
            mask=((1<<x)-1)<<4|j
            y=self.read(mask)
            expected=(mask.bit_count()>=k-d+2 if j&3==3 else mask.bit_count()<d)
            if expected:
                assert old==y or old[1]<y[0]
            else:
                assert y[1]<old[0] and show(y,10)!=show(old,10)
            count+=1
        chain=[0,1]
        for i in range(2,d):
            chain.append(chain[-1]|1<<i)
        chain.append((1<<(k-d+2))-1)
        for j in range(k-d+2,k):
            chain.append(chain[-1]|1<<j)
        assert chain[-1]==2**k-1
        jumps=[(x^y).bit_count() for x,y in zip(chain,chain[1:])]
        assert sum(jumps)==k and max(jumps)==k-2*d+3
        for mask in chain:
            v=self.read(mask)
            assert v==old or v[0]>old[1]
        return dict(k=k,d=d,r=max(jumps),raw_sha256=self.digest,classes=count,
                    old=show(old),new=show(self.read(chain[-1])),steps=jumps)


if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--create",action="store_true")
    args=p.parse_args()
    summary=all_parameters()
    print(summary)
    summary["panels"]=[Native(p).panel() for p in sorted((HOME/"inputs").glob("*.in.gz"))]
    assert len(summary["panels"])==8
    blob=(json.dumps(summary,indent=2)+"\n").encode()
    file=HOME/"native.json"
    if args.create and not file.exists():
        with file.open("xb") as f:f.write(blob)
    assert blob==file.read_bytes()
    print(sha256(blob).hexdigest())
