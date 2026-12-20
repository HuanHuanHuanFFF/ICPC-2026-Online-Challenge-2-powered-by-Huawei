"""Finite independent checks of equality in the two-chain weight bound."""
from itertools import permutations, combinations
from math import comb
import json


def check(m, n):
    limit = comb(m+n, (m+n)//2)
    # Test every assignment of distinct columns, without the rearrangement rule.
    optimal, survived, mixed = [], [], []
    for seq in permutations(range(n+1), m+1):
        value = sum(comb(m, i)*comb(n, j) for i, j in enumerate(seq))
        assert value <= limit
        if value != limit:
            continue
        optimal.append(seq)
        # The corners below are feasible solely by domination by some peak.
        def legal(i, j):
            return any(q <= j for q in seq[i:])
        if any(seq[i] < seq[j] and (legal(i+1, seq[i]) or legal(j, seq[j]-1))
               for i, j in combinations(range(m+1), 2)):
            continue
        survived.append(seq)
        if not (list(seq) == sorted(seq) or list(seq) == sorted(seq, reverse=True)):
            mixed.append(seq)
    assert optimal
    l = (n-m)//2
    expected = [(l+m+1, *range(l+1, l+m+1))] if m >= 2 and (m+n)%2 else []
    assert mixed == expected
    assert len(survived)-len(mixed) == (1+(m > 0))*(1+(n-m)%2)
    return dict(m=m, n=n, optimal_count=len(optimal), after_feasibility=survived,
                mixed=mixed, central=limit)


if __name__ == "__main__":
    print(json.dumps([check(m, n) for n in range(8) for m in range(n+1)], indent=2))
