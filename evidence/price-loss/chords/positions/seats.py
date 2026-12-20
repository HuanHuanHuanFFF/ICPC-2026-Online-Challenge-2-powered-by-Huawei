"""Two fixed parity changes of the attainment graph. No variable instance input."""
from dataclasses import dataclass
import gzip
from hashlib import sha256
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/"rigidity"))
from attain import B,HOT,TAIL,emit


@dataclass(frozen=True)
class Frame:
    label: str
    early: int
    second: int
    joint: int
    rest: tuple
    gain: int
    risk: int

    def f(self,j):
        if j<=14:
            return j
        if j<=250:
            return 2*j-14-int(j>self.joint)
        return j+235

    @property
    def mark(self):
        return (self.early,self.second,self.joint,self.joint+1,*self.rest)


FRAMES=(Frame("nine",9,52,187,(*range(190,197),198,199,200),1427857,6430),
        Frame("five",5,139,181,tuple(range(183,193)),1151457,4062))


def build(frame):
    f=frame.f
    J=frame.joint
    X=[486+i for i in HOT]
    Y=[f(j) for j in range(1,252)]
    Z=Y[:236]+[f(236+j) for j in TAIL]
    low=list(range(1,501))
    def lift(seq):
        row=low.copy()
        for j,v in enumerate(seq,1):
            row[f(j)-1]=v
        return row
    high=lift(X+Z)
    side=lift(Y[:15]+Y[16:233]+[f(16)]+Y[233:]+list(range(487,501)))
    hot=dict(zip(frame.mark,[487,488]+[v for v in X if v>488],strict=True))
    others=iter(Z)
    middle=lift([hot[j] if j in hot else next(others) for j in range(1,266)])
    at={v:i for i,v in enumerate(high,1)}
    chain=Y[:15]+Y[16:236]
    edges=list(zip(chain,chain[1:]))+[(f(15),f(16)),(f(16),f(236))]
    edges.extend((f(236),v) for v in Y[236:])
    for group in (range(487,501),Y[236:]):
        edges.extend((a,b) for a in group for b in group if a<b and at[a]<at[b])
    tags={}
    def arc(a,b,g,r):
        assert a!=b and (a,b) not in tags and 0<=g<=100000 and 0<=r<=1000
        tags[a,b]=g,r
    def pair(j,v,g,r):
        k=f(j)
        assert 15<=j<250 and j not in (J,J+1)
        arc(k-1,v,g//2,r//2)
        arc(v,k+1,g-g//2,r-r//2)
    for a,b in zip(high,high[1:]):
        arc(a,b,100000,1000)
    for j in range(237,250):
        arc(f(j)-1,f(j),76839+int(j<=241),0)
    for j in range(484,487):
        arc(j,j+1,100000,0)
    pair(16,f(16),90000,0)
    pair(30,f(30),110000,0)
    pair(233,f(16),200000,0)
    for j in range(17,234):
        if j not in (J+1,J+2):
            pair(j-1,f(j),47200,2000)
    for k in range(f(J)-1,f(J+1)+1):
        arc(side[k-1],side[k],23600,1000)
    arc(frame.early-1,487,87500,675)
    arc(487,frame.early,87500,675)
    pair(16,f(15),50000,350)
    pair(17,f(16),98000,400)
    for j in range(17,frame.second-1):
        pair(j+1,f(j),21200 if j<=30 else 16000,154 if j<=30 else 164)
    for j in range(frame.second-1,J-2):
        pair(j+2,f(j),29200,300)
    pair(frame.second,488,180000,1400)
    assert hot[J]==494 and hot[J+1]==493 and tags[494,493]==(100000,1000)
    arc(f(J)-1,494,85000,450)
    arc(493,f(J+1)+1,85000,450)
    for i,j in enumerate(frame.rest):
        pair(j,hot[j],frame.gain//10+int(i<frame.gain%10),frame.risk//10+int(i<frame.risk%10))
    rows=[f"500 1 {B}"]
    for i in low:
        q=12188+int(i<=284)
        price=(10000 if i<=487 else 1)-int(i in (1,2,3,16,487))
        output=50000*int(i>=487)-87*int(i==487)-2*int(i==488)
        rows.append(f"{emit(q)} {output} {price} 1")
    for j in (0,1):
        for a in low:
            rows.append(" ".join(emit(tags.get((a,b),(0,0))[j]) for b in low))
    rows.append(str(len(edges)))
    rows.extend(f"{i} {j}" for i,j in edges)
    windows=[(min(i,at[i]),max(i,at[i])) for i in low]
    windows[486]=(frame.early,487)
    windows[f(16)-1]=(f(16),f(233))
    for j in range(17,234):
        windows[f(j)-1]=(f(j-1),f(j+14))
    rows.extend(f"{i} {j}" for i,j in windows)
    return ("\n".join(rows)+"\n").encode("ascii"),(low,high,side,middle)


if __name__=="__main__":
    for shape in FRAMES:
        raw,_=build(shape)
        file=HERE/(shape.label+".in.gz")
        if file.exists():
            assert gzip.decompress(file.read_bytes())==raw
        else:
            with file.open("xb") as out:
                out.write(gzip.compress(raw,mtime=0))
        print(shape.label,sha256(raw).hexdigest())

