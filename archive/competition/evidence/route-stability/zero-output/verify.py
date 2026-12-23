"""Check each native coordinate, and enumerate small type profiles independently."""
from collections import Counter
from decimal import Decimal as D, getcontext
from hashlib import sha256
from itertools import combinations_with_replacement,permutations,product
from pathlib import Path
import gzip
import json
import re

getcontext().prec = 65
HERE = Path(__file__).resolve().parent


def maximum(n):
    if n<=4:
        return 0
    return n*(n-2)//8 if not n%2 else (n-1)**2//8


def tiny(n):
    kinds = [(o,p,u-o,v-p) for o,u in product(range(2),repeat=2)
             for p,v in product(range(1,4),repeat=2) if abs(v-p)<=1]
    checked=overlap=best=classes=0
    orders = list(permutations(range(n)))
    for z in combinations_with_replacement(kinds,n):
        if sum(t[2] for t in z) or sum(t[3] for t in z):
            continue
        if not any(t[2] for t in z) or not any(t[3] for t in z):
            continue
        if sum(t[2]*t[3] for t in z):
            continue
        original = sorted((o,p) for o,p,x,y in z)
        if any(sorted((o+a*x,p+b*y) for o,p,x,y in z)!=original
               for a,b in ((0,1),(1,0),(1,1))):
            continue
        checked+=1
        overlap+=any(x*y for o,p,x,y in z)
        by_signature = {}
        for w in orders:
            sum_o=sum_p=sum_x=interaction=0
            key = [0]*(2*n)
            for i in w:
                o,p,x,y = z[i]
                if x:
                    key[i]=sum_p
                if y:
                    key[n+i]=sum_o
                interaction+=sum_x*y
                sum_x+=x
                sum_p+=p
                sum_o+=o
            key=tuple(key)
            low,high = by_signature.get(key,(interaction,interaction))
            by_signature[key] = min(low,interaction),max(high,interaction)
        classes+=len(by_signature)
        best=max(best,max(hi-lo for lo,hi in by_signature.values()))
    assert best==maximum(n)
    return dict(n=n,profiles=checked,overlap=overlap,orders=checked*len(orders),classes=classes,maximum=best)


def check_file(row,corner,typed):
    n=row["n"]
    raw=gzip.decompress((HERE/f"native-{n}-{corner}.in.gz").read_bytes())
    assert sha256(raw).hexdigest()==row["input_sha256"][corner]
    lines=raw.splitlines()
    assert list(map(int,lines[0].split()))==[n,1,row["budget"]]
    for i,(q,o,p,h) in enumerate(typed):
        fields=lines[i+1].split()
        assert re.fullmatch(rb"\d{1,3}(?:\.\d{1,3})?",fields[0])
        assert D(fields[0].decode())*1000==q and list(map(int,fields[1:]))==[o,p,h]
        assert list(map(int,lines[n+1+i].split()))==[50*(j!=i) for j in range(n)]
        assert list(map(int,lines[2*n+1+i].split()))==[
            int([i+1,j+1]==row["risk"]) for j in range(n)]
    assert int(lines[3*n+1])==len(row["edges"])
    assert [list(map(int,line.split())) for line in lines[3*n+2:]]==row["edges"]+row["windows"]


def check(row):
    n,b = row["n"],row["budget"]
    types = row["tasks"]
    assert n==len(types)==len(row["windows"]) and 1<=b<=10**15
    assert len(set(map(tuple,row["edges"])))==len(row["edges"])<=5000
    assert all(1<=u<=v<=n for u,v in row["windows"])
    assert all(x in (-1,0,1) and y in (-1,0,1) for q,o,p,h,x,y in types)
    initial = sorted(tuple(t[:4]) for t in types)
    assert len(set(initial))==n
    words=[row["A"],row["B"]]
    for w in words:
        assert sorted(w)==list(range(1,n+1))
        pos={i:l for l,i in enumerate(w,1)}
        assert all(pos[i]<pos[j] for i,j in row["edges"])
        assert all(l<=pos[i]<=u for i,(l,u) in enumerate(row["windows"],1))
    src,dst=row["risk"]
    assert 1<=src<=n and 1<=dst<=n and src!=dst
    traces={}
    slope = {}
    for corner in ("00","01","10","11"):
        dx,dy=map(int,corner)
        field=[(q,o+dx*x,p+dy*y,h) for q,o,p,h,x,y in types]
        assert sorted(field)==initial
        assert all(0<=q<=100000 and 0<=o<=50000 and 1<=p<=10000 and 1<=h<=10000
                   for q,o,p,h in field)
        if "input_sha256" in row:
            check_file(row,corner,field)
        cost,score=[],[]
        quality=sum(t[0] for t in field)
        for w in words:
            c=0
            tokens=1
            later=sum(t[2] for t in field)
            for k in w:
                _,o,p,h=field[k-1]
                later-=p
                if corner=="00":
                    if types[k-1][4]:
                        assert slope.setdefault((k,"O"),later+h)==later+h
                    if types[k-1][5]:
                        assert slope.setdefault((k,"p"),tokens)==tokens
                c+=tokens*p+o*h
                tokens+=o
            assert c<=b
            risk=int((src,dst) in set(zip(w,w[1:])))
            s=100*D(quality+50000*(n-1))/(quality+100000*(n-1))*(-D(c)/b-D(risk)/500).exp()
            cost.append(c)
            score.append(s)
        assert (score[0]>score[1])==(corner!="11")
        assert abs(score[0]-score[1])>D("1e-10")
        traces[corner]=dict(C=cost,D=cost[0]-cost[1],score10=[f"{v:.10f}" for v in score])
    assert traces["00"]["D"]==traces["10"]["D"]==traces["01"]["D"]==0
    assert traces["11"]["D"]==maximum(n)
    return len(slope),traces


if __name__=="__main__":
    assert __debug__
    raw=gzip.decompress((HERE/"cases.jsonl.gz").read_bytes())
    report=dict(sha256=sha256(raw).hexdigest(),tiny=[tiny(n) for n in range(2,7)],examples={})
    counts=Counter()
    for n,line in enumerate(raw.splitlines(),5):
        row=json.loads(line)
        assert row["n"]==n
        active,traces=check(row)
        counts["sizes"]+=1
        counts["corners"]+=4
        counts["fields"]+=active
        if "input_sha256" in row:
            counts["native_inputs"]+=4
            report["examples"][n]=dict(budget=row["budget"],traces=traces,sha=row["input_sha256"])
    assert counts["sizes"]==496
    report["counts"]=counts
    print(report["tiny"],counts)
    print(report["examples"][500])
    (HERE/"audit.json").write_bytes((json.dumps(report,indent=2)+"\n").encode())
