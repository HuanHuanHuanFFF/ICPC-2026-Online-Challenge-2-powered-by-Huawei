"""Independent input and score identities for the two fixed 53-block calendars."""
from collections import Counter
from fractions import Fraction as F
from hashlib import sha256
from itertools import permutations
from math import factorial,comb
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json

from blocks import build,HERE,THREES,P,Q,f,SLOTS,ORDER,HOT,TAIL
from verify import CL,CH,CM,LOW,D,W,N,HI,GAMMA,nexp,show,Instance,check_word

LABELS=("flat","one")
DIGEST=("bb26acab85eef21ac5c9258ff254990f06f6839fbccee4e02ca34e883a4cb340",
        "5d32756c8e7232b7b5d25d4cb22b6237bdbda66c037a629f9d0782b496d2390c")


def inspect(doc,ref,orders,flag):
    low,high,side,mid=orders
    assert (doc.n,doc.B,doc.L,doc.Q)==(500,CH,1,6094284)
    assert doc.items==ref.items and doc.windows==ref.windows
    assert len(doc.edges)==len(set(doc.edges))==623 and all(0<=a<b<500 for a,b in doc.edges)
    assert all(0<=g<=100000 and 0<=r<=1000 for g,r in zip(doc.S,doc.R,strict=True))
    assert all(doc.S[501*i]==doc.R[501*i]==0 for i in range(500))
    assert P==(*range(17,29,3),*range(31,94,3)) and Q==tuple(range(96,180,3))
    assert THREES==(*P,*Q) and len(THREES)==53
    groups=[]
    for i in range(1,237):
        if i==16:
            continue
        if i-1 in THREES or i-2 in THREES:
            groups[-1].append(f(i))
        else:
            groups.append([f(i)])
    wanted={(a,b) for u,v in zip(groups,groups[1:]) for a in u for b in v}
    wanted.update(((f(15),f(16)),(f(16),f(236))))
    wanted.update((f(236),f(j)) for j in range(237,252))
    wanted.update(ORDER)
    wanted.update((a+1,b+1) for a,b in ref.edges if a+1>=f(237) and b+1<=486)
    assert wanted=={(u+1,v+1) for u,v in doc.edges}
    assert all(doc.items[f(i)-1][1:]==(0,10000,1) for i in range(17,182))
    assert all(doc.items[i-1][1:]==(50000,1,1) for i in range(489,501))
    for j in SLOTS:
        assert all(doc.windows[i-1][0]<=f(j)<=doc.windows[i-1][1] for i in range(489,501))
    colours={(i//500+1,i%500+1):(g,r) for i,(g,r) in enumerate(zip(doc.S,doc.R,strict=True)) if g or r}
    for u,v in zip(high,high[1:]):
        assert colours.pop((u,v))==(100000,1000)
    for j in range(237,250):
        assert colours.pop((f(j)-1,f(j)))==(76839+int(j<=241),0)
    for i in range(484,487):
        assert colours.pop((i,i+1))==(100000,0)
    def mark(j,v,g,r):
        k=f(j)
        assert doc.windows[k-2]==(k-1,k-1) and doc.windows[k]==(k+1,k+1)
        a,b=colours.pop((k-1,v)),colours.pop((v,k+1))
        assert a[0]+b[0]==g and a[1]+b[1]==r
    mark(16,f(16),90000,0)
    mark(30,f(30),110000,0)
    mark(233,f(16),200000,0)
    for j in range(17,234):
        mark(j-1,f(j),47200+flag*(j==17),2000)
    assert colours.pop((6,487))==colours.pop((487,7))==(87500,675)
    mark(16,f(15),50000,350)
    mark(17,f(16),98000,400)
    for j in range(17,182):
        at=next((a for a in THREES if a<=j<a+3),None)
        g,r=(21200,154) if j<=30 else (22800,234)
        if at is None:
            mark(j+1+(j>=95),f(j),g,r)
        else:
            mark(at+3+(j>=95),f(j),3*g,3*r)
    mark(96,488,130000,900)
    for j in SLOTS:
        for v in range(489,501):
            mark(j,v,144821+(j<=188),748)
    assert not colours


def local(row,group,seq):
    at=sorted(row.index(f(group+j)) for j in range(3))
    copy=row.copy()
    for index,j in zip(at,seq,strict=True):
        copy[index]=f(group+j)
    return copy


def hazard(k):
    hot={j:486+v for j,v in enumerate(HOT[:k],1)}
    hot.update((j,486+v) for j,v in enumerate(HOT[k:],180+k))
    row=list(range(1,501))
    seq=(2,0,1) if k==13 else (1,2,0)
    cold=[f(j) for j in range(1,237)]
    for i in THREES:
        cold[i-1:i+2]=[f(i+j) for j in seq]
    others=iter(cold+[f(i+236) for i in TAIL])
    for j in range(1,266):
        row[f(j)-1]=hot[j] if j in hot else next(others)
    read=sum(row[f(i+14)-1]==f(i) for i in range(17,180))
    assert read==(106 if k==13 else 53)
    return row


def review(doc,orders,flag):
    L,H,U,M=orders
    entries={}
    intervals={}
    gamma=GAMMA+F(flag*HI,W*434000)
    assert F(998,1000)>F(D,CH)*gamma/(1-gamma)
    def bill(word):
        rec,interval,(jr,jp,ju)=check_word(doc,word)
        a,b=F(rec["judge"]["cost"]-CL,D),F(rec["judge"]["risk_milli"],HI)
        jp+=flag*(b-a)*F(HI,434000)
        ju+=flag*(1-a)
        rec["planes"]=[str(jr),str(jp),str(ju)]
        return rec,interval,(jr,jp,ju)
    for name,word in zip(("L","H","U","M"),orders,strict=True):
        rec,interval,gaps=bill(word)
        if name=="M":
            assert min(gaps)>0 and rec["g"]==18130457 and rec["judge"]["risk_milli"]==171466
        else:
            assert min(gaps)==0 and gaps[1]==0
        entries[name]=rec
        intervals[name]=interval
    assert intervals["H"][0]>max(intervals["L"][1],intervals["U"][1])
    assert entries["U"]["g"]==LOW+217*47200+flag
    for i in THREES:
        low=Counter()
        high=Counter()
        for seq in permutations(range(3)):
            a=local(L,i,seq)
            if seq[0]==2:
                assert not doc.judge(" ".join(map(str,a)).encode("ascii"))["valid"]
            else:
                x,_,_=bill(a)
                k=sum(v-j==1 for j,v in enumerate(seq))
                assert x["g"]==LOW+47200*k and x["judge"]["risk_milli"]==2000*k
                low[k]+=1
            y,_,gaps=bill(local(M,i,seq))
            delta=int(i in P and seq[0]==2)
            assert y["g"]==18130457+delta*47200 and y["judge"]["risk_milli"]==171466+2000*delta
            assert y["judge"]["cost"]==CM and min(gaps)>0
            high[delta]+=1
        assert low=={0:1,1:2,2:1} and high==({0:4,1:2} if i in P else {0:6})
    low_scores=[]
    for k in range(107):
        word=L
        for i,block in enumerate(THREES):
            if k<=2*i:
                break
            word=local(word,block,(1,2,0) if k>2*i+1 else (1,0,2))
        rec,score,(jr,jp,ju)=bill(word)
        assert rec["g"]==LOW+47200*k and rec["judge"]["risk_milli"]==k*2000
        assert rec["judge"]["cost"]==CL and jp==F(flag*k,217)
        if k:
            assert min(jr,ju)>0
        low_scores.append(score)
        if k in (1,89,106):
            entries["low_"+str(k)]=rec
    assert low_scores[89][0]>max(t[1] for i,t in enumerate(low_scores) if i!=89)
    assert intervals["H"][1]<low_scores[89][0]<low_scores[89][1]<intervals["M"][0]
    for k in range(26):
        word=M
        for i,block in enumerate(P):
            word=local(word,block,(2,0,1) if i<k else (1,2,0))
        for block in Q:
            word=local(word,block,(2,1,0))
        rec,score,gaps=bill(word)
        assert min(gaps)>0 and rec["g"]==18130457+47200*k
        assert rec["judge"]["cost"]==CM and rec["judge"]["risk_milli"]==171466+2000*k
        if k:
            assert score[1]<intervals["M"][0]
        else:
            assert score==intervals["M"]
            for a in permutations((495,496)):
                for b in permutations((497,498,499,500)):
                    alternate=word.copy()
                    for j,v in zip(SLOTS,(494,*a,*b,*range(493,488,-1)),strict=True):
                        alternate[f(j)-1]=v
                    assert bill(alternate)[1]==intervals["M"]
        if k in (0,1,25):
            entries["mid_"+str(k)]=rec
    for k in (12,13):
        rec,_,gaps=bill(hazard(k))
        assert min(gaps)>1
        entries["early_"+str(k)]=rec
    visible=intervals["H"] if flag else low_scores[89]
    best=intervals["M"]
    gap=(best[0]-visible[1],best[1]-visible[0])
    return dict(price_count=3 if flag else 2**106+2,
                best_price_ties=1 if flag else comb(106,89),gap=show(*gap,n=35),records=entries),gap


def run():
    docs=[]
    records={}
    gaps=[]
    with TemporaryDirectory(dir=HERE,prefix="test-") as folder:
        path=Path(folder)/"native.in"
        path.write_bytes(gzip.decompress((HERE.parent/"rigidity"/"attain.in.gz").read_bytes()))
        reference=Instance(path)
        for i,name in enumerate(LABELS):
            raw,orders=build(i)
            assert raw==gzip.decompress((HERE/(name+".in.gz")).read_bytes())
            assert sha256(raw).hexdigest()==DIGEST[i]
            path.write_bytes(raw)
            doc=Instance(path)
            inspect(doc,reference,orders,i)
            docs.append(doc)
            records[name],gap=review(doc,orders,i)
            records[name]["raw_sha"]=DIGEST[i]
            gaps.append(gap)
    flat,one=docs
    assert flat.R==one.R and flat.edges==one.edges and flat.items==one.items
    diff=[(i//500+1,i%500+1,a,b) for i,(a,b) in enumerate(zip(flat.S,one.S,strict=True)) if a!=b]
    assert diff==[(16,19,23600,23601)]
    assert (N-W)+47200*89<250*47200<(N-W)+47200*90
    assert 24224741>250*47200
    t=F(D,CH)+F(998,1000)
    span=F(N-W,W)
    assert 0<1/t-span<1
    best=100*F(W,N)/t*nexp(F(CL,CH)+1-t*span+t/W)[1]
    assert best<F("21.774549")<F(records["one"]["records"]["M"]["score"][0])
    choose=factorial(12)*2*factorial(4)//factorial(7)
    n=choose*4**len(P)*6**len(Q)
    assert choose==4561920 and n>2**144 and comb(106,89)>2**64
    return dict(champions=n,hot=choose,cell=diff,fixtures=records,
                jump=show(gaps[1][0]-gaps[0][1],gaps[1][1]-gaps[0][0],n=35))


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

