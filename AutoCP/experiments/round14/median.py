"""Verify the minimum-inversion cut for forced arcs on small DAGs without windows."""
from itertools import permutations
import random


def verify(n, rng):
    arcs = [(i, j) for j in range(n) for i in range(j) if rng.randrange(5)==0]
    after = [set() for _ in range(n)]
    for i,j in reversed(arcs):
        after[i] |= after[j] | {j}
    best = {}
    for pi in permutations(range(n)):
        pos = [0]*n
        for i,x in enumerate(pi):
            pos[x] = i
        if any(pos[i] >= pos[j] for i,j in arcs):
            continue
        score = sum(x > y for i,x in enumerate(pi) for y in pi[i+1:])
        for edge in zip(pi, pi[1:]):
            best[edge] = min(best.get(edge, n*n),score)
    for i,j in permutations(range(n),2):
        forbidden = i in after[j] or any(j in after[x] for x in after[i])
        if forbidden:
            assert (i,j) not in best
            continue
        a,b = sorted([i,j])
        middle = range(a+1,b)
        left = {x for x in middle if b in after[x]}
        right = {x for x in middle if x in after[a]}
        assert not left & right
        z = sorted(left|right)[len(left)-1] if left else a
        value = (b-a-1 + (i>j) + sum(x for x in left if x>z) - sum(x for x in right if x<=z))
        assert value == best[i,j], (arcs,i,j,value,best[i,j])
    return len(best)


if __name__=='__main__':
    rng = random.Random(14777)
    cnt = sum(verify(n,rng) for n in range(2,9) for _ in range(25))
    print('Checked 175 DAGs with',cnt,'attainable directed arcs.')
