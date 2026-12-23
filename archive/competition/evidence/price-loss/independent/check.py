"""Independent legality, strict dominance and score checks of the given graphs."""
from fractions import Fraction as F
from itertools import permutations,product
from hashlib import sha256
import json

import inputs
from audit import interval,parse,bounded
from inputs import ROOT
from constant import texpo


def common(data):
    n,B,jobs,edges,windows=data
    assert set(windows)==set(jobs)==set(range(1,n+1))
    assert 1<=n<=500 and 1<=B<=10**15
    for q,o,p,w in jobs.values():
        assert 0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=w<=10000
    for (a,b),(g,r) in edges.items():
        assert 0<=g<=100000 and 0<=r<=1000 and a!=b and a in jobs and b in jobs
    U=sum(v[0] for v in jobs.values())+100000*(n-1)

    def evaluate(word):
        assert len(word)==n and set(word)==set(jobs)
        X,C,R=0,0,0
        length,prior=1,None
        for i,j in enumerate(word,1):
            assert windows[j][0]<=i<=windows[j][1]
            q,o,p,w=jobs[j]
            g,r=edges.get((prior,j),(0,0))
            X+=q+g
            C+=length*p+o*w
            R+=r
            length+=o
            prior=j
        assert 0<X<=U and 0<C<=B and 0<=R<=1000*(n-1)
        lo,hi=interval(F(C,B)+F(R,500000))
        return (X,C,R),(lo*100*X/U,hi*100*X/U)
    return evaluate,U


def audit_pairs(n,variable,save_raw,close=False):
    data=inputs.pair_input(n,variable,close)
    if save_raw:
        raw=inputs.stream(data)
        data=parse(raw)
    _,B,jobs,edges,windows=data
    evaluate,U=common(data)
    swaps={}
    for a,(i,j) in windows.items():
        assert 1<=i<=a<=j<=n and j-i<=1
        if i!=j:
            assert windows[i]==windows[j]==(i,j)
            swaps[a]=i+j-a
    single={}
    for i,j in swaps.items():
        if i<j:
            out1,in1=jobs[i][1:3]
            out2,in2=jobs[j][1:3]
            single[i]=[0,out2*in1-out1*in2,0]
    for i in range(1,n):
        a,b=i,i+1
        x,y=swaps.get(a,a),swaps.get(b,b)
        g00=edges.get((a,b),(0,0))
        g11=edges.get((x,y),(0,0))
        if x==b:
            for j,k in ((0,0),(2,1)):
                single[i][j]+=g11[k]-g00[k]
        else:
            g01=edges.get((a,y),(0,0))
            g10=edges.get((x,b),(0,0))
            for j,k in ((0,0),(2,1)):
                assert g11[k]+g00[k]==g10[k]+g01[k]
                if x!=a:
                    single[min(x,a)][j]+=g10[k]-g00[k]
                if y!=b:
                    single[min(y,b)][j]+=g01[k]-g00[k]
    active=sorted((i for i,v in single.items() if any(v)),
                  key=lambda i:single[i][2],reverse=True)
    assert len(active)==2
    i,j=active
    x,y=single[i],single[j]
    assert x[0]>y[0]>0 and x[2]>y[2]>0
    # If y has lower/better unit prices, it comes first. A simultaneous
    # switch tie cannot expose the other corner.
    first,second,hidden=(x,y,"01") if x[0]*y[2]>y[0]*x[2] else (y,x,"10")
    assert first[0]*second[2]>second[0]*first[2]
    assert first[0]*second[1]>=second[0]*first[1]

    rows={}
    for l,r in product((0,1),repeat=2):
        word=list(range(1,n+1))
        for h,bit in ((i,l),(j,r)):
            if bit:
                word[h-1],word[h]=word[h],word[h-1]
        rows[f"{l}{r}"]=evaluate(word)
    base=rows["00"][0]
    for key,(val,_) in rows.items():
        assert val==tuple(a+int(key[0])*b+int(key[1])*c for a,b,c in zip(base,x,y))
    assert base[1]+sum(max(0,row[1]) for row in single.values())<=B
    supported={w:s for w,(_,s) in rows.items() if w!=hidden}
    champion=rows[hidden][1]
    lo=champion[0]-max(h for _,h in supported.values())
    hi=champion[1]-max(l for l,_ in supported.values())
    assert 0<lo<hi
    if not variable:
        cert=inputs.certificate(n)
        t,m,side,L,W,X,den=cert["tuple"].values()
        assert (U,B)==(den,10**15)
        assert all(v[0][1]==n for v in rows.values())
        assert x==[L,0,t] and y==[L-W if side else W,0,t-m if side else m]
        assert hidden==("10" if side else "01")
        assert rows["01" if side else "00"][0][0]==X
        f0,f1=texpo(F(n,B))
        assert lo<=f1*F(cert["upper_no_fee"]) and hi>=f0*F(cert["lower_no_fee"])
        assert hi-lo<F(1,10**18)
    elif close:
        assert (U,B)==(100000*(n-1),12555223)
        assert base==(283827,125223+n-500,0)
        assert x==[300000,8980000,3000] and y==[115256,3450000,1153]
    else:
        assert (U,B)==(100000*(n-1),12374286)
        assert base==(283853,124286+n-500,0)
        assert x==[300000,8850000,3000] and y==[115254,3400000,1153]
    mode="equal-fee" if not variable else "close" if close else "fee-changing"
    result=dict(n=n,mode=mode,B=B,U_milli=U,
                active=[i,j],points_covered=str(2**len(single)),hidden=hidden,
                moments_X_C_R={w:v[0] for w,v in rows.items()},
                raw_scores={w:bounded(*v[1]) for w,v in rows.items()},loss=bounded(lo,hi))
    if save_raw:
        result["sha256"]=sha256(raw).hexdigest()
    return result


