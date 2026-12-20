"""Independent check of the fixed tail collection, using the seven larger labels in order."""
from check import HERE,A,Z,cut,U,W,I,D,read,block,thermal
from collections import Counter
from hashlib import sha256
from itertools import combinations,pairwise,permutations
import json
import sys


def budgets():
    caps=thermal()
    failures={}
    for b in range(14):
        z=b+2
        for rest in combinations(range(1,14),b):
            cold=set(rest)|{14,15}
            maxv=sum(i in cold and j in cold for i,j in pairwise(Z))
            for a in range(min(z,7)+1):
                f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+2*sum(14-j for j in rest)
                for u in range(caps[b][a]+1):
                    v=maxv-int(a>0 and maxv==z-1)
                    q=5402*max(0,10*f-9)+2000000+768390*b-768000*(u+v)-217*8000
                    if q>0:
                        continue
                    assert v==maxv==0 and q+1000000>0
                    assert z in (2,3)
                    if z==3:
                        assert q+768390>0
                        (i,)=rest
                        if any(i<j<14 and Z.index(i)<Z.index(j) for j in range(1,14)):
                            continue
                        assert i in (1,2,13)
                        if i!=13:
                            assert f>=42
                            continue
                    failures[z,a,u]=q
    bad=U[:485]+[486+i for i in (1,2,3,4,5,6,8,7,0,9,10,11,12,13,14)]
    x,r,g=read(bad)
    assert (cut*r+(W-I*cut)*x/D-g)*370199==-2608215100
    assert set(failures)=={(2,1,1),(2,1,2),(2,2,2),(3,2,3),(3,3,4)}
    return failures


def enumerate_rows(failures):
    arcs=set(pairwise(A))
    low=[r for r in permutations(range(1,8)) if r.index(2)<r.index(3)<r.index(4)]
    seen=Counter()
    counted=Counter()
    hashes=set()
    triple=Counter()
    for z in (2,3):
        for ys in combinations(range(-1,15),z):
            a=sum(y>=8 for y in ys)
            if not z-1<=a<=z or ys[-2]>12:
                continue
            if ys[-2]!=-1 and ys[-1]!=ys[-2]+1:
                continue
            if z==3 and (ys[0]>10 or ys[-2]==-1):
                continue
            slots=([-3] if z==3 else [])+[w for w in range(-1,15) if w not in ys]
            early=[w for w in slots if w<=7]
            late=[w for w in slots if w>7]
            assert len(early)==7+a
            if any(i<w for w,i in zip(late,range(8+a,15),strict=True)):
                continue
            for marks in combinations(early,a):
                hot=dict(zip((*marks,*late),range(8,15),strict=True))
                left=[x for x in early if x not in hot]
                for labels in low:
                    if any(v<w for w,v in zip(left,labels,strict=True)):
                        continue
                    hot.update(zip(left,labels,strict=True))
                    u=sum((hot[j],hot.get(j+1,0)) in arcs for j in early)
                    if (z,a,u) not in failures:
                        continue
                    seq=[hot[j] for j in slots]
                    if any(seq.index(i)>seq.index(j) for i,j in combinations(A,2) if i<j):
                        continue
                    seen[z,a,u]+=1
                    w=U.copy()
                    for j,v in hot.items():
                        w[485+j]=486+v
                    for j,v in zip(ys,([483] if z==3 else [])+[485,486],strict=True):
                        w[485+j]=v
                    x,r,g=read(w)
                    assert g==10242400+100000*(u-2)-76839*(z-2)
                    assert r==434000+1000*u
                    gap=cut*r+(W-cut*I)*x/D-g
                    assert gap
                    if gap<0:
                        counted[z,a,u]+=1
                        hashes.add(sha256(block(w)).hexdigest())
                        triple[x,r,g]+=1
    digest=sha256(("\n".join(sorted(hashes))+"\n").encode()).hexdigest()
    assert digest=="db06dcd52921f89371df2baa390c477f5876fd1c0d53d4a8f02e2da5213cd73f"
    assert sum(counted.values())==len(hashes)==356 and len(triple)==90
    return dict(unique=len(hashes),triples=len(triple),sha=digest,
                cases=[list(k)+[failures[k],seen[k],counted[k]] for k in sorted(failures)])


if __name__=="__main__":
    result=enumerate_rows(budgets())
    data=(json.dumps(result,indent=2)+"\n").encode()
    path=HERE/"counter.json"
    if "--record" in sys.argv:
        with path.open("xb") as f:
            f.write(data)
    assert path.read_bytes()==data
    print(sha256(data).hexdigest())
