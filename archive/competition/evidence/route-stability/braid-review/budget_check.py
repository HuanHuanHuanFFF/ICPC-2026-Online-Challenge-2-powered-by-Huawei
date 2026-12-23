"""All native sizes and integer surpluses. Compare two prescribed profile families."""
from bisect import bisect_left
from collections import Counter
from math import isqrt
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent


def tri(j):
    return j*(j+1)//2


def y(z,w):
    if z<=0:
        return 0
    d = 2*w+1
    r = (isqrt(d*d+8*z)-d)//2
    return min(z-w*r,tri(r+1))


def closed(m,sigma):
    need = m*m-sigma
    d = 2*m+1
    t = (isqrt(d*d+8*need)-d)//2
    g = need-m*t-tri(t)
    c = (t+1)//2
    old = tri(t)+min(t+1,y(g,1))
    new = min(old,tri(t)+c+y(g-c,2)) if m-t>=2 else old
    return old,new


def profiles(m):
    M = m*m
    best = [0]*(M+1)
    for r in range(m+1):
        for s in range(r+1):
            fee = sum(range(r+1))+sum(range(s+1))
            if fee<=M:
                best[fee] = max(best[fee],m*r+s)
    merged = best[:]
    for t in range(m-1):
        for h in range((m-1)//2+1):
            fee = 2*sum(range(t,0,-2))+sum(range(h+1))
            if fee<=M:
                merged[fee] = max(merged[fee],m*t+2*h)
    for i in range(1,M+1):
        best[i] = max(best[i-1],best[i])
        merged[i] = max(merged[i-1],merged[i])
    return [i+v for i,v in enumerate(best)],[i+v for i,v in enumerate(merged)]


if __name__=="__main__":
    assert __debug__
    gaps = Counter()
    zero = {}
    for m in range(1,126):
        a,b = profiles(m)
        for sigma in range(m*m+1):
            need = m*m-sigma
            naive = bisect_left(a,need),bisect_left(b,need)
            result = closed(m,sigma)
            assert naive == result, (m,sigma,naive,result)
            old,new = result
            gaps[2*(old-new)] += 1
            if sigma==0 and old>new:
                zero[m] = [old,new]
    assert max(gaps)==8 and closed(125,183)==(4180,4176)
    data = dict(cases=sum(gaps.values()),steps_saved=gaps,zero_surplus=zero)
    print(data)
    (HERE/"budget-check.json").write_bytes((json.dumps(data,indent=2)+"\n").encode())
