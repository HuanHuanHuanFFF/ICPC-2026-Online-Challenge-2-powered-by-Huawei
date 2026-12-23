"""Independent audit of the single frozen frame. No author source is imported."""
from collections import Counter, defaultdict
from hashlib import sha256
from itertools import permutations
from pathlib import Path
import json
import re

import gzip

HERE = Path(__file__).resolve().parent
SOURCE = HERE.parent/"angular/contact-edge/frame.in.gz"
EXPECTED = "da043287c13f4837dfbc3da3f909e58d93cc9c5f3a30b7f5d9c2781979212ebd"


def digest(payload):
    return sha256(payload).hexdigest()


def parse(source):
    raw = gzip.decompress(source.read_bytes())
    assert digest(raw)==EXPECTED
    it = iter(raw.split())
    def integer(low,high):
        x=next(it)
        assert x.isdigit() and low<=int(x)<=high
        return int(x)
    def real(high):
        s=next(it)
        assert re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?",s)
        i,_,f=s.partition(b".")
        x=int(i)*1000+int(f.ljust(3,b"0"))
        assert 0<=x<=high*1000
        return x
    n,L,budget=integer(1,500),integer(1,200000),integer(1,10**15)
    assert (n,L,budget)==(500,1,1221457089659)
    tasks=[None]+[(real(100),integer(0,50000),integer(1,10000),integer(1,10000))
                  for _ in range(n)]
    S,R=([[0]*(n+1)]+[[0]+[real(cap) for _ in range(n)] for _ in range(n)]
         for cap in (100,1))
    arrows=[(integer(1,n),integer(1,n)) for _ in range(integer(0,5000))]
    windows=[None]+[(integer(1,n),integer(1,n)) for _ in range(n)]
    assert next(it,None) is None
    assert len(arrows)==len(set(arrows))
    assert set(arrows)=={(i,i+1) for i in [*range(1,24),48,49,*range(51,274)]}
    for i,(q,o,p,out) in enumerate(tasks[1:],1):
        assert q==18010 and out==1
        if i<=24:
            assert (p,o)==(1,[2486,*([4900]*16),*([50000]*7)][i-1])
            assert windows[i]==(1,447+2*i)
        else:
            assert o==0
        if 25<=i<=50:
            assert windows[i]==(1,500)
        elif 51<=i<=274:
            k=i-50
            assert p==9999 and windows[i]==(23+k if k<=24 else 47+2*(k-24),47+2*k)
        elif i>=275:
            k=i-274
            place=46+2*k+int(k>224)
            assert windows[i]==(place,place)
            assert p==(3017 if k==45 else 10000 if 46<=k<=68 else 1)
    return tasks,S,R,arrows,windows,budget


def matrices(tasks,S,R):
    # Reconstruct every nonzero contact. Values are (gain/100 milli,private risk).
    table={}
    def arc(i,j,u=0,bad=0):
        assert (i,j) not in table and i!=j
        table[i,j]=(100*u,u+bad)
    for i in range(1,24):
        arc(i,i+24,1000)
        arc(i+24,i+1,1000)
    arc(24,275,1000)
    for i in range(1,225):
        arc(274+i,50+i,1000)
        if i<224:
            arc(50+i,275+i,1000)
    for f in range(25,51):
        arc(274,f,1000)
        for h in range(25,f):
            arc(f,h,0,1)
        if f!=50:
            arc(f,51,0,1)
        for i,j,valid in ((f,499,38<=f<=45 or f==48),
                          (499,f,25<=f<=33 or f in (46,49)),
                          (f,500,25<=f<=33 or f in (46,49)),
                          (500,f,34<=f<=37 or f in (47,50))):
            if not valid:
                arc(i,j,0,1)
            else:
                if f>=48:
                    amount=1000
                else:
                    div=10 if (i==499 or j==500) else 5
                    assert (tasks[f][2]-1)%div==0
                    amount=(tasks[f][2]-1)//div
                arc(i,j,amount)
    counts=Counter()
    for i in range(1,501):
        for j in range(1,501):
            assert (S[i][j],R[i][j])==table.get((i,j),(0,0)),(i,j,S[i][j],R[i][j])
            counts["gain" if S[i][j] else "risk_only" if R[i][j] else "zero"]+=1
    assert counts["gain"]==553 and counts["risk_only"]==417
    return counts


