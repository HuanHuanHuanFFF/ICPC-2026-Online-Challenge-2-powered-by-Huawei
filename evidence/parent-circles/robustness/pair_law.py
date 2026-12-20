"""Cycle counts on the fixed 2t marked points, and binomial inversion."""
from fractions import Fraction as F
from math import comb,prod
import json


def fillings(free):
    if not free:
        yield []
        return
    first,*others=free
    for i,second in enumerate(others):
        for rest in fillings(others[:i]+others[i+1:]):
            yield [(first,second)]+rest


def all_count(t):
    total=prod(range(1,2*t,2))
    if not t%2:
        return total//(t+1)
    s=F(0)
    for j in range(t):
        i=j//2
        s+=F((-1)**(i+j%2)*comb(t-1,i),comb(2*t-1,j))
    result=total*s/t
    assert result.denominator==1
    return result.numerator


def run():
    rows=[]
    for t in range(1,13):
        count=all_count(t)
        reduced=sum((-1)**(t-j)*comb(t,j)*all_count(j) for j in range(t+1))
        if t<=7:
            valid=distinct=trials=0
            for edges in fillings(list(range(2*t))):
                new=[0]*(2*t)
                for x,y in edges:
                    new[x]=(y+t+1)%(2*t)
                    new[y]=(x+t+1)%(2*t)
                seen=set()
                x=0
                while x not in seen:
                    seen.add(x)
                    x=new[x]
                if len(seen)==2*t:
                    valid+=1
                    distinct+=all(y-x!=t for x,y in edges)
                trials+=1
            assert (trials,valid,distinct)==(prod(range(1,2*t,2)),count,reduced)
        rows.append({"t":t,"one_ring":count,"all_changed":reduced,"enumerated":t<=7})
    return rows


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
