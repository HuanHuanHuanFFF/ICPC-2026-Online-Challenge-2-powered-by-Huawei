"""Check the extra-cost identity against the cost of every topological order on tiny inputs."""
from itertools import permutations
import random


def check(seed):
    rng = random.Random(seed)
    n = 7
    o = [rng.randrange(0,50001) for _ in range(n)]
    p = [rng.randrange(1,10001) for _ in range(n)]
    edges = [(i,j) for i in range(n) for j in range(i+1,n) if rng.random()<.1]
    lo = [rng.randint(0,i) if rng.random()<.5 else 0 for i in range(n)]
    hi = [rng.randint(i,n-1) if rng.random()<.5 else n-1 for i in range(n)]
    closure=set(edges)
    for k in range(n):
        for i in range(k):
            if (i,k) in closure:
                lo[k]=max(lo[k],lo[i]+1)
                for j in range(k+1,n):
                    if (k,j) in closure:
                        closure.add((i,j))
    for i in reversed(range(n)):
        for j in range(i+1,n):
            if (i,j) in closure:
                hi[i]=min(hi[i],hi[j]-1)
    floor = 0
    extra=[[0]*n for _ in range(n)]
    for i in range(n):
        for j in range(i+1,n):
            a,b=o[i]*p[j],o[j]*p[i]
            lower = a if (i,j) in closure or hi[i]<=lo[j] else b if hi[j]<=lo[i] else min(a,b)
            floor += lower
            extra[i][j]=max(0,a-lower)
            extra[j][i]=max(0,b-lower)
    count=0
    for seq in permutations(range(n)):
        if any(not(lo[j]<=k<=hi[j]) for k,j in enumerate(seq)):continue
        if any(seq.index(i)>seq.index(j)for i,j in edges):continue
        total=sum(o[i]*p[j]for k,i in enumerate(seq)for j in seq[k+1:])
        remaining=list(map(sum,extra))
        val=floor
        for k,j in enumerate(seq):
            val+=remaining[j]
            assert val<=total
            for v in seq[k+1:]:
                remaining[v]-=extra[v][j]
        assert val==total
        count+=1
    return count


if __name__=='__main__':
    print(sum(check(i)for i in range(100)), 'legal permutations')
