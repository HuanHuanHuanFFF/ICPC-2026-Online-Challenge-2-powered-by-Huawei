"""Small lifting failures and actual extra equality words outside the bulk."""
from functools import cache
from pathlib import Path
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from witness import replay


def peak(a,b):
    m = len(a)
    # Minimum over all increasing ideal chains, exact area by explicit cells.
    @cache
    def backward(F):
        if not F:
            return 0
        covered = {(x,y) for i,j in F for x in range(a[i]) for y in range(b[j])}
        last = [p for p in F if (p[0]+1,p[1]) not in F and (p[0],p[1]+1) not in F]
        return max(len(covered)-len(F)+1,min(backward(F-{p}) for p in last))
    return backward(frozenset((i,j) for i in range(m) for j in range(m)))


for a,b in [((0,2,4,4),(3,3,3,4)), ((0,4,4,4),(3,3,4,4)),
            ((3,3,3,6,6,6),(3,4,5,6,6,6))]:
    m = len(a)
    h = peak(a,b)
    t,d = divmod(m*m-h,m)
    target = (m+1)*(m+1-t)-d
    lift = lambda v: tuple(x+1 for x in v)+(m+1,)
    result = peak(lift(a),lift(b))
    K = 2*m*m-sum(a)-sum(b)
    assert result>target
    print(f"m={m} a={a} b={b} K={K} t={t} delta={d} H={h}",
          f"new_H={target} new_minimum={result}")

for m in (6,7,8,9,51,125):
    replay(m,m*m-3*m-13,[1]+[0]*(m-1),[3]*3+[0]*(m-3),[3,m-3],4*m*m+20)
