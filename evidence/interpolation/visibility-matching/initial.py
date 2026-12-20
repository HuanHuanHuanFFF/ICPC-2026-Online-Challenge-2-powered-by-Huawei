"""Finite check of equality shapes on fixed one-coordinate readings only."""
from collections import Counter
from itertools import combinations_with_replacement
from pathlib import Path
from hashlib import sha256
import json
import argparse

BASE=Path(__file__).resolve().parent
TYPES=((0,0),(1,8),(1,10),(1,14),(2,16),(2,24),(3,24),(4,40),(5,50),(7,70))


def observations(n,t,good):
    masks=[q for q in range(1<<n) if q.bit_count()==t]
    return all(len({x & q for x in good})==1<<t for q in masks)


def classify(n, t, good):
    rem=set(good)
    L=n-2*t+1
    groups=[]
    while rem:
        seed=rem.pop()
        realized={seed}
        stack=[seed]
        while stack:
            x=stack.pop()
            add={y for y in rem if (x^y).bit_count()<=L}
            stack.extend(add)
            realized.update(add)
            rem-=add
        groups.append(sorted(realized))
    if len(groups)==1 or not observations(n,t,good):
        return None
    parts=[]
    for comp in groups:
        other=set(good)-set(comp)
        both=(1<<n)-1
        for x in comp:
            for y in other:
                both &= x^y
        if both:
            for j in range(n):
                if not (both>>j & 1):
                    continue
                a=[x.bit_count() for x in good if x>>j & 1]
                b=[x.bit_count() for x in good if not (x>>j&1)]
                if max(a)<=t and min(b)>=n-t:
                    parts.append("band")
                    break
            else:
                parts.append("pivot")
        else:
            parts.append("other")
    return dict(kind=parts,groups=groups)


def run(n,t):
    counter=Counter()
    found={}
    seen=set()
    for spec in combinations_with_replacement(TYPES,n):
        w,c=[0],[0]
        for weight,price in spec:
            w += [x+weight for x in w]
            c += [x+price for x in c]
        scores=[p-x*x for x,p in zip(w,c)]
        for cut in sorted(set(scores),reverse=True):
            good=tuple(i for i,s in enumerate(scores) if s>=cut)
            if len(good)<1<<t or len(good)>(1<<n)-2 or good in seen:
                continue
            seen.add(good)
            result=classify(n,t,good)
            if result:
                label=",".join(result["kind"])
                counter[label]+=1
                found.setdefault(label,dict(spec=spec,cut=cut,**result))
    return dict(n=n,t=t,counts=dict(counter),samples=found)


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("--create",action="store_true")
    opts=parser.parse_args()
    data=[run(n,t) for n,t in ((5,2),(6,2))]
    blob=(json.dumps(data,indent=2)+"\n").encode()
    path=BASE/"initial.json"
    if opts.create and not path.exists():
        with path.open("xb") as f: f.write(blob)
    assert path.read_bytes()==blob
    print([r["counts"] for r in data],sha256(blob).hexdigest())
