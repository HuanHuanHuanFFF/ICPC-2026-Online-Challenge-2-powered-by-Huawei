"""Fixed terminal patterns of the extremal graph. No graph input is searched."""
from collections import Counter
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import sys
import json
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from separation import attain,planes,CL,CH,CM,N,W,D,LOW,HI,Instance,check_word,endpoints
U = 10242400
tstar = F(17177479,740398)
winner = frozenset(zip(attain.HOT,attain.HOT[1:]))
pre = {x:sum(1<<y for y in attain.HOT[:attain.HOT.index(x)] if y<x)
       for x in attain.HOT}


def bare_cases():
    from unittest.mock import patch
    keep = []
    def row(table,name,desc,h,f,marks,pair,side):
        if name!="bare":
            return
        g = 100000*h+marks[0]+U
        r = 1000*h+434000
        score = 5402*max(0,10*f-9)+10*(LOW-g)+232*r
        if score<=0:
            keep.append((desc,score))
    with patch.object(planes,"record",row):
        for z in range(2,16):
            planes.bare_tail({},z)
    assert keep==[([2,1,0,2,8],-888458),([2,2,0,2,18],-348258),
                  ([3,2,0,3,20],-239828),([3,3,0,4,31],-413608)]
    return keep


def patterns():
    # Offsets of the two (or three) cold tasks in the terminal section.
    for j in range(8,15):
        yield 2,1,(-1,j),2
        yield 2,1,(-1,j),1
    yield 2,1,(7,8),1
    yield 2,1,(7,8),2
    for j in range(8,13):
        yield 2,2,(j,j+1),2
        for i in range(-1,min(j,11)):
            count = 2+int(i>=8)
            yield 3,count,(i,j,j+1),count+1


def classify(negative_only=True):
    allhot = sum(1<<x for x in range(1,15))
    found = []
    stats = Counter()
    for z,a,ys,need in patterns():
        xs = ([-3] if z==3 else [])+[u for u in range(-1,15) if u not in ys]
        assert len(xs)==14 and max(xs)<=14
        def trace(order,mask,u,dc):
            k = len(order)
            if k==14:
                assert not mask
                if u==need:
                    stats[z,a] += 1
                    g = LOW+U-200000-76839*(z-2)+u*100000
                    r = 434000+1000*u
                    # J_{t*} multiplied by D times the denominator of t*.
                    v,b = tstar.as_integer_ratio()
                    raw = b*((LOW-g)*D+W*dc)+v*(r*D-HI*dc)
                    assert raw!=0
                    if raw<0 or not negative_only:
                        found.append((z,a,ys,order,dc,g,r,raw))
                return
            if u+14-k<need:
                return
            x = xs[k]
            if any((mask>>i)&1 for i in range(1,x)):
                return
            for i in range(max(x,1),15):
                bit = 1<<i
                if not mask&bit or pre[i]&mask:
                    continue
                h = int(k>0 and xs[k-1]+1==x and (order[-1],i) in winner)
                units = 10000*(k+1-x)+i-k-1+9998*int(i!=1 and (mask&2)!=0)
                output = 49913 if i==1 else 49998 if i==2 else 50000
                trace(order+(i,),mask^bit,u+h,dc+output*units)
        trace((),allhot,0,0)
    return stats,found


def physical(side,r):
    z,a,ys,order,dc,g,risk,val = r
    w = list(side)
    tags = iter([483,485,486] if z==3 else [485,486])
    heat = iter(order)
    if z==3:
        w[482]=486+next(heat)
    for x in range(-1,15):
        w[485+x] = next(tags) if x in ys else 486+next(heat)
    assert sorted(w)==list(range(1,501))
    return w


def replay(rows):
    raw,(_,_,side,_),_,_,_ = endpoints()
    seen = set()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/"src.in"
        path.write_bytes(raw)
        doc = Instance(path)
        for row in rows:
            z,a,ys,order,dc,g,r,val = row
            word = physical(side,row)
            hit,_,_ = check_word(doc,word)
            assert (hit["g"],hit["judge"]["cost"],hit["judge"]["risk_milli"])==(g,CL+dc,r)
            sig = hit["word_sha"]
            assert sig not in seen
            seen.add(sig)
    return seen


def margins():
    # At most one extra early mark relative to n<=216.
    import separation
    from unittest.mock import patch
    table = {}
    with patch.object(planes,"record",separation.section):
        planes.ordinary(table)
    assert table["ordinary_0"][1]>8000
    for desc,score in bare_cases():
        z,a,v,u,f = desc
        assert score+1000000>0
        if z==3:
            assert score+768390>0 and score+768000>0
            assert score+54020*(42-f)>0
    # Any successor among labels 1..13 must also be a late Y.
    for i in range(1,14):
        if all(attain.TAIL.index(i)>attain.TAIL.index(j) for j in range(i+1,14)):
            assert i in (1,2,13)
    assert 486*3+(-1+8+9)-(attain.f(238)+485+486)==42
    return table["ordinary_0"][1]-8000


def mixture(dc,g,r):
    a,b = F(dc,D),F(r,HI)
    x,y = F(CM-CL,D),F(171466,HI)
    z = (y-x)/(b-a)
    h = x-z*a
    l = 1-z-h
    assert min(z,h,l)>0 and z*b+h==y and z*a+h==x
    gap = l*LOW+h*(LOW+W)+z*g-18130457
    assert gap>0
    return gap


def run():
    slack = margins()
    counts,rows = classify()
    got = replay(rows)
    gaps = [mixture(0,LOW+U,434000)]
    by = Counter()
    bycost = Counter()
    for z,a,ys,order,dc,g,r,val in rows:
        gaps.append(mixture(dc,g,r))
        by[z,a] += 1
        bycost[g,r,CL+dc] += 1
    only_one = [r for r in rows if r[6]==435000]
    assert len(only_one)==24 and len({r[4] for r in only_one})==6
    # A word missed when using maximum possible u throughout the first branch.
    omitted = next(r for r in only_one
                   if r[2]==(-1,8) and r[3]==(1,2,3,4,5,6,8,7,9,10,11,12,13,14))
    assert omitted[4:7]==(3999110000,11641312,435000)
    assert F(omitted[-1],D*tstar.denominator)==F(-2608215100,370199)
    assert sum(by.values())==len(got)==356
    assert len(bycost)==90
    return dict(ten_times_slack_in_ordinary=slack,four_cases=bare_cases(),
                classes=[[z,a,counts[z,a],by[z,a]] for z,a in sorted(counts)],
                witness_sha=sha256(("\n".join(sorted(got))+"\n").encode("ascii")).hexdigest(),
                records=[[g,r,c,k] for (g,r,c),k in sorted(bycost.items())],
                min_gain_plus=str(min(gaps)),max_gain_plus=str(max(gaps)),
                single_hot_edge=len(only_one),necessary_with_U=len(got)+1)


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
