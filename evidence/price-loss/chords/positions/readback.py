"""Read the two fixed inputs, check every edge colour, verify the four words and their scores."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json

from seats import HERE,FRAMES,HOT,TAIL,build
from levels import SIDE,W,D,LOW
from verify import Instance,check_word,CL,CH,CM,show

RAW={
    "nine":"af47904ec1802b3fa88500bddea50fbcf9cd49960d2b0bd9939b4e69548af38e",
    "five":"818ca016e9f9e8dd2e474870235e4d3f84c957da7ebd71a0e5eba24780f5f71c"
}


def verify(frame,path):
    raw=gzip.decompress((HERE/(frame.label+".in.gz")).read_bytes())
    generated,words=build(frame)
    low,high,side,middle=words
    assert raw==generated and sha256(raw).hexdigest()==RAW[frame.label]
    path.write_bytes(raw)
    doc=Instance(path)
    f=frame.f
    e,b,J=frame.early,frame.second,frame.joint
    assert (doc.n,doc.L,doc.B,doc.Q)==(500,1,CH,6094284)
    assert 1<=doc.B<=10**15 and all(0<=q<=100000 for q,_,_,_ in doc.items)
    assert [(o,p,q) for _,o,p,q in doc.items]==[
        ({487:49913,488:49998}.get(i,50000 if i>488 else 0),
         (10000 if i<=487 else 1)-int(i in (1,2,3,16,487)),1) for i in range(1,501)]
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(doc.S,doc.R,strict=True))
    assert not any(doc.S[501*i] or doc.R[501*i] for i in range(500))
    assert len(doc.edges)==len(set(doc.edges))==352 and all(0<=i<j<500 for i,j in doc.edges)
    assert low==list(range(1,501))
    mobile=list(map(f,range(1,266)))
    assert len(set(mobile))==265 and mobile==sorted(mobile)
    assert [j for j in range(1,265) if f(j+1)==f(j)+1]==[*range(1,14),J,*range(250,265)]
    assert [f(i) for i in range(250,266)]==list(range(485,501))
    assert high[:14]==[486+i for i in HOT]
    assert [high[f(i)-1] for i in range(15,251)]==[f(i) for i in range(1,237)]
    assert high[-15:]==[f(236+j) for j in TAIL]
    at={v:i for i,v in enumerate(high,1)}
    assert all(doc.windows[i-1]==(i,i) for i in low if i not in mobile)
    for i,(l,r) in enumerate(doc.windows,1):
        assert 1<=l<=r<=500
        if i==487:
            assert (l,r)==(e,487)
        elif i==f(16):
            assert (l,r)==(f(16),f(233))
        elif i in mobile[16:233]:
            assert (l,r)==(mobile[mobile.index(i)-1],at[i])
        else:
            assert (l,r)==(min(i,at[i]),max(i,at[i]))
    chain=[f(i) for i in range(1,237) if i!=16]
    arrows=set(zip(chain,chain[1:]))|{(f(15),f(16)),(f(16),f(236))}
    arrows.update((f(236),f(i)) for i in range(237,252))
    for group in (range(487,501),mobile[236:251]):
        arrows.update((i,j) for i,j in combinations(group,2) if at[i]<at[j])
    assert arrows=={(i+1,j+1) for i,j in doc.edges}
    assert all((i,j) in arrows for i,j in combinations(range(494,501),2))
    assert all((f(i),486) in arrows for i in range(237,251))
    assert side[f(233)-1]==f(16) and all(side[f(j-1)-1]==f(j) for j in range(17,234))
    assert (e,f(b)) in ((9,90),(5,264))
    assert [middle[f(i)-1] for i in frame.mark]==[487,488]+[i for i in high[:14] if i>488]
    assert frame.rest==((*range(190,197),198,199,200) if e==9 else tuple(range(183,193)))
    assert (J,b)==((187,52) if e==9 else (181,139))
    assert (frame.gain,frame.risk)==((1427857,6430) if e==9 else (1151457,4062))
    assert all(middle[f(i+1)-1]==f(i) for i in range(15,b-1))
    assert all(middle[f(i+2)-1]==f(i) for i in range(b-1,J-2))
    assert middle[f(J)-1:f(J)+1]==[494,493]
    assert middle[-15:]==high[-15:]
    tags={(i//500+1,i%500+1):(g,r) for i,(g,r) in enumerate(zip(doc.S,doc.R,strict=True)) if g or r}
    for u,v in zip(high,high[1:]):
        assert tags.pop((u,v))==(100000,1000)
    for i in range(237,250):
        assert tags.pop((f(i)-1,f(i)))==(76839+int(i<=241),0)
    for i in range(484,487):
        assert tags.pop((i,i+1))==(100000,0)
    def both(j,v,g,r):
        k=f(j)
        assert doc.windows[k-2]==(k-1,k-1) and doc.windows[k]==(k+1,k+1)
        p,q=tags.pop((k-1,v)),tags.pop((v,k+1))
        assert p[0]+q[0]==g and p[1]+q[1]==r
    both(16,f(16),90000,0)
    both(30,f(30),110000,0)
    both(233,f(16),200000,0)
    for i in range(17,234):
        if i not in (J+1,J+2):
            both(i-1,f(i),47200,2000)
    for k in range(f(J)-1,f(J)+2):
        assert tags.pop((side[k-1],side[k]))==(23600,1000)
    assert tags.pop((e-1,487))==tags.pop((487,e))==(87500,675)
    both(16,f(15),50000,350)
    both(17,f(16),98000,400)
    for i in range(17,b-1):
        both(i+1,f(i),21200 if i<=30 else 16000,154 if i<=30 else 164)
    for i in range(b-1,J-2):
        both(i+2,f(i),29200,300)
    both(b,488,180000,1400)
    assert tags.pop((f(J)-1,494))==tags.pop((493,f(J+1)+1))==(85000,450)
    for h,k in enumerate(frame.rest):
        both(k,middle[f(k)-1],frame.gain//10+int(h<frame.gain%10),frame.risk//10+int(h<frame.risk%10))
    assert not tags
    records=[]
    scores=[]
    expected=[(CL,LOW,0),(CH,49900000,499000),(CL,LOW+SIDE,433000),(CM,18130457,171466)]
    for word,(c,g,r) in zip(words,expected,strict=True):
        data,score,(jr,jp,_)=check_word(doc,word)
        assert (data["judge"]["cost"],data["g"],data["judge"]["risk_milli"])==(c,g,r)
        ju=F((W-SIDE)*(c-CL),D)+LOW+SIDE-g
        data["planes"]=[str(jr),str(jp),str(ju)]
        assert min(jr,jp,ju)>0 if c==CM else min(jr,jp,ju)==0
        records.append(data)
        scores.append(score)
    assert max(scores[0][1],scores[2][1])<scores[1][0]<scores[1][1]<F("21.774")<scores[3][0]
    return {"input_sha":RAW[frame.label],"positions":[e,f(b)],"records":records,
            "gap":show(scores[3][0]-scores[1][1],scores[3][1]-scores[1][0],n=35)}


def run():
    with TemporaryDirectory(dir=HERE,prefix="audit-") as temp:
        return {frame.label:verify(frame,Path(temp)/"case.in") for frame in FRAMES}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
