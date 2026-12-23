"""Independent checks of all 500 angle types in each native byte stream."""
from collections import Counter
from fractions import Fraction as F
from hashlib import sha256
from math import comb
from pathlib import Path
import json

import inputs
from audit import parse,interval,bounded

HERE=Path(__file__).resolve().parent
N = 500000


def check(name):
    raw=inputs.stream(inputs.instance(name))
    n,B,jobs,edges,windows=parse(raw)
    assert n==500 and n<=B<=10**15
    for q,o,p,w in jobs.values():
        assert q==0 and 0<=o<=50000 and 1<=p<=10000 and 1<=w<=10000
    for (a,b),(g,r) in edges.items():
        assert a!=b and 0<=g<=100000 and 0<=r<=1000
    for i in range(250):
        a,b=2*i+1,2*i+2
        assert windows[a]==windows[b]==(a,b)
    # Check additivity of every contact for both tables.
    for i in range(249):
        links=[edges.get((2*i+2-l,2*i+3+r),(0,0)) for l in (0,1) for r in (0,1)]
        for j in (0,1):
            a,b,c,d=(v[j] for v in links)
            assert a+d==b+c

    def read(flags):
        word=[2*i+1+(v^(i in flags)) for i in range(250) for v in (0,1)]
        assert set(word)==set(range(1,501))
        x=r=c=0
        length=1
        previous=None
        for pos,i in enumerate(word,1):
            assert windows[i][0]<=pos<=windows[i][1]
            q,o,p,w=jobs[i]
            g,v=edges.get((previous,i),(0,0))
            x+=q+g
            r+=v
            c+=length*p+o*w
            length+=o
            previous=i
        assert 0<x<=49900000 and 0<=r<=499000 and 0<c<=B
        return x,r,c

    base=read(set())
    delta=[tuple(v-u for u,v in zip(base,read({i}))) for i in range(250)]
    shape=Counter(delta)
    assert sorted(shape.values())==[1,249]
    leaf,exception=sorted(shape,key=shape.get,reverse=True)
    idx=delta.index(exception)
    rest=[i for i in range(250) if i!=idx]
    assert base[2]+sum(max(0,d[2]) for d in delta)<=B
    assert base[0]+sum(min(0,d[0]) for d in delta)>0
    scores={}
    total=0
    for j in range(2):
        for i in range(250):
            sample=set(rest[:i])
            if j:
                sample.add(idx)
            value=read(sample)
            assert value==tuple(v+i*l+j*e for v,l,e in zip(base,leaf,exception))
            x,r,c=value
            scores[i,j]=tuple(F(x,499000)*v for v in interval(F(c,B)+F(r,N)))
            total+=comb(249,i)
    assert total==2**250
    old=scores.pop((0,0))
    new=scores.pop((249,1))
    wing=(1,0) if name.startswith("lower-") else (248,1)
    high=scores.pop(wing)
    near=max(scores,key=lambda k:scores[k][1])
    low=scores[near]
    assert all(low[0]>v[1] for key,v in scores.items() if key!=near)
    assert new[0]>high[1] and high[0]>old[1] and old[0]>low[1]
    # Three threshold comparisons remain strict under rounding or truncation.
    digits=[]
    for score in (low,old,high,new):
        a,b=(round(v*10**10) for v in score)
        assert a==b
        digits.append(a)
    assert all(q-p>0 for p,q in zip(digits,digits[1:]))
    assert min(r[0]-l[1] for l,r in zip((low,old,high),(old,high,new)))>F(1,10**10)
    # For these homogeneous blocks a single type tests a whole size layer.
    # At each radius change the new type must adjoin the old size interval.
    a,b = (1,249) if wing==(1,0) else (0,248)
    assert b-a+1==249
    previous=old
    changes=[]
    recorded=[round(old[0]*10**10)]
    floor_recorded=[old[0]//F(1,10**10)]
    for key in sorted(scores,key=lambda k:scores[k][0],reverse=True):
        now=scores[key]
        delta=previous[0]-now[1]
        assert delta>0 and now[0]>0
        if key[1]==0:
            assert key==(a+1,0)
            a+=1
        else:
            assert key==(b-1,1)
            b-=1
        radius=max(1,b-a+1)
        changes.append((radius,delta,key,bounded(*now)))
        signaled=[round(v*10**10) for v in now]
        truncated=[v//F(1,10**10) for v in now]
        assert signaled[0]==signaled[1] and truncated[0]==truncated[1]
        recorded.append(signaled[0])
        floor_recorded.append(truncated[0])
        previous=now
        if radius==1:
            break
    assert [row[0] for row in changes]==list(range(248,0,-1))
    smallest=min(v for _,v,_,_ in changes)
    curve=dict(drops=len(changes),smallest_step_floor=bounded(smallest,smallest)[0],
               rounded_mergers=[249-i for i,(x,y) in enumerate(zip(recorded,recorded[1:])) if x==y],
               floor_mergers=[249-i for i,(x,y) in enumerate(zip(floor_recorded,floor_recorded[1:])) if x==y],
               critical={j:dict(type=key,score=score) for j,_,key,score in changes
                         if j in (248,200,125,63,2,1)})
    if name in ("upper-rounding","upper-floor"):
        readings=recorded if name=="upper-rounding" else floor_recorded
        assert changes[0][2]==(247,1) and changes[1][2]==(1,0)
        assert readings[0]>readings[1]==readings[2]>readings[3]
        curve["simultaneous_units"]=readings[1]
        curve["recorded_first_drop"]=[249,247]
    else:
        assert curve["rounded_mergers"]==curve["floor_mergers"]==[]
    return dict(name=name,input_sha256=sha256(raw).hexdigest(),budget=B,
                accounting_order=["X_milli","risk_milli","integer_cost"],
                base=base,exception_number=idx+1,exception=exception,leaf=leaf,
                covered=str(total),high_count=251,types=500,wing_type=wing,highest_low_type=near,
                raw_threshold_curve=curve,
                rounding_order=["highest_low","threshold","wing","full"],
                rounded_ten_place_units=digits,base_score=bounded(*old),
                gain=bounded(new[0]-old[1],new[1]-old[0]),
                leaf_above_threshold=bounded(high[0]-old[1],high[1]-old[0]),
                leaf_below_full=bounded(new[0]-high[1],new[1]-high[0]),
                gap=bounded(old[0]-low[1],old[1]-low[0]))


def main():
    assert __debug__
    records=[check(name) for name in inputs.CASES]
    for row in records:
        print(row["name"],row["gain"],row["gap"],row["highest_low_type"])
    (HERE/"witnesses.json").write_bytes((json.dumps(records,indent=2)+"\n").encode("ascii"))


if __name__=="__main__":
    main()
