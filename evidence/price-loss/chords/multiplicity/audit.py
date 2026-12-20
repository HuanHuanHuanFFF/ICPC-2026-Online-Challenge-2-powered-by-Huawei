"""Read back each fixed native graph, check all marker identities and evaluate boundary words."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations,permutations
from math import factorial
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json

from many import HERE,SLOTS,HOT,TAIL,START,END,VARS,ORDER,f,make
from verify import Instance,check_word,show,nexp,CL,CH,CM,D,W,N,LOW,HI,SIDE,GAMMA

MODES={"many":"paired","flat":"flat","one":"one"}
SHA={"many":"61ed8360f771db2753d91c910382ceeededecadc1685ef5912d8760a89eabd36",
     "flat":"1795f267eb00d5f400a627c454da827733938c0cc2a863c68f681e00d130539c",
     "one":"18042649cd547bce216d32bc20daa4328a78e9b60b0f02b2709ea087876803a5"}


def structure(doc,base,rows,label):
    low,high,side,mid=rows
    assert (doc.n,doc.L,doc.B,doc.Q)==(500,1,CH,6094284)
    assert 1<=doc.B<=10**15 and doc.items==base.items and doc.windows==base.windows
    assert len(doc.edges)==len(set(doc.edges))==474
    assert all(0<=i<j<500 for i,j in doc.edges)
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(doc.S,doc.R,strict=True))
    assert not any(doc.S[501*i] or doc.R[501*i] for i in range(500))
    assert all(1<=a<=b<=500 for a,b in doc.windows)
    assert START==(*range(17,29,2),*range(31,95,2),*range(96,180,2))
    assert tuple(i+1 for i in START)==END
    assert VARS==tuple(range(489,501))
    assert all(doc.items[v-1][1:]==(50000,1,1) for v in VARS)
    # Independently contract adjacent pairs to verify the required complete comparisons.
    chain=[(f(j),f(j+1)) if j in START else (f(j),)
           for j in range(1,237) if j not in END and j!=16]
    arrows={(i,j) for a,b in zip(chain,chain[1:]) for i in a for j in b}
    arrows.update(ORDER)
    arrows.update({(f(15),f(16)),(f(16),f(236))})
    arrows.update((f(236),f(j)) for j in range(237,252))
    high_pos={v:i for i,v in enumerate(high,1)}
    arrows.update((i,j) for i,j in combinations([f(j) for j in range(237,252)],2)
                  if high_pos[i]<high_pos[j])
    assert arrows=={(a+1,b+1) for a,b in doc.edges}
    tags={(i//500+1,i%500+1):(g,r) for i,(g,r) in enumerate(zip(doc.S,doc.R,strict=True)) if g or r}
    for u,v in zip(high,high[1:]):
        assert tags.pop((u,v))==(100000,1000)
    for j in range(237,250):
        assert tags.pop((f(j)-1,f(j)))==(76839+int(j<=241),0)
    for j in range(484,487):
        assert tags.pop((j,j+1))==(100000,0)
    def mark(j,v,g,r):
        k=f(j)
        assert (doc.windows[k-2],doc.windows[k])==((k-1,k-1),(k+1,k+1))
        a,b=tags.pop((k-1,v)),tags.pop((v,k+1))
        assert a[0]+b[0]==g and a[1]+b[1]==r
    mark(16,f(16),90000,0)
    mark(30,f(30),110000,0)
    mark(233,f(16),200000,0)
    for j in range(17,234):
        value=47200
        if label=="many":
            value+=int(j in START)-int(j in END)
        elif label=="one" and j==17:
            value+=1
        mark(j-1,f(j),value,2000)
    assert tags.pop((6,487))==tags.pop((487,7))==(87500,675)
    mark(16,f(15),50000,350)
    mark(17,f(16),98000,400)
    for j in range(17,182):
        g,r=(21200,154) if j<=30 else (22800,234)
        double=j in START or j in END
        trigger=j+int(j in START)+1+int(j>=95)
        mark(trigger,f(j),g*(1+double),r*(1+double))
        assert doc.items[f(j)-1][1:]==(0,10000,1)
    mark(96,488,130000,900)
    for j in SLOTS:
        for v in VARS:
            mark(j,v,144821+int(j<=188),748)
            l,r=doc.windows[v-1]
            assert l<=f(j)<=r
    assert not tags
    at={v:i for i,v in enumerate(mid,1)}
    for j in START:
        i,k=f(j),f(j+1)
        assert at[k]-at[i]==2
        for v in (i,k):
            l,r=doc.windows[v-1]
            assert l<=at[i] and at[k]<=r and l<=i<k<=r
    assert set(mid[f(i)-1] for i in SLOTS)==set(VARS)
    assert mid[6]==487 and mid[f(96)-1]==488


def swap(row,marks):
    at={v:i for i,v in enumerate(row)}
    other=row.copy()
    for j in marks:
        a,b=at[f(j)],at[f(j+1)]
        other[a],other[b]=other[b],other[a]
    return other


def thirteen_all():
    # Place all but X1 first. Exactly thirteen hot tasks precede every reversed pair.
    hot={j:486+v for j,v in enumerate(HOT[:13],1)}
    hot[193]=487
    row=list(range(1,501))
    cold=iter([f(i) for i in range(1,237)]+[f(236+j) for j in TAIL])
    for j in range(1,266):
        row[f(j)-1]=hot[j] if j in hot else next(cold)
    row=swap(row,START)
    assert all(row[f(j+14)-1]==f(j) for j in START)
    return row


def inspect(doc,orders,label):
    low,high,side,mid=orders
    unit=int(label=="one")
    gamma=GAMMA+F(HI*unit,W*434000)
    assert F(998,1000)>F(D,CH)*gamma/(1-gamma)
    def row(word):
        rec,score,(jr,jp,ju)=check_word(doc,word)
        a,b=F(rec["judge"]["cost"]-CL,D),F(rec["judge"]["risk_milli"],HI)
        jp+=unit*(b-a)*F(HI,434000)
        ju+=unit*(1-a)
        rec["planes"]=[str(jr),str(jp),str(ju)]
        return rec,score,(jr,jp,ju)
    saved={}
    exact={}
    for name,word in zip(("L","H","U","M"),orders,strict=True):
        rec,score,checks=row(word)
        if name=="M":
            assert min(checks)>0
        else:
            assert min(checks)==0 and checks[1]==0
        saved[name]=rec
        exact[name]=score
    assert saved["U"]["g"]==LOW+SIDE+unit
    assert saved["U"]["judge"]["risk_milli"]==434000
    assert saved["M"]["judge"]["cost"]==CM and saved["M"]["g"]==18130457
    assert saved["M"]["judge"]["risk_milli"]==171466
    assert exact["H"][0]>max(exact["L"][1],exact["U"][1])
    low_rows=[]
    for k in range(81):
        rec,score,(jr,jp,ju)=row(swap(low,START[:k]))
        assert rec["judge"]["cost"]==CL and rec["judge"]["risk_milli"]==2000*k
        assert rec["g"]==LOW+(47200-int(label=="many"))*k
        assert jp=={"many":F(k),"flat":F(0),"one":F(k,217)}[label]
        if k:
            assert min(jr,ju)>0 and low_rows[-1][1]<score[0]
        low_rows.append(score)
        if k in (1,80):
            saved["cheap_"+str(k)]=rec
    assert (47200-1)*250>N-W+47200*80
    assert low_rows[-1][1]<exact["M"][0] and low_rows[-1][0]>exact["H"][1]
    for j in START:
        assert row(swap(mid,[j]))[1]==exact["M"]
    for a in permutations((495,496)):
        for b in permutations((497,498,499,500)):
            trial=swap(mid,START)
            for slot,v in zip(SLOTS,(494,*a,*b,*range(493,488,-1)),strict=True):
                trial[f(slot)-1]=v
            rec,score,checks=row(trial)
            assert score==exact["M"] and min(checks)>0
    saved["all_reversed"]=rec
    rec,_,checks=row(thirteen_all())
    assert min(checks)>1
    saved["all_eighty_early"]=rec
    winners=2**80+2 if label=="flat" else 3
    visible=low_rows[-1] if label=="flat" else exact["H"]
    gap=show(exact["M"][0]-visible[1],exact["M"][1]-visible[0],n=35)
    loss=(exact["M"][0]-visible[1],exact["M"][1]-visible[0])
    return dict(visible_count=winners,records=saved,gap=gap),loss


def run():
    with TemporaryDirectory(dir=HERE,prefix="verify-") as directory:
        path=Path(directory)/"case.in"
        path.write_bytes(gzip.decompress((HERE.parent/"rigidity"/"attain.in.gz").read_bytes()))
        base=Instance(path)
        docs={}
        result={}
        loss={}
        for label,mode in MODES.items():
            raw,orders=make(mode)
            assert gzip.decompress((HERE/(label+".in.gz")).read_bytes())==raw
            assert sha256(raw).hexdigest()==SHA[label]
            path.write_bytes(raw)
            docs[label]=Instance(path)
            structure(docs[label],base,orders,label)
            result[label],loss[label]=inspect(docs[label],orders,label)
            result[label]["input_sha"]=SHA[label]
    flat,one=docs["flat"],docs["one"]
    assert flat.R==one.R and flat.edges==one.edges
    cells=[(i//500+1,i%500+1,a,b) for i,(a,b) in enumerate(zip(flat.S,one.S,strict=True)) if a!=b]
    assert cells==[(16,19,23600,23601)]
    assert result["many"]["gap"]==result["one"]["gap"]
    diff=show(loss["one"][0]-loss["flat"][1],loss["one"][1]-loss["flat"][0],n=35)
    ratio=F(N-W,W)
    span=F(D,CH)+F(998,1000)
    assert 0<1/span-ratio<1
    bound=100*F(W,N)/span*nexp(F(CL,CH)+1-span*ratio+span/W)[1]
    assert bound<F("21.774549")
    assert F(result["one"]["records"]["M"]["score"][0])>F("21.774549")
    count=factorial(12)*2*factorial(4)//factorial(7)
    assert count==4561920 and count*2**80>2**102
    return {"hot_orders":count,"champions":count*2**80,"one_cell":cells,
            "gap_jump":diff,"nonfamily_bound":"21.774549","fixtures":result}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