def tails(tasks,S,R):
    by_units={}
    counts=Counter()
    example={}
    for tail in permutations(range(25,51),3):
        a,b,c=tail
        ends=[(a,499),(499,b),(b,500),(500,c)]
        u=sum(S[i][j] for i,j in ends)//100
        debt=sum(R[i][j] for i,j in ends)-u
        extra=sum(tasks[x][2]-1 for x in tail)-5*u
        counts["all"]+=1
        if extra<0:
            counts["unrestricted_negative"]+=1
            example.setdefault("negative",tail)
        left=[f for f in range(25,51) if f not in tail]
        if [q for q in (*left,*tail) if q>=48]!=[48,49,50]:
            continue
        counts["ordered"]+=1
        assert extra>=0 and debt>=0
        if not extra:
            counts["equal_fee"]+=1
            if debt:
                example.setdefault("equal_fee_illegal_contact",tail)
            if not debt:
                counts["equal_fee_clean_tail"]+=1
                if 50 not in tail:
                    assert u not in by_units
                    by_units[u]=tail
                else:
                    assert left[-1]<50 and R[left[-1]][51]==1
                    counts["caught_at_prefix"]+=1
                    example.setdefault("caught_at_prefix",tail)
    assert set(by_units)=={5*j-j%2 for j in range(400)}
    counts["clean"] = len(by_units)
    return by_units,dict(counts=counts,examples=example)


def front(tasks):
    # DP over a relaxation of the *first 47 positions* of this one frame.
    # Count possible credit only from adjacent categories, not token identity.
    outputs=[0]+[v[1] for v in tasks[1:25]]
    volume=sum(outputs)
    bonus=5000*volume
    states={(0,0,"."):0}
    for j in range(1,48):
        nxt=defaultdict(lambda:-1)
        for (x,z,last),credit in states.items():
            f=(j-1)-x-z
            if x<24:
                key=(x+1,z,"X")
                e=credit+9999*outputs[x+1]*z+bonus*int(last=="F" and x>=1)
                nxt[key]=max(nxt[key],e)
            if f<23:
                key=(x,z,"F")
                e=credit+bonus*int(last=="X" and x<24)
                nxt[key]=max(nxt[key],e)
            if j>=24:
                key=(x,z+1,"B")
                nxt[key]=max(nxt[key],credit)
        states=nxt
    cover=defaultdict(lambda:-1)
    for (x,z,last),v in states.items():
        if x==24:
            v+=bonus*int(last=="X")
            # The unique all-high front is checked separately.
            v=min(v,9999*z*volume+46*bonus)
        cover[x,z]=max(cover[x,z],v)
    anchor=[0]
    for i in range(275,499):
        anchor.append(anchor[-1]+tasks[i][2])
    rows=[]
    for (x,z),max_credit in sorted(cover.items()):
        if x==0:
            assert z==24
            continue
        best=None
        for y in range(225-z):
            value=-max_credit-10000*y*volume
            for i,o in enumerate(outputs[1:],1):
                if i<=x:
                    value+=o*(224*9999+anchor[200+i])
                else:
                    assert 200+i-y>=1
                    value+=o*(9999*y+anchor[200+i]-anchor[200+i-y])
            if best is None or value<best[0]:
                best=(value,y)
        assert best[0]>0
        rows.append([x,z,max_credit,225-z,best[0],best[1]])
    return dict(coverage=sum(r[3] for r in rows),fields=["x","z","credit","tested","min","y"],
                weakest=min(r[4] for r in rows),rows=rows)


