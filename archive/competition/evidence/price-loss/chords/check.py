"""Exact menu certificates for the two fixed native input files. No solver entry point."""
import gzip
from hashlib import sha256
from itertools import combinations
import json
from math import comb
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

from fixtures import HERE,render

JUDGE=HERE.parents[1]/"structural-discovery"/"scripts"
assert sha256((JUDGE/"judge.py").read_bytes()).hexdigest()=="90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3"
sys.path.insert(0,str(JUDGE))
from judge import Instance

PREC=24
SCALE=10**PREC


def exact_score(c,r,q,h,b):
    # Taylor partial sums for exp(-a/d) at degrees 36 (upper) and 37 (lower).
    a,d = 500000*c+r*b, 500000*b
    assert 0<=a<=2*d and q>0 and h>=q
    num=den=power=1
    for j in range(1,38):
        power *= -a
        num=num*d*j+power
        den*=d*j
        if j==36:
            upper=(SCALE*100*q*num+h*den-1)//(h*den)
    lower=SCALE*100*q*num//(h*den)
    assert 0<=upper-lower<=2
    return lower,upper


def decimal(z):
    return f"{z//SCALE}.{z%SCALE:0{PREC}d}"


def check(raw,path,even,mini,variant=None):
    path.write_bytes(raw)
    g=Instance(path)
    n=g.n
    m=n//2
    assert 1<=n<=500 and n==2*m and g.L==1 and 1<=g.B<=10**15
    assert all(re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?",w) for line in
               raw.splitlines()[n+1:3*n+1] for w in line.split())
    assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and t==1
               for q,o,p,t in g.items)
    assert all(0<=risk<=1000 and gain==100*risk for risk,gain in zip(g.R,g.S,strict=True))
    variables=[i for i in range(n) if g.windows[i]==(1,n)]
    pins=sorted(set(range(n))-set(variables))
    assert len(variables)==m and all(g.windows[i]==(i+1,i+1) for i in pins)
    assert variables==list(range(int(even),n,2))
    assert len(g.edges)==len(set(g.edges))==m-2
    arcs=dict(g.edges)
    a=next(j+1 for j,i in enumerate(variables) if i not in arcs)
    A,Y=variables[:a],variables[a:]
    b=len(Y)
    assert g.edges==list(zip(A,A[1:]))+list(zip(Y,Y[1:]))
    marker=3 if mini else 86
    bonus=473 if variant=="token" else 467
    expected={}
    for i in range(n-1):
        if even:
            expected[i,i+1]=1000
    if even:
        expected[pins[m-marker-1],A[-1]]=bonus
    else:
        for t,pin in enumerate(pins):
            for label in A if t<a else Y:
                expected[label,pin]=1000
            if t+1<m:
                for label in A if t+1<a else Y:
                    expected[pin,label]=1000
    assert all(g.R[i*n+j]==expected.get((i,j),0) for i in range(n) for j in range(n))
    assert not any(g.R[i*n+i] or g.S[i*n+i] for i in range(n))
    out=[row[1] for row in g.items]
    price=[row[2] for row in g.items]
    assert all(out[i]==50000*int(i in (A if even else A[:1]))-int(variant=="tight" and i==A[0])
               for i in range(n))
    assert all(price[v]==1 for v in A)
    def word(v):
        z=list(range(n))
        for j,label in zip(variables,v,strict=True):
            z[j]=label
        return z
    def direct(v):
        w=word(v)
        c=sum(price)
        after=0
        for i in reversed(w):
            c += out[i]*(after+1)
            after += price[i]
        r=sum(g.R[n*i+j] for i,j in zip(w,w[1:]))
        return c,r
    def native(v):
        z=word(v)
        d=g.judge(" ".join(str(i+1) for i in z).encode("ascii"))
        assert d["valid"] and direct(v)==(d["cost"],d["risk_milli"])
        assert d["quality_milli"]==g.Q+100*d["risk_milli"]
        return d
    lo,hi=direct(Y+A)[0],direct(A+Y)[0]
    cap=(n-1)*1000
    assert hi<=g.B
    if variant=="token":
        assert lo*187134800000==(hi-lo)*867839
    w=[[out[l]*(price[h]+price[pins[i+j+int(even)]]) for j,h in enumerate(Y)]
       for i,l in enumerate(A)]
    assert sum(map(sum,w))==hi-lo
    def compact(v):
        if even:
            x=v.index(Y[0])
            y=m-1-v.index(A[-1])
            assert 0<=x<=a and 0<=y<=b
            r=1000*(2*x+2*y-int(y>0))+bonus*(y==marker)
        else:
            x=sum(i in A for i in v[:a])
            y=v.index(A[0])
            r=1000*(4*x-int(y==0))
        return x,y,r
    classes=[]
    if even:
        if not variant:
            assert all(price[u]>=price[v] for u,v in zip(pins[1:],pins[2:]))
        for x in range(a):
            for y in range(b):
                z=A[:x]+Y[:b-y]+A[x:]+Y[b-y:]
                c=lo+sum(map(sum,w[:x]))+sum(sum(row[b-y:]) for row in w[x:])
                classes.append((x,y,z,c,comb(m-x-y-2,a-x-1)))
        classes.append((a,b,A+Y,hi,1))
    else:
        for x in range(a+1):
            for y in (range(a-x+1) if x else [b]):
                z=Y[:y]+A[:x]+Y[y:a-x]+A[x:]+Y[a-x:]
                c=lo+sum(w[0][y:])
                weight=comb(a,x)*(comb(a-y-1,x-1) if x else 1)
                classes.append((x,y,z,c,weight))
    assert sum(d[-1] for d in classes)==comb(m,a)
    compact_cost={}
    nonzero=[]
    records=[]
    for x,y,v,c,weight in classes:
        i,j,r=compact(v)
        assert (i,j)==(x,y)
        d=native(v)
        assert (d["cost"],d["risk_milli"])==(c,r)
        assert lo<=c<=hi and 0<=r<=cap
        gap=(c-lo)*cap-r*(hi-lo)
        if v not in (A+Y,Y+A):
            assert gap>0, (x,y,gap,n)
            nonzero.append(gap)
        compact_cost[x,y]=c
        low,high=exact_score(c,r,g.Q+100*r,g.Q+100*cap,g.B)
        records.append(((x,y),v,weight,d,low,high))
    if mini:
        for take in combinations(range(m),a):
            left,right=iter(A),iter(Y)
            v=[next(left if i in take else right) for i in range(m)]
            x,y,r=compact(v)
            c,actual=direct(v)
            assert actual==r and c>=compact_cost[x,y]
            assert (c-lo)*cap-r*(hi-lo)>0 or v in (A+Y,Y+A)
            native(v)
        return {"n":n,"all_words":comb(m,a),"classes":len(records)}
    target=(0,86) if even else (43,82)
    winner,=[t for t in records if t[0]==target]
    endpoints=[t for t in records if t[1] in (A+Y,Y+A)]
    assert len(endpoints)==2 and winner[4]>max(t[5] for t in records if t[0]!=target)
    margin=winner[4]-max(t[5] for t in records if t[0]!=target)
    lower=winner[4]-max(t[5] for t in endpoints)
    upper=winner[5]-max(t[4] for t in endpoints)
    def trim(t):
        return {"xy":t[0],"judge":t[3],"score_bounds":[decimal(t[4]),decimal(t[5])]}
    return {"input_sha":sha256(raw).hexdigest(),"n":n,"r":a,"b":b,"quality_milli":g.Q,
            "geometry":comb(m,a),"classes":len(records),"min_positive_slack":min(nonzero),
            "witness":trim(winner),"endpoint_results":[trim(t) for t in endpoints],
            "margin_other_classes_at_least":decimal(margin),
            "absolute_gap_bounds":[decimal(lower),decimal(upper)],
            "winning_words":1 if even else winner[2]}


def run():
    result={}
    with TemporaryDirectory(dir=HERE,prefix="read-") as folder:
        for name in ("odd","even"):
            raw=gzip.decompress((HERE/(name+".in.gz")).read_bytes())
            assert raw==render(name=="even")
            path=Path(folder)/"test.in"
            result[name]=check(raw,path,name=="even",False)
            result[name+"_small"]=check(render(name=="even",True),path,name=="even",True)
    return result


def refined():
    result={}
    with TemporaryDirectory(dir=HERE,prefix="read-") as folder:
        for name in ("token","tight"):
            raw=gzip.decompress((HERE/(name+".in.gz")).read_bytes())
            assert raw==render(True,variant=name)
            result[name]=check(raw,Path(folder)/"test.in",True,False,name)
    return result


if __name__=="__main__":
    print(json.dumps(refined() if sys.argv[1:]==["--refined"] else run(),indent=2))
