"""One fixed pair of synchronous phase tables. All internal labels are zero based."""
from hashlib import sha256
from math import isqrt
from pathlib import Path
import gzip
import json
import sys


HERE=Path(__file__).resolve().parent
N=500
B=10002122950596
D=3992001026633
W=[1<<i for i in range(16)]+[27265]
OWN=([8,9]+[10]*3+[11]*5+[7]+[12]*10+[6]+[13]*20+
     [14,4]+[14]*39+[15,0,15,1]+[15]*53+[16,2,16,3,16,5]+[16]*63)
assert len(OWN)==209 and sum(W)==92800


def split(total,m):
    t,r=divmod(total,m)
    return [t+int(i<r) for i in range(m)]


def states():
    p=[1]*N
    out=[0]*N
    positions={i:[j for j,t in enumerate(OWN) if t==i] for i in range(17)}
    a,b=list(range(209,418)),list(range(209))
    pairs=[]
    for i,z in [(14,2),(16,10)]:
        tail=positions[i][-2*z:]
        assert tail==list(range(tail[0],tail[0]+len(tail)))
        pairs.extend(zip(tail[::2],tail[1::2]))
        positions[i]=positions[i][:-2*z]
    # Two price-flat transpositions at H. At L both high prices precede the middle.
    for (u,v),amount in zip(pairs,split(112000,12),strict=True):
        p[u]=p[u+209]=1+amount
        a[v],b[u]=b[u],a[v]
    small=positions[13][0]
    for i in range(17):
        loci=positions[i]
        levels=split(W[i]*16,len(loci))
        if i==13:
            levels=[106]+split(W[i]*16-106,len(loci)-1)
        for j,value in zip(loci,levels,strict=True):
            p[j+209]=1+value

    low,high=[],[]
    order=sorted(range(209),key=lambda j:(j%5,j))
    for j in order:
        bit=OWN[j] if OWN[j]<=12 else 13 if j==small else -1
        low.append((a[j],b[j] if bit>=0 else a[j],bit))
    high.extend((j,j+209,OWN[j]) for j in range(209))
    for j in range(418,468):
        out[j]=50000
        high.append((j,j^1,15))
    for j in list(range(466,417,-2))+list(range(467,418,-2)):
        low.append((j,j,-1))
    for j in reversed(order):
        bit=OWN[j] if OWN[j]<=12 else 13 if j==small else -1
        low.append((b[j],a[j] if bit>=0 else b[j],bit))
    high.extend((j+209,j,OWN[j]) for j in reversed(range(209)))

    # Fourteen short adjustments at the tail of the low band.
    values=[2825*(1<<i)-200031*((1<<i)//128) for i in range(13)]+[1640594]
    for i,d in enumerate(values):
        u=468+2*i
        p[u]=isqrt(d-1)+1
        out[u+1]=(d+p[u]-1)//p[u]
        out[u]=p[u]*out[u+1]-d
        low.extend(((u,u+1,i),(u+1,u,i)))
    low.extend((j,j,-1) for j in range(496,500))
    high.extend((j,j,-1) for j in list(range(494,467,-2))+list(range(495,468,-2))+[497,496,499,498])
    assert len(low)==len(high)==N

    def charge(rows):
        price=length=1
        total=0
        for v,_,_ in rows:
            total+=p[v]*length+out[v]*price
            length+=out[v]
        return total
    fixed=D-(charge(high)-charge(low))
    i,j=(496,497) if fixed>=0 else (497,496)
    p[i]=10000
    out[j]=(abs(fixed)+9999)//10000
    out[i]=10000*out[j]-abs(fixed)
    assert charge(high)-charge(low)==D and max(out)<=50000 and max(p)<=10000
    return p,out,low,high


def assignments(low,high):
    used={}
    def write(rows,k,reading):
        u,v=rows[k],rows[k+1]
        for i in range(1+int(u[2]>=0)):
            for j in range(1+int(v[2]>=0)):
                if u[2]==v[2] and i!=j:
                    continue
                edge=u[i],v[j]
                value=reading(i,j)
                assert edge[0]!=edge[1] and used.setdefault(edge,value)==value,(edge,k,value,used.get(edge))
                assert 0<=value[0]<=100000 and 0<=value[1]<=1000

    # Allocate 200 units per active seam; one unit is 500 gain ticks.
    grants=[[200,0] for _ in range(468)]
    owners=[bit for _,_,bit in high]
    for donor,target,demand in [(8,9,112),(10,11,48),(7,12,96),(6,13,192),(4,14,384),
                                (0,15,384),(1,15,384),(2,16,288),(3,16,288),(5,16,289)]:
        for k in range(468):
            if owners[k]==donor and owners[k+1]==target:
                amount=min(demand,grants[k][0])
                grants[k][0]-=amount
                grants[k][1]+=amount
                demand-=amount
        assert demand==0,(donor,demand)
    remaining=W[:]
    for k,(a,b) in enumerate(grants):
        u,v=owners[k:k+2]
        x=min(a,remaining[u])
        remaining[u]-=x
        y=min(b,remaining[v]) if v>=0 else 0
        if v>=0:
            remaining[v]-=y
        write(high,k,lambda i,j:(100000-500*(x*i+y*j),3*(x*(1-i)+y*(1-j))))
    assert not any(remaining),remaining
    for k,extra in enumerate(split(21001,31),468):
        write(high,k,lambda i,j:(100000,extra))

    jobs=[[(500*(1<<i))-((1<<i)//128),3*(1<<i)] for i in range(13)]+[[3333,20]]
    for k in range(499):
        bit=low[k][2]
        x=y=0
        if bit>=0:
            x=min(jobs[bit][0],100000)
            y=min(jobs[bit][1],1000)
            jobs[bit][0]-=x
            jobs[bit][1]-=y
        write(low,k,lambda i,j:(x*i,y*i))
    assert not any(any(z) for z in jobs),jobs
    return used


def fixture():
    p,out,A,Band=states()
    edges=assignments(A,Band)
    lines=[f"500 1 {B}"]
    lines.extend(f"58.082 {o} {q} 1" for o,q in zip(out,p))
    for channel in (0,1):
        for i in range(500):
            values=[edges.get((i,j),(0,0))[channel] for j in range(500)]
            lines.append(" ".join(f"{v//1000}.{v%1000:03}" if v else "0" for v in values))
    lines+=["0"]+["1 500"]*500
    raw=("\n".join(lines)+"\n").encode()
    form=json.dumps(dict(labels="zero based",low=A,high=Band),separators=(",",":")).encode()+b"\n"
    return raw,form


if __name__=="__main__":
    raw,table=fixture()
    shifted=raw.replace(str(B).encode(),str(B-10000000).encode(),1)
    a,b,c=HERE/"closed.in.gz",HERE/"closed.json",HERE/"closed-rounded.in.gz"
    if "--record" in sys.argv:
        with a.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
        with b.open("xb") as f:
            f.write(table)
    if "--record" in sys.argv or "--rounded" in sys.argv:
        with c.open("xb") as f:
            f.write(gzip.compress(shifted,mtime=0))
    assert raw==gzip.decompress(a.read_bytes()) and table==b.read_bytes()
    assert shifted==gzip.decompress(c.read_bytes())
    print(sha256(raw).hexdigest(),sha256(table).hexdigest(),sha256(shifted).hexdigest())