def audit_triple(size=500,save_raw=True):
    data=inputs.triple_input(size)
    if save_raw:
        raw=inputs.stream(data)
        data=parse(raw)
    n,B,jobs,edges,windows=data
    evaluate,U=common(data)
    # Fixed two contacts bracket the changing triple. Verify every
    # irrelevant pair direction really has identical metrics.
    if n==500:
        for i in range(1,495,2):
            assert windows[i]==windows[i+1]==(i,i+1)
            assert jobs[i]==jobs[i+1]==[0,0,1,1]
            assert edges.get((i,i+1),(0,0))==edges.get((i+1,i),(0,0))
        assert all(windows[i]==(i,i) for i in (495,496,500))
        assert all(a>=496 or (abs(a-b)==1 and min(a,b)%2==1) for a,b in edges)
    else:
        assert all(windows[i]==(i,i) for i in [*range(1,n-3),n])
    rows={}
    for seq in permutations((n-3,n-2,n-1)):
        if all(windows[a][0]<=i<=windows[a][1] for i,a in enumerate(seq,n-3)):
            word=list(range(1,n-3))+list(seq)+[n]
            rows[''.join("ABC"[v-n+3] for v in seq)]=evaluate(word)
    assert set(rows)=={"ABC","BAC","BCA","CBA"}
    x0,c0,r0=rows["ABC"][0]
    x1,c1,r1=rows["CBA"][0]
    assert (x0,c0,r0)==(229962,213499+n-500,0)
    assert (x1,c1,r1)==(629962,840227499+n-500,4000)
    assert rows["BAC"][0]==(396625,350213499+n-500,1667)
    for key in ("BAC","BCA"):
        x,c,r=rows[key][0]
        f=F(x-x0,x1-x0)
        assert 0<f<1 and c>c0+f*(c1-c0) and r>=r0+f*(r1-r0)
    lo=rows["BAC"][1][0]-max(rows[w][1][1] for w in ("ABC","CBA"))
    hi=rows["BAC"][1][1]-max(rows[w][1][0] for w in ("ABC","CBA"))
    assert lo>0 and rows["BCA"][1][1]<rows["BAC"][1][0]
    return dict(n=n,mode="triple",B=B,sha256=sha256(raw).hexdigest() if save_raw else None,U_milli=U,
                points_covered=str(4*2**(247 if n==500 else 0)),hidden="BAC",
                moments_X_C_R={w:v[0] for w,v in rows.items()},
                raw_scores={w:bounded(*v[1]) for w,v in rows.items()},loss=bounded(lo,hi))


def main():
    assert __debug__
    rows=[audit_pairs(500,True,True),audit_triple(),audit_pairs(500,True,True,True)]
    for n in range(8,500):
        full=n in (8,9)
        more=[audit_pairs(n,True,full),audit_triple(n,full),audit_pairs(n,True,full,True)]
        if full:
            rows.extend(more)
    for n in range(4,501):
        full=n in (4,5,6,7,8,143,144,248,249,497,498,500)
        row=audit_pairs(n,False,full)
        if full:
            rows.append(row)
    for row in rows:
        print(row["mode"],row["n"],row["loss"])
    (ROOT/"witnesses.json").write_bytes((json.dumps(rows,indent=2)+"\n").encode("ascii"))


if __name__=="__main__":
    main()