def validate(w,tasks,S,R,arrows,windows,budget):
    assert len(w)==500
    rank=[0]*501
    cost=s=r=0
    length=1
    prev=0
    for index,i in enumerate(w,1):
        assert 1<=i<=500 and not rank[i]
        rank[i]=index
        assert windows[i][0]<=index<=windows[i][1]
        _,o,p,q=tasks[i]
        cost+=length*p+q*o
        length+=o
        s+=S[prev][i]
        r+=R[prev][i]
        prev=i
    assert all(rank[i]<rank[j] for i,j in arrows)
    assert cost<=budget
    return cost,s,r


def all_words(parsed,tails_by_u):
    tasks,S,R,arrows,windows,budget=parsed
    v=sum(t[1] for t in tasks[1:])
    prices=sum(t[2] for t in tasks[1:])
    cap=(v+1)*prices+v
    assert cap<budget
    base=prices+v+sum(tasks[i][1]*(2*(24-i)+5) for i in range(1,25))
    prefix_price=[0]
    for i in range(275,499):
        prefix_price.append(prefix_price[-1]+tasks[i][2])
    trigger=[]
    summary=sha256()
    flat=sha256()
    samples={}
    nwords=0
    for y in range(201):
        before=list(range(51,275-y))+list(range(1,25))+list(range(275-y,275))
        # The first 24 coarse tasks are still in the unseparated prefix.
        assert before[:24]==list(range(51,75))
        middle=[a for z in zip(range(275,499),before[24:]) for a in z]
        extra=sum(tasks[i][1]*(prefix_price[200+i]-prefix_price[200+i-y]-y) for i in range(1,25))
        trigger.append(extra)
        for u in range(400):
            m=400*y+u
            units=5*m-m%2
            tail=tails_by_u[5*u-u%2]
            a,b,c=tail
            w=[i for i in range(25,51) if i not in tail]+before[:24]+middle+[a,499,b,500,c]
            physical=validate(w,*parsed)
            assert physical==(base+5*v*units+extra,100*units,units)
            payload=(" ".join(map(str,w))+"\n").encode()
            summary.update(payload)
            flat.update(("%d,%d,%d,%d\n"%(m,*physical)).encode())
            nwords+=1
            if m in (0,1,35127,35128,35129,53137,53138,53200,53599,53600,80399):
                samples[m]=dict(word=w,moments=physical,sha256=digest(payload))
    assert trigger[:134]==[0]*134 and min(trigger[134:])>=v
    high=[j for i in range(1,24) for j in (i,i+24)]+[24]
    high.extend(j for i in range(1,225) for j in (274+i,50+i))
    high.extend([48,499,49,500,50])
    high_score=validate(high,*parsed)
    assert high_score==(base+25*v*99800-722,49900000,499000)
    return dict(volume=v,price_sum=prices,budget=budget,unconditional_cap=cap,
                base_fee=base,high=high_score,high_word=high,high_sha256=digest((" ".join(map(str,high))+"\n").encode()),
                trigger=trigger,standard_count=nwords,word_sha256=summary.hexdigest(),
                moments_sha256=flat.hexdigest(),samples=samples)


if __name__=="__main__":
    assert __debug__
    parsed=parse(SOURCE)
    matrix=matrices(*parsed[:3])
    positions,tail=tails(*parsed[:3])
    prefix=front(parsed[0])
    words=all_words(parsed,positions)
    report=dict(input_sha256=EXPECTED,compressed_sha256=digest(SOURCE.read_bytes()),
                matrix=matrix,tail=tail,prefix=prefix,words=words)
    (HERE/"geometry.json").write_bytes((json.dumps(report,separators=(",",":"))+"\n").encode())
    print(matrix,tail)
    print("front",prefix["coverage"],prefix["weakest"],"baseline",words["base_fee"],"high",words["high"])
    print("words",words["standard_count"],words["word_sha256"])
