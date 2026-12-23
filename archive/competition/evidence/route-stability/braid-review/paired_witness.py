"""Prescribed four-group words. No sampling or choice of a permutation."""
from hashlib import sha256
from pathlib import Path
import gzip
import json

HERE = Path(__file__).resolve().parent


def T(x):
    return x*(x+1)//2


def verify(m,t,delta):
    n = 4*m
    assert m-t>=2 and 0<=delta<m
    K = T(t)+(t+1)//2+T((delta+1)//2)
    sigma = m*(m-t)-delta-K
    assert 0<=sigma<=m*m
    previous = min(max(T(r)+T(s),m*m-sigma-m*r-s)
                   for r in range(m+1) for s in range(r+1))
    assert previous>K
    U,V = 50000,10000
    order = list(range(n))
    high = {i for i in order if i%(2*m)<m}
    def fee():
        # Recompute each full fee by counting downstream identical input prices.
        return n*V + 2*m*U + U*V*sum(n-i-1 for i,x in enumerate(order) if x in high)
    c0 = fee()
    budget = c0+U*V*sigma
    assert 1<=budget<=10**15 and n<=500
    fees, moves = [c0],[]
    def swap(i):
        assert 0<=i<n-1
        order[i],order[i+1] = order[i+1],order[i]
        moves.append(i+1)
        cost = fee()
        assert cost<=budget
        fees.append(cost)

    # Build the two block profiles by moving the prescribed tasks.
    for j in range(m):
        for _ in range(max((delta+1)//2-j,0)):
            swap(order.index(m-1-j))
    for i in range(m):
        for _ in range(max(t-2*(i//2),0)):
            swap(order.index(3*m+i)-1)
    assert len(moves)==K
    # At each step find the next pair of B-low tasks in their current order.
    # Pull this prefix of the remaining B block over A, rightmost A task first.
    base = 0
    for i in range(0,m,2):
        end = order.index(3*m+min(i+1,m-1))
        width = end-(base+2*m)+1
        assert width>0
        for row in range(base+2*m-1,base-1,-1):
            for col in range(width):
                swap(row+col)
        base += width
    assert base==2*m and len(moves)==K+4*m*m
    target = list(range(2*m,n))+list(range(2*m))
    for pos,x in enumerate(target):
        while order[pos]!=x:
            idx = order.index(x)
            assert idx>pos
            swap(idx-1)
    assert order==target and fees[-1]==c0 and len(moves)==4*m*m+2*K
    raw = (" ".join(map(str,moves))+"\n").encode("ascii")
    name = f"paired-{m}-{sigma}.txt.gz"
    (HERE/name).write_bytes(gzip.compress(raw,mtime=0))
    return dict(n=n,m=m,t=t,delta=delta,sigma=sigma,K=K,old=previous,
                swaps=len(moves),initial=c0,budget=budget,max_cost=max(fees),min_cost=min(fees),
                tight=fees.count(budget),word=name,sha256=sha256(raw).hexdigest())


if __name__ == "__main__":
    assert __debug__
    data = [verify(*args) for args in ((4,2,2),(35,25,6),(61,44,10),(125,90,16))]
    print([(r["n"],r["K"],r["old"],r["swaps"],r["tight"]) for r in data])
    (HERE/"paired.json").write_bytes((json.dumps(data,indent=2)+"\n").encode())
