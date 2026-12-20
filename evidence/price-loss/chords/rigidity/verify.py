"""Read back the two frozen native inputs, check their geometry and bound the real scores."""
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import combinations
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import re
import sys

from attain import HERE,HOT,TAIL,SLOTS,f,build
from planes import W,N,LOW,D,HI,SIDE,STEP
sys.path.insert(0,str(HERE.parent))
from check import Instance
sys.path.insert(0,str(HERE.parents[1]))
from bounds import show,nexp

CL=10118764
CH=3408073460267
CM=1171086248851
GAMMA=F(118,5)*HI/W
BETA=F(998,1000)
INITIAL="45d675b3f65c601f597c0adbfe1f6cfb557767389f7e4b3b38f912e1318fef76"
FINAL="a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2"


def geometry(doc,raw,orders,initial):
    low,high,side,middle=orders
    assert (doc.n,doc.L,doc.B,doc.Q)==(500,1,CH,N-49900000)
    assert 1<=doc.B<=10**15 and N==55994284
    assert all(re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?",w)
               for line in raw.splitlines()[501:1501] for w in line.split())
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and t==1 for q,o,p,t in doc.items)
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(doc.S,doc.R,strict=True))
    assert not any(doc.S[501*i] or doc.R[501*i] for i in range(500))
    assert low==list(range(1,501)) and len(set(f(j) for j in range(1,266)))==265
    assert [f(j) for j in range(1,266)]==[i for i in low if i not in range(16,485,2)]
    assert [(o,p) for _,o,p,_ in doc.items]==[
        ({487:49913,488:49998}.get(i,50000 if i>488 else 0),
         (10000 if i<=487 else 1)-int(i in (1,2,3,16,487))) for i in low]
    assert len(doc.edges)==len(set(doc.edges))==352
    assert all(0<=i<j<500 for i,j in doc.edges)
    assert all(1<=a<=b<=500 for a,b in doc.windows)
    assert all(doc.windows[i-1]==(i,i) for i in range(16,485,2))
    high_at={v:i for i,v in enumerate(high,1)}
    for i,(a,b) in enumerate(doc.windows,1):
        if i==487:
            assert (a,b)==(7,487)
        elif i==f(16):
            assert (a,b)==(f(16),f(233))
        elif i in [f(j) for j in range(17,234)]:
            assert a==i-2 and b==high_at[i]
        else:
            assert (a,b)==(min(i,high_at[i]),max(i,high_at[i]))
    arrows=set((i+1,j+1) for i,j in doc.edges)
    chain=[f(j) for j in range(1,237) if j!=16]
    expected=set(zip(chain,chain[1:]))|{(f(15),f(16)),(f(16),f(236))}
    expected.update((f(236),f(j)) for j in range(237,252))
    for group in (list(range(487,501)),[f(j) for j in range(237,252)]):
        expected.update((a,b) for a,b in combinations(group,2) if high_at[a]<high_at[b])
    assert arrows==expected
    assert all((i,j) in arrows for i,j in combinations(range(494,501),2))
    assert all((f(j),f(251)) in arrows for j in range(237,251))
    assert high[:14]==[486+i for i in HOT]
    assert [high[f(j)-1] for j in range(15,251)]==[f(j) for j in range(1,237)]
    assert high[-15:]==[f(236+i) for i in TAIL]
    assert side[f(233)-1]==f(16)
    assert all(side[f(j-1)-1]==f(j) for j in range(17,234))
    assert [middle[f(j)-1] for j in (7,96,*SLOTS)]==[487,488]+[v for v in high[:14] if v>488]
    assert middle[f(17)-1]==f(16) and middle[f(16)-1]==f(15)
    assert all(middle[f(j+1)-1]==f(j) for j in range(17,95))
    assert all(middle[f(j+2)-1]==f(j) for j in range(95,182))
    tags={(i//500+1,i%500+1):(s,r) for i,(s,r) in enumerate(zip(doc.S,doc.R,strict=True)) if s or r}
    assert len(tags)==499+16+2*(2+1+217+2+78+87+1+12)+2
    for edge in zip(high,high[1:]):
        assert tags.pop(edge)==(100000,1000)
    for j in range(237,250):
        assert tags.pop((f(j)-1,f(j)))==(76839+int(j<=241),0)
    for i in range(484,487):
        assert tags.pop((i,i+1))==(100000,0)
    def two(j,v,g,r):
        i=f(j)
        assert (doc.windows[i-2],doc.windows[i])==((i-1,i-1),(i+1,i+1))
        a,b=tags.pop((i-1,v)),tags.pop((v,i+1))
        assert a[0]+b[0]==g and a[1]+b[1]==r
    two(16,f(16),90000,0)
    two(30,f(30),110000,0)
    two(233,f(16),200000,0)
    for j in range(17,234):
        two(j-1,f(j),47200,2000)
    assert tags.pop((6,487))==tags.pop((487,7))==(87500,675)
    two(16,f(15),50000,350)
    two(17,f(16),98000,400)
    for j in range(17,182):
        g,r=(21200,154) if j<=30 else (22800,234)
        two(j+1+int(j>=95),f(j),g-1200*initial,r-12*initial)
    two(96,488,130000,900)
    assert SLOTS==(184,185,186,187,188,190,191,192,193,194,195,196)
    for t in SLOTS:
        two(t,middle[f(t)-1],144821+int(t<=188)+16500*initial,748+165*initial)
    assert not tags


def check_word(doc,word):
    output=" ".join(map(str,word)).encode("ascii")
    judge=doc.judge(output)
    assert judge["valid"] and sorted(word)==list(range(1,501))
    suffix=fee=0
    for x in reversed(word):
        _,o,p,q=doc.items[x-1]
        fee+=p+o*(suffix+q)
        suffix+=p
    g=sum(doc.S[500*(x-1)+y-1] for x,y in zip(word,word[1:]))
    r=sum(doc.R[500*(x-1)+y-1] for x,y in zip(word,word[1:]))
    assert (judge["cost"],judge["quality_milli"],judge["risk_milli"])==(fee,doc.Q+g,r)
    pos={x:i for i,x in enumerate(word,1)}
    fcount=sum(x-pos[x] for x in range(487,501))
    assert fcount==sum(pos[x]-x for x in range(1,487))
    k=sum(pos[x]<pos[487] for x in range(488,501))
    def following(x):
        return sum((10000 if y<=487 else 1)*(int(pos[x]<pos[y])-int(x<y)) for y in word)
    reduction=sum(doc.items[x-1][1]*(int(pos[x]<pos[y])-int(x<y))
                  for x in range(487,501) for y in (1,2,3,16,487))
    assert fee==CL+STEP*fcount+50000*9999*k-87*following(487)-2*following(488)-reduction
    assert 0<=fee<=CH
    ex=nexp(F(fee,CH)+F(r,500000))
    score=tuple(100*F(g+doc.Q,N)*y for y in ex)
    risk=F(W*r,HI)-(g-LOW)
    mixed=F((W-118*HI//5)*(fee-CL),D)+F(118*r,5)-(g-LOW)
    side=F((W-SIDE)*(fee-CL),D)+SIDE-(g-LOW)
    data={"judge":judge,"score":show(*score,n=35),"g":g,"F":fcount,"k":k,
          "word_sha":sha256(output+b"\n").hexdigest(),"planes":list(map(str,(risk,mixed,side)))}
    return data,score,(risk,mixed,side)


def misplaced(orders):
    # First failed test, with all twelve S marks and 167 partial side marks.
    low,_,_,middle=orders
    cold=[f(i) for i in range(1,16)]+[f(i) for i in range(17,184)]+[f(16)]
    cold+= [f(i) for i in range(184,237)]+[f(236+i) for i in TAIL]
    y=iter(cold)
    row=low.copy()
    for j in range(1,266):
        k=f(j)
        row[k-1]=middle[k-1] if j in SLOTS else 488 if j==189 else 487 if j==197 else next(y)
    return row


def sharp_tail(doc):
    # b0=1 permits four consecutive hot edges, even with the unchanged first 248 cold slots.
    row=list(range(1,501))
    labels=(1,2,3,4,5,8,7,9,6,10,11,12,13,14)
    positions=(249,*range(250,259),*range(262,266))
    for j,i in zip(positions,labels,strict=True):
        row[f(j)-1]=486+i
    row[493:496]=[f(j) for j in range(249,252)]
    assert row[488:493]==[494,493,495,492,496]
    data,_,margin=check_word(doc,row)
    assert min(margin)>1000
    return data


def case(initial,path):
    raw,orders=build(initial)
    file=HERE/("initial.in.gz" if initial else "attain.in.gz")
    assert gzip.decompress(file.read_bytes())==raw
    label=sha256(raw).hexdigest()
    assert label==(INITIAL if initial else FINAL)
    path.write_bytes(raw)
    doc=Instance(path)
    geometry(doc,raw,orders,initial)
    other,_,ineq=check_word(doc,misplaced(orders))
    assert ineq[2]<-12432 if initial else ineq[2]>185567
    output={"input_sha":label,"failed_test":other}
    outputs=[]
    scores=[]
    for row,(c,g,r) in zip(orders,((CL,LOW,0),(CH,49900000,499000),(CL,LOW+SIDE,434000),
                                  (CM,18130457,171466)),strict=True):
        data,score,planes=check_word(doc,row)
        assert (c,g,r)==(data["judge"]["cost"],data["g"],data["judge"]["risk_milli"])
        outputs.append(data)
        scores.append(score)
        if c==CM:
            assert min(planes)>0
            assert W*(CM-CL)-(g-LOW)*D==-17177479 and W*r-(g-LOW)*HI==8
        else:
            assert min(planes)==0
    if not initial:
        output["records"]=outputs
        output["tight_terminal_run"]=sharp_tail(doc)
    return output,scores


def run():
    assert D==CH-CL and W==49900000-LOW and N==55994284
    with TemporaryDirectory(dir=HERE,prefix="check-") as directory:
        first,before=case(True,Path(directory)/"first.in")
        last,scores=case(False,Path(directory)/"second.in")
    assert scores==before
    low,high,side,champion=scores
    assert high[0]>max(low[1],side[1]) and high[1]<champion[0]
    eta=F(D,CH)
    assert BETA>eta*GAMMA/(1-GAMMA)
    span=eta+BETA
    ratio=F(N-W,W)
    assert 0<1/span-ratio<1
    penalty=F(CL,CH)+1-span*ratio+F(1000,W)*span
    outside=100*F(W,N)/span*nexp(penalty)[1]
    assert outside<F("21.774")<champion[0]
    last["other_below"]="21.774"
    last["gap"]=show(champion[0]-high[1],champion[1]-high[0],n=35)
    return {"initial":first,"final":last}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
