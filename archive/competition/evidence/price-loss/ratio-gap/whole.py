"""Read the fixed inputs without the construction code and audit every legal interleaving."""
from decimal import Decimal
from fractions import Fraction as F
from itertools import pairwise,combinations
from math import comb,gcd
from pathlib import Path
from hashlib import sha256
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent


def milli(x):
    d=Decimal(x.decode("ascii"))*1000
    assert d==int(d)
    return int(d)


def load_graph(tag):
    data=gzip.decompress((HERE/(tag+".in.gz")).read_bytes())
    t=iter(data.split())
    n,L,B=(int(next(t))for _ in range(3))
    assert (n,L)==(499+(tag in "CDEF"),1)and 1<=B<=10**15
    jobs=[(0,0,0,0)]+[(milli(next(t)),int(next(t)),int(next(t)),int(next(t)))for _ in range(n)]
    assert all(not h and 0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for h,o,p,q in jobs[1:])
    Q,O,P,E=zip(*jobs)
    assert not any(O[1:497]) and min(O[497:500])>0 and not any(O[500:])
    assert len(set(P[1:251]))==len(set(P[251:497]))==1
    tables=[]
    for limit in (100000,1000):
        matrix=[[0]*(n+1)]+[[0]+[milli(next(t))for _ in range(n)]for _ in range(n)]
        assert all(not row[i] and 0<=min(row)<=max(row)<=limit for i,row in enumerate(matrix))
        tables.append(matrix)
    assert int(next(t))==247
    chain=[(int(next(t)),int(next(t)))for _ in range(247)]
    assert chain==[*pairwise(range(251,497)),(497,498),(498,499)]
    windows=[(int(next(t)),int(next(t)))for _ in range(n)]
    assert windows[:250]==[(2*k+1,2*k+1)for k in range(250)] and windows[250:499]==[(1,n)]*249
    assert windows[499:]==[(500,500)]*(n-499)
    assert next(t,None) is None
    # Heat t occupies free slot s, with s-t earlier cold tasks.
    # Fee is read as its total marginal charge for all later receivers.
    fee=[]
    for j in range(1,4):
        x=496+j
        row={}
        for s in range(j,247+j):
            after=(250-s)*P[1]+(246-s+j)*P[251]+sum(P[x+1:])
            row[s]=O[x]*(E[x]+after)
        fee.append(row)
    # Cold jobs split into four consecutive intervals. Compute each
    # interval sum directly from the matrix. This does not require either
    # the stated endpoint bonus or constancy of internal cell weights.
    values=[]
    for matrix in tables:
        prefix=[]
        for j in range(4):
            row=[0]
            for i in range(1,247):
                x=250+i
                s=i+j
                row.append(row[-1]+matrix[s][x]+matrix[x][s+1])
            prefix.append(row)
        d=[]
        for j in range(1,4):
            x=496+j
            row={}
            for s in range(j,247+j):
                row[s]=prefix[j-1][s-j]-prefix[j][s-j]+matrix[s][x]+matrix[x][s+1]
            d.append(row)
        values.append((prefix[3][-1]+(matrix[250][500]if n==500 else 0),d))
    A,Bs=values
    def at(slots):
        a,b,c=slots
        assert 1<=a<b<c<=249
        return (sum(P)+fee[0][a]+fee[1][b]+fee[2][c],
                A[0]+A[1][0][a]+A[1][1][b]+A[1][2][c],
                Bs[0]+Bs[1][0][a]+Bs[1][1][b]+Bs[1][2][c])
    # No physical words are generated. Only these static slot sums are used.
    return sha256(data).hexdigest(),B,at


def normal(U,M,L,budget):
    x,g,r=(u-l for u,l in zip(U,L))
    y,h,s=(m-l for m,l in zip(M,L))
    p,q,t=r*h-s*g,g*y-h*x,r*y-s*x
    f=gcd(p,q,t)*(1 if t>0 else -1)
    p,q,t=p//f,q//f,t//f
    assert min(p,q,t)>0
    assert p*x+q*r==t*g and p*y+q*s==t*h
    return p,q,t,F(p*budget,500000*q)


def check(tag,expected):
    digest,B,at=load_graph(tag)
    assert digest==expected["input_sha"] and B==expected["budget"]
    keys={"L":(247,248,249),"U":(1,248,249),"M":(1,2,249),"H":(1,2,3)}
    L,U,M,H=[at(v)for v in keys.values()]
    for k,a in keys.items():
        assert at(a)==tuple(expected["rows"][k][s]for s in ("C","G","R"))
    p,q,t,x=normal(H,M,L,B)
    a,b,e,y=normal(U,M,L,B)
    assert expected["roots"]==[str(x),str(y)]
    if tag=="F":
        assert F(2,5)<x<1<y<F(243,200)
    elif tag in "DE":
        assert F(71569018928883,116495437000000)<x<1<y<F(3408073460273,1260285812500)
    else:
        assert F(2,3)<x<1<y<F(4 if tag=="B"else 8,3)
    assert H[1]>=U[1]>=M[1]>L[1]>0 and L[2]==0
    W=U[1]-L[1]
    low_fee=U[0]-L[0]
    count=n0=n1=n2=n3=n4=0
    huge=10**100
    d1=d2=d3=d4=huge
    for slots in combinations(range(1,250),3):
        c,g,r=at(slots)
        assert L[0]<=c<=B and L[1]<=g<=H[1] and 0<=r<=498000
        k=c-L[0]
        delta=g-L[1]
        one=p*k+q*r-t*delta
        two=a*k+b*r-e*delta
        pure=W*k-low_fee*delta
        truth=M[1]*(500000*(c-M[0])+B*(r-M[2]))-(g-M[1])*500000*B
        risk=(H[1]-L[1])*r-delta*H[2]
        assert one>=0 and two>=0 and pure>=0 and truth>=0 and risk>=0
        count+=1
        n0+=risk==0
        if not one:
            n1+=1
            assert slots in (keys["L"],keys["H"],keys["M"])
        elif one<d1:
            d1=one
        if not two:
            n2+=1
            assert slots in (keys["L"],keys["U"],keys["M"])
        elif two<d2:
            d2=two
        if not pure:
            n3+=1
            assert slots in (keys["L"],keys["U"])
        elif pure<d3:
            d3=pure
        if not truth:
            n4+=1
            assert slots==keys["M"]
        elif truth<d4:
            d4=truth
    assert count==comb(249,3) and (n1,n2,n3,n4)==(3,3,2,1)
    return dict(total=count,planes=[[p,q,t],[a,b,e]],
                equalities=dict(risk=n0,left=n1,right=n2,cost=n3,tangent=n4),
                positive_minima=dict(left=d1,right=d2,cost=d3,tangent=d4))


def run(suffix,tags):
    name={"DE":"middle","F":"refined"}.get(tags,"certificate"+suffix)
    evidence=json.loads((HERE/(name+".json")).read_bytes())
    results={k:check(k,evidence[k])for k in tags}
    raw=(json.dumps(results,indent=2,sort_keys=True)+"\n").encode()
    target=HERE/("whole"+suffix+".json")
    if "--record" in sys.argv and not target.exists():
        with target.open("xb")as f:
            f.write(raw)
    assert target.read_bytes()==raw
    print(raw.decode(),sha256(raw).hexdigest())


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep verification enabled")
    run("","AB")
    run("500","C")
    run("-middle","DE")
    run("-refined","F")
