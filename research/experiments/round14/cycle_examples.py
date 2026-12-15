"""Check both proposed successor-cycle examples by exhaustive fixed-end enumeration."""
from itertools import permutations
from collections import Counter


def verify(goal):
    n = len(goal)
    start = tuple(range(1, n+1))
    old, new = (80,100) if n == 5 else (50,51)
    def edges(order):
        return set(zip(order,order[1:]))
    a, b = edges(start), edges(goal)
    assert not a & b
    def rewards(p):
        c = edges(p)
        return len(a & c)*old + len(b & c)*new
    counts = Counter(rewards((1,*middle,n)) for middle in permutations(range(2,n)))
    target = dict(b)
    pred = {v:u for u,v in a}
    todo = set(target)
    lengths = []
    while todo:
        x = min(todo)
        m = 0
        while x in todo:
            m += 1
            todo.remove(x)
            x = pred[target[x]]
        lengths.append(m)
    print(n, lengths, counts.most_common(3), sorted(counts)[-3:])
    assert counts[rewards(goal)] == counts[rewards(start)] == 1
    assert sorted(counts)[-2:] == [rewards(start),rewards(goal)]
    return counts, lengths


assert verify((1,4,3,2,5)) == ({180:4,320:1,400:1}, [2,2])
assert verify((1,3,5,7,9,2,4,6,8,10))[1] == [9]
