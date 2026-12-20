"""Two explicit nonuniform witnesses, checked by the existing judge and exact integer areas."""
from hashlib import sha256
from math import comb
from tempfile import TemporaryDirectory
from pathlib import Path
import gzip
import json
import sys

from check import HERE, Instance, exact_score, decimal
from fixtures import millidecimal


def data(second):
    if second:
        payment=1497080449854
        tail=[6002]*33+[6003]*122+[7000]+[4864]*2+[4865]*76+[10000]*8
        tag1,tag8=284,183
    else:
        payment=1497079689853
        tail=[5995]*101+[5996]*54+[6000]+[4862]*7+[4863]*71+[10000]*8
        tag1,tag8=267,200
    assert len(tail)==242
    result=[f"500 1 {payment}"]
    for j in range(1,251):
        anchor=10000 if 9<=j<=243 else 1
        if j==158:
            anchor=5786 if second else 8104
        if j==164:
            anchor=9999 if second else 9994
        if j==8 and second:
            anchor=2
        q=millidecimal(15656+int(j<=181))
        result.append(f"{q} {int(second and j==250)} {anchor} 1")
        price=1 if j<=8 else tail[j-9]
        amount=(50000-int(j==1)) if j<=8 else 0
        result.append(f"{q} {amount} {price} 1")
    for scale in (100,1):
        for i in range(1,501):
            row=["0"]*500
            if i<500:
                row[i]=str(scale)
            if i==311:
                row[1]=millidecimal(tag1*scale)
            if i==327:
                row[15]=millidecimal(tag8*scale)
            result.append(" ".join(row))
    result.append("248")
    result += [f"{i} {i+2}" for i in range(2,499,2) if i!=16]
    result += [f"{i} {i}" if i%2 else "1 500" for i in range(1,501)]
    return ("\n".join(result)+"\n").encode("ascii")


def verify(raw,path):
    path.write_bytes(raw)
    g=Instance(path)
    assert g.n==500 and g.L==1 and 0<g.B<=10**15
    assert g.Q==7828362
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and z==1 for q,o,p,z in g.items)
    assert g.edges==[(v,v+2) for v in range(1,498,2) if v!=15]
    assert g.windows==[(i,i) if i%2 else (1,500) for i in range(1,501)]
    assert all(0<=w<=1000 and u==100*w for u,w in zip(g.S,g.R,strict=True))
    assert all(g.R[i*500+i]==0 for i in range(500))
    marks={(i//500+1,i%500+1):w for i,w in enumerate(g.R) if w}
    tag1=marks.pop((311,2))
    tag8=marks.pop((327,16))
    assert tag1+tag8==467 and marks=={(v,v+1):1000 for v in range(1,500)}
    O=[0]+[v[1] for v in g.items]
    P=[0]+[v[2] for v in g.items]
    X,Y=list(range(2,17,2)),list(range(18,501,2))
    def materialize(v):
        word=list(range(1,501))
        word[1::2]=v
        return word
    def inspect(v):
        w=materialize(v)
        record=g.judge(" ".join(map(str,w)).encode("ascii"))
        assert record["valid"]
        future,fee=0,0
        for i in reversed(w):
            fee+=P[i]+O[i]*(future+1)
            future+=P[i]
        assert fee==record["cost"]
        return record
    low,high=inspect(Y+X),inspect(X+Y)
    L=low["cost"]
    delta=high["cost"]-L
    w=[]
    for i,x in enumerate(X,1):
        row=[]
        for j,y in enumerate(Y,1):
            h=2*(i+j)-1
            row.append(O[x]*(P[y]+P[h])+O[h]*(P[y]-P[x])-O[y]*(P[x]+P[h]))
        w.append(row)
    assert min(map(min,w))>0 and sum(map(sum,w))==delta
    classes=[(8,242,242,X+Y,1)]
    for a in range(8):
        for b in range(242):
            # a = initial X's. b = final Y's. l = count of Y's after X1.
            ways=comb(248-a-b,7-a)
            if a:
                classes.append((a,b,242,X[:a]+Y[:242-b]+X[a:]+Y[242-b:],ways))
                continue
            def row(l):
                return Y[:242-l]+X[:1]+Y[242-l:242-b]+X[1:]+Y[242-b:]
            if b<=87:
                marked=comb(93-b,6)
                classes.append((0,b,87,row(87),marked))
                ways-=marked
            if ways:
                h=b+int(b==87)
                classes.append((0,b,h,row(h),ways))
    assert sum(c[-1] for c in classes)==comb(250,8)
    reports=[]
    slacks=[]
    for a,b,l,v,count in classes:
        assert count>0
        d=inspect(v)
        risk=2000*(a+b)-1000*int(b>0)+tag1*int(l==87)+tag8*int(b==86)
        assert d["risk_milli"]==risk and d["quality_milli"]==g.Q+100*risk
        cost=L+sum(map(sum,w[:a]))+sum(sum(t[242-b:]) for t in w[a:])
        if a==0:
            cost+=sum(w[0][242-l:242-b])
        assert d["cost"]==cost
        proof=(cost-L)*499000-delta*risk
        if v not in [X+Y,Y+X]:
            assert proof>0
            slacks.append(proof)
        lo,hi=exact_score(cost,risk,g.Q+100*risk,g.Q+49900000,g.B)
        reports.append(((a,b,l),d,lo,hi))
    peak,=[z for z in reports if z[0]==(0,86,87)]
    base=[r for r in reports if r[0] in [(0,0,0),(8,242,242)]]
    lower=peak[2]-max(r[3] for r in base)
    upper=peak[3]-max(r[2] for r in base)
    margin=peak[2]-max(r[3] for r in reports if r!=peak)
    assert margin>0
    def compact(r):
        return {"a_b_l":r[0],"judge":r[1],"points_interval":[decimal(r[2]),decimal(r[3])]}
    return {"sha256_unpacked":sha256(raw).hexdigest(),
            "total_words":comb(250,8),"classes":len(classes),"min_strict_slack":min(slacks),
            "true_winner":compact(peak),"supported":[compact(z) for z in base],
            "other_class_margin":decimal(margin),"absolute_gap":[decimal(lower),decimal(upper)]}


def run(create):
    result={}
    with TemporaryDirectory(dir=HERE,prefix="fine-") as tmp:
        for name in ("one","double"):
            path=HERE/(name+".in.gz")
            raw=data(name=="double")
            if create:
                with path.open("xb") as f:
                    f.write(gzip.compress(raw,mtime=0))
            assert gzip.decompress(path.read_bytes())==raw
            result[name]=verify(raw,Path(tmp)/"input.txt")
    return result


if __name__=="__main__":
    print(json.dumps(run(sys.argv[1:]==["--write-new"]),indent=2))
