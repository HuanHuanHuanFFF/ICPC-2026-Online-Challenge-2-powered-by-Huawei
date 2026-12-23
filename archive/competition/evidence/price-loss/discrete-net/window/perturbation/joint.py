"""Joint variation of the gain cells, the menu and the windows of the extremal input."""
import sys
import json
from fractions import Fraction as F
from pathlib import Path
from math import gcd
from unittest.mock import patch

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent/"alternates"))
import count
import separation
from separation import attain,planes,CL,CH,CM,HI,W,D,LOW
from count import tstar,U

def room():
    data = {}
    def test(table,name,desc,h,f,marks,pair,side):
        if name=="zero":
            val = 10*(LOW-marks[0]-100000*h)+232*(marks[1]+h*1000)-8000*side
            if desc==[17]:
                assert val==4800
            else:
                assert val>5190
        elif name=="bare":
            value = 5402*max(0,10*f-9)+10*(LOW-marks[0]-100000*h-U)+232*(h*1000+434000)
            if value>=0:
                assert value>5190
                table["smallest_positive"] = min(table.get("smallest_positive",10**30),value)
            else:
                z,j,v,u,base = desc
                assert value+1000000>5190
                if z==2:
                    assert value+768000*(2 if j==1 else 1)>5190
                else:
                    assert value+768390>5190 and value+768000>5190
                    assert value+54020*(42-base)>5190
    with patch.object(planes,"record",test):
        planes.zero_crossings(data)
        for z in range(2,16):
            planes.bare_tail(data,z)
    assert count.margins()>5190
    with patch.object(planes,"record",separation.section):
        base = {}
        planes.terminal(base)
        assert all(entry[1]>5190 for entry in base.values())
    return data

def certificate():
    raw,words,ids,single,all_ = separation.endpoints()
    assert len(ids)==218
    low,high,side,middle = words
    moved = low.copy()
    moved[16],moved[18] = moved[18],moved[16]
    def arcs(w):
        return set(zip(w,w[1:]))
    assert len(arcs(low)^arcs(moved))==8
    gain = raw.splitlines()[501:1001]
    assert sum(bool(F(gain[i-1].split()[j-1].decode())) for i,j in arcs(low))==20
    assert all(gain[i-1].split()[j-1]==b"100" for i,j in arcs(high))
    assert gcd(D,CM-CL)==1 and D>998
    least = min([D]+[min(q,D-q) for q in ((CM-CL)*j%D for j in range(1,999))])
    assert least==1762083796
    assert least>17177479 and F(least,D)>F(8,499000)+998*(F(171466,HI)-F(CM-CL,D))
    r = room()
    _,rows = count.classify(negative_only=False)
    gaps = [F(row[-1],D*tstar.denominator) for row in rows]
    gaps.append(434000*tstar-U)
    assert min(abs(x) for x in gaps)>998
    assert sum(x<0 for x in gaps)==357
    assert tstar<F("23.6") and F("23.6")>tstar>F("23.2")
    assert 1000-2*499>0 and 480-8>0
    return dict(original=separation.FINAL,least_nonzero=least,upper_drift_when_equal=519,
                bare_min_times_ten=r["smallest_positive"],
                closest_negative=str(max(x for x in gaps if x<0)),
                closest_positive=str(min(x for x in gaps if x>0)),
                adverse=357)


def boundary_count():
    from math import comb
    from collections import Counter
    from decimal import Decimal,localcontext
    raw,words,_,_,_ = separation.endpoints()
    tags = [set(zip(w,w[1:])) for w in (words[0],words[1],words[3])]
    hit = Counter()
    for i,line in enumerate(raw.splitlines()[501:1001],1):
        for j,num in enumerate(line.split(),1):
            if i==j:
                continue
            mask = sum(1<<z for z,bag in enumerate(tags) if (i,j) in bag)
            hit[mask,0 if num==b"0" else 2 if num==b"100" else 1] += 1
    assert [[hit[i,j] for j in range(3)] for i in range(8)]==[
        [247701,434,2],[467,17,3],[0,0,377],[0,0,0],
        [3,362,0],[12,0,0],[0,0,122],[0,0,0]]
    def trinomial(n,k):
        if k<0 or k>2*n:
            return 0
        return sum(comb(n,j)*comb(n-j,k-2*j) for j in range(max(0,k-n),k//2+1))
    total = 0
    for q in range(21):
        X = sum(comb(592,i)*trinomial(17,20-q-i) for i in range(21-q))
        Y = comb(389,q)
        Z = sum(comb(3,i)*trinomial(362,362-q-i) for i in range(4))
        total += X*Y*Z
    possibilities = 2**984*3**379
    with localcontext() as ctx:
        ctx.prec = 28
        prob = str(Decimal(total)/possibilities)
    return dict(boundary=total,active_options=possibilities,probability=prob)


if __name__=="__main__":
    print(json.dumps(dict(geometry=certificate(),frequencies=boundary_count()),indent=2))
