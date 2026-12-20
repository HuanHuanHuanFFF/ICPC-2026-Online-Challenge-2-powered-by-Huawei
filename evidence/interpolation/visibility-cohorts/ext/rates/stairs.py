"""Exact arithmetic for the stepped bound, independent of the proofs."""
from fractions import Fraction as F
from itertools import product
from math import ceil,log
import json


def staircase(b,h):
    R=2**24
    d=R**(h+1)
    t=d+1-b
    lam=b-F(3,2)
    xi=F(1,20)
    gamma=b+F(1,5)
    c=b+F(3,10)
    A=ceil(8*(b*c+gamma+1))+1
    K=ceil(4*A*lam)+1
    n=K*h*R
    eta=lam/n
    assert h<=log(d) and n<d and R>K*h
    ends=[0]+[min(n*R**i,d) for i in range(1,h+1)]
    weights=[A*eta/(n*R**i) for i in range(h)]
    assert ends[-1]==d and len(set(ends))==h+1
    assert weights[0]<=xi*eta/(10*b)
    def prefix(j):
        return sum(max(0,min(j,z)-a)*v for a,z,v in zip(ends,ends[1:],weights))
    assert prefix(d)+prefix(t)<F(1,2)
    slack=ceil(b*c+gamma+1)+2*b
    # For q=j+n-slack, endpoints of the relevant sum are affine in j.
    # Check the nearest integers at each breakpoint of the prefix sums.
    worst=None
    trials=0
    for length in (d,t):
        biggest=(length-n+slack)//2
        points={0,biggest}
        for boundary in ends:
            for z in (boundary,(boundary-n+slack)//2):
                points.update((z-1,z,z+1))
        for j in sorted(points):
            if 0<=j<=biggest:
                q=j+n-slack
                total=prefix(j+q)-prefix(j)
                assert 2*total>=A*eta
                trial=total/(A*eta)
                worst=min(worst,trial) if worst is not None else trial
                trials+=1
    # Normalization used in lower.md takes the largest I weight to one.
    v_last=weights[-1]
    B0=8*n+1
    limit=d//(80*b*B0)
    block_checks=0
    if n+b+2<=limit:
        for left,val in zip(ends,weights):
            if left>limit: break
            for diff in (val-v_last,val+v_last):
                assert 2*B0*(left+n+b+2)*diff>=1-v_last
                block_checks+=1
    return dict(b=b,levels=h,n=n,d=str(d),segments=trials,
                minimum_tail_ratio=str(worst),active_lower_checks=block_checks)


if __name__=="__main__":
    families=[staircase(b,h) for b,h in product(range(4,10),(1,2,3,4,8,16))]
    print(json.dumps(dict(endpoint_tests=sum(c["segments"] for c in families),
                          lower_tests=sum(c["active_lower_checks"] for c in families),
                          cases=families),indent=2))
