"""Second parser, first-two swaps, and explicit tests of the equality cases."""
from decimal import Decimal
from hashlib import sha256
from pathlib import Path
import gzip
import json

HERE=Path(__file__).resolve().parent
source=HERE.parent/"angular/contact-edge/frame.in.gz"
raw=gzip.decompress(source.read_bytes())
report=json.loads((HERE/"geometry.json").read_bytes())
assert sha256(raw).hexdigest()==report["input_sha256"]
lines=raw.splitlines()
N,L,B=map(int,lines[0].split())
integer=lambda x:int(1000*Decimal(x.decode()))
tasks=[None]+[(integer(a),int(b),int(c),int(d)) for a,b,c,d in
              (row.split() for row in lines[1:1+N])]
S,R=([[0]*(N+1)]+[[0]+list(map(integer,line.split())) for line in lines[z:z+N]]
     for z in (N+1,2*N+1))
count=int(lines[3*N+1])
arcs=[tuple(map(int,l.split())) for l in lines[3*N+2:3*N+2+count]]
wins=[None]+[tuple(map(int,l.split())) for l in lines[3*N+2+count:]]
assert N==500 and len(wins)==501
free=[i for i in range(1,N+1) if i not in {u for u,r in wins[1:] if u==r}]
base=[0]*(N+1)
for k,(l,r) in enumerate(wins[1:],1):
    if l==r:
        base[l]=k
O=sum(t[1] for t in tasks[1:])
C0=report["words"]["base_fee"]


def build(tail,y,front_swap=False,x1=False):
    early=[v for v in range(25,51) if v not in tail]
    if front_swap:
        early[0],early[1]=early[1],early[0]
    if x1:
        assert early[0]==25
        early=early[1:]+[1,25]
    seq=early+list(range(51,275-y))+list(range(1+int(x1),25))+list(range(275-y,275))+list(tail)
    assert len(seq)==len(free)
    word=base[:]
    for pos,x in zip(free,seq):
        word[pos]=x
    return word[1:]


def check(w):
    suffix=c=g=r=prev=0
    ranks=[0]*501
    for i in range(499,-1,-1):
        k=w[i]
        assert 1<=k<=500 and not ranks[k]
        ranks[k]=i+1
        assert wins[k][0]<=i+1<=wins[k][1]
        _,o,p,q=tasks[k]
        c+=(suffix+q)*o
        suffix+=p
        g+=S[k][prev]
        r+=R[k][prev]
        prev=k
    c+=L*suffix
    assert c<=B
    illegal=[(i,j) for i,j in arcs if ranks[i]>=ranks[j]]
    assert g%100==0 and g//100%10 in (0,4)
    return (c,g,r),illegal


def shell():
    # Explicit digit positions, independent of the permutation-of-tail scan.
    digest=sha256()
    for m in range(53600):
        y,v=divmod(m,400)
        t,l=divmod(v,40)
        u,s=divmod(l,8)
        tail=(45-s,34-t if t else 46,38-u if u else 47)
        w=build(tail,y,front_swap=True)
        val,bad=check(w)
        target=5*m-m%2
        assert not bad and val==(C0+5*O*target,100*target,target+1)
        digest.update((" ".join(map(str,w))+"\n").encode())
    return digest.hexdigest()


def witness(name,tail,y=0,x1=False):
    w=build(tail,y,x1=x1)
    (c,g,r),bad=check(w)
    payload=(" ".join(map(str,w))+"\n").encode()
    return dict(word=w,name=name,tail=tail,y=y,moments=[c,g,r],arrows=bad,
                fee_extra=c-C0-5*O*(g//100),risk_extra=r-g//100,
                sha256=sha256(payload).hexdigest())


if __name__=="__main__":
    assert __debug__
    assert {(i,j) for i in range(1,501) for j in range(1,501) if S[i][j]%1000}=={
        (38,499),(40,499),(42,499),(44,499)}
    assert all(S[i][j]%1000 in (0,400) for i in range(1,501) for j in range(1,501))
    coarse=report["prefix"]["weakest"]
    tight=coarse+tasks[1][1]*tasks[25][2]
    other=min(v[4] for v in report["prefix"]["rows"] if v[0]>=2)
    # If x=1 and h=0, even granting all 24 B tasks ahead of X_1 is harmless.
    costs=[0]
    for i in range(275,499):
        costs.append(costs[-1]+tasks[i][2])
    no_high=min(
        tasks[1][1]*(9999*200+costs[201]-10000*y)
        +sum(tasks[i][1]*(costs[200+i]-costs[200+i-y]-y) for i in range(2,25))
        for y in range(202))
    assert min(other-tight,no_high-tight,tasks[1][1]*tasks[50][2])*500000>B
    rows=[witness("invalid-marker",(38,49,34)),witness("prefix-charge",(38,49,50)),
          witness("wrong-zero",(46,45,47)),witness("fine-mismatch",(38,25,45)),
          witness("tight-front",(45,46,47),134,True)]
    assert rows[0]["arrows"]==[(49,50)] and all(not row["arrows"] for row in rows[1:])
    assert [(row["fee_extra"],row["risk_extra"]) for row in rows]==[
        (-O,0),(0,1),(0,3),(0,1),(tight,1)]
    result=dict(coarse=coarse,tight=tight,min_when_x_ge_2=other,min_when_x1_h0=no_high,
                outside_words=53600,word_sha256=shell(),witnesses=rows)
    print({k:v for k,v in result.items() if k!="witnesses"})
    (HERE/"shell.json").write_bytes((json.dumps(result,separators=(",",":"))+"\n").encode())
