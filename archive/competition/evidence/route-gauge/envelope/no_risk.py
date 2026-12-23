"""Fixed menu with all risks zero. Exclude exactly the pure-risk price."""
from fractions import Fraction as F
from gzip import compress, decompress
from hashlib import sha256
from itertools import combinations
import sys

from check import HERE, Graph, native_bytes, show


V = 40000032
B = 3999983199984
W = [1<<i for i in range(16)]+[34264]


def pattern():
    # Positions 0..224 pair with 499..275. All 50 middle tasks belong to bit 16.
    part=[max(1, (w+399)//400-1, (16*w+9998)//9999) for w in W[:16]]
    letters=[17,16]
    for bit,length in enumerate(part):
        letters.extend([bit]*length+[16])
    letters.extend([16]*(224-len(letters))+[18])
    assert len(letters)==225 and letters.count(16)==55
    return letters


def coords(bitset):
    word=list(range(1,501))
    for j,h in enumerate(pattern()):
        if bitset>>h&1:
            word[j],word[499-j]=word[499-j],word[j]
    if bitset>>16&1:
        for j in range(225,275,2):
            word[j],word[j+1]=word[j+1],word[j]
    return word


def instance():
    owners=pattern()
    units=[2*w for w in W]+[1,1]
    price=[1]*500
    outputs=[0]*224+[1]+[50000]*50+[1]+[0]*224
    quotas=[800]*225
    for bit,w in enumerate(units):
        slots=[i for i,t in enumerate(owners) if t==bit]
        for j,i in enumerate(slots):
            part,rem=divmod(8*w,len(slots))
            price[i]+=part+int(j<rem)
        if bit==16:
            continue
        assert slots==list(range(slots[0],slots[-1]+1))
        remaining=w-800*(len(slots)-1)
        if slots[0]:
            deposit=min(remaining,800)
            quotas[slots[0]-1]=800-deposit
            remaining-=deposit
        assert 0<=remaining<=800
        quotas[slots[-1]]=remaining
    credits=[]
    for payment in quotas:
        credits.append(min(400,payment))
    credits += [400]*49
    credits += [400-max(0,payment-400) for payment in quotas[::-1]]
    owners+= [16]*50+owners[::-1]
    paid=[0]*19
    pairs={}
    for i,grant in enumerate(credits):
        a,b=owners[i:i+2]
        paid[a]+=grant
        paid[b]+=400-grant
        for x in range(2):
            for y in range(2):
                if a==b and x!=y:
                    continue
                word=coords((x<<a)|(y<<b))
                key=word[i],word[i+1]
                amount=250*(x*grant+y*(400-grant))
                assert pairs.setdefault(key,amount)==amount
    assert paid==units and len(credits)==499
    lines=[f"500 1 {B}"]
    lines.extend(f"58.082 {o} {p} 1" for o,p in zip(outputs,price))
    for i in range(1,501):
        vals=(pairs.get((i,j),0) for j in range(1,501))
        lines.append(" ".join(f"{w//1000}.{w%1000:03}" if w else "0" for w in vals))
    lines.extend([" ".join(["0"]*500)]*500)
    lines+=["0"]+["1 500"]*500
    return ("\n".join(lines)+"\n").encode()


def verify(raw):
    assert native_bytes(raw,tuple(range(1,501)))==(raw,(0,0))
    g=Graph.parse(raw)
    assert g.B==B and all(not any(row) for row in g.R)
    baseline=g.judge(coords(0)).C
    assert baseline+V*99800-8<=B
    count=0
    for k in (0,1,2,3,19):
        for flips in combinations(range(19),k):
            phase=sum(1<<i for i in flips)
            z=sum(W[i] for i in flips if i<17)
            x,y = int(17 in flips),int(18 in flips)
            word=coords(phase)
            score=g.judge(word)
            tick=2*z+x+y
            assert score.legal and score.G==250*tick and score.R==0
            total=0
            length=g.L
            for v in word:
                total+=g.p[v]*length+g.q[v]*g.O[v]
                length+=g.O[v]
            assert score.C==total==baseline+(V//2)*tick-8*y
            count+=1
    print("raw",sha256(raw).hexdigest(),"C0",baseline,"C1",baseline+99800*V-8,"direct",count)
    assert F(B,V)==F(199999,2)
    center=F(B,V)
    margin=min(F(1,8)/(center*(center+F(1,2))),
               (F(1,99999)-1/center)/2,(1/center-F(1,100000))/2)-F(8,B)
    assert 36*margin/(1+margin)>F(377,10**12)
    print("uniform raw lead >",show(36*margin/(1+margin),22))


if __name__=="__main__":
    assert __debug__
    name=HERE/"no-risk.in.gz"
    raw=instance()
    if "--record" in sys.argv:
        with name.open("xb") as f:
            f.write(compress(raw,mtime=0))
    assert decompress(name.read_bytes())==raw
    verify(raw)
