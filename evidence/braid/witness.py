"""Concrete budget witnesses. Produces and replays prescribed words, no search."""
from hashlib import sha256


def word(m, u, v, columns):
    assert len(u) == len(v) == m and v[-1] == 0
    assert sum(columns) == m
    # The j-th H from the right in A passes u[j] low tasks. The i-th L
    # from the left in B passes v[i] high tasks. All positions zero-based.
    swaps_a = [m-1-j+k for j, size in enumerate(u) for k in range(size)]
    swaps_b = [3*m+i-1-k for i, size in enumerate(v) for k in range(size)]
    yield from swaps_a
    yield from swaps_b
    first, offset = 0, 0
    for size in columns:
        # The next batch contains previously unmoved B_H tasks followed by
        # 'size' B_L tasks with identical counts of B_H predecessors.
        assert len(set(v[first:first+size])) == 1
        stop = m-v[first]+first+size
        for i in reversed(range(2*m)):
            yield from range(offset+i, stop+i)
        offset = stop
        first += size
    assert offset == 2*m
    for i in reversed(swaps_b):
        yield i-2*m
    for i in reversed(swaps_a):
        yield i+2*m


def original_cost(order, lengths, V):
    # Public statement, L0=q=1. No crossing counts or incremental formula.
    total, tokens = 0, 1
    for x in order:
        out = lengths[x]
        total += V*tokens + out
        tokens += out
    return total


def replay(m, sigma, u, v, columns, expected):
    U, V = 50000, 10000
    n = 4*m
    lengths = ([U]*m + [0]*m)*2
    order = list(range(n))
    target = order[2*m:] + order[:2*m]
    start = original_cost(order,lengths,V)
    B = start+sigma*U*V
    assert 1 <= n <= 500 and 1 <= B <= 10**15
    assert original_cost(target,lengths,V) == start
    # No DAG edges. Every task has the full interval [1,n]. Each legal
    # adjacent index preserves the full permutation, checked at both ends.
    path = list(word(m,u,v,columns))
    assert len(path) == expected
    bottom, top, ties = start, start, 1
    for i in path:
        assert 0 <= i < n-1
        order[i],order[i+1] = order[i+1],order[i]
        C = original_cost(order,lengths,V)
        assert C <= B
        bottom, top = min(bottom,C),max(top,C)
        ties += C == B
    assert order == target
    # The hash is over the space-separated, one-based word with a final LF.
    raw = (" ".join(str(i+1) for i in path)+"\n").encode("ascii")
    print(f"m={m} sigma={sigma} steps={len(path)} C0={start} B={B}",
          f"range=[{bottom},{top}] tight_states={ties}",
          f"word_sha256={sha256(raw).hexdigest()}")


if __name__ == "__main__":
    replay(3,3,[1,0,0],[1,0,0],[1,1,1],40)
    replay(4,1,[1,0,0,0],[2,2,0,0],[2,2],74)
    replay(125,0,[19]+list(range(8,0,-1))+[0]*116,
           list(range(91,0,-1))+[0]*34,[1]*125,70982)
