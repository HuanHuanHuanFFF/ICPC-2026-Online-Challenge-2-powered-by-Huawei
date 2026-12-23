"""Complete binary geometry through n=12. Floating point is not used for ranks."""
from collections import Counter
from hashlib import sha256
from itertools import product
import json


def states(word):
    a = word.count('A')
    b = len(word) - a
    for u, v in product(range(a), range(b)):
        i, j = -u, -v
        route = []
        for c in word:
            if c == 'A':
                route.append(i % a)
                i += 1
            else:
                route.append(a + j % b)
                j += 1
        yield u, v, route


def rank_lower(columns, prime, goal):
    # Only finite incidence matrices. A nonzero minor remains nonzero over Q.
    basis = {}
    for row in columns:
        while True:
            pivot = next((i for i, v in enumerate(row) if v), None)
            if pivot is None:
                break
            if pivot not in basis:
                scale = pow(row[pivot], -1, prime)
                basis[pivot] = [(v * scale) % prime for v in row]
                if len(basis) == goal:
                    return goal
                break
            factor = row[pivot]
            row = [(x - factor * y) % prime for x, y in zip(row, basis[pivot])]
    return len(basis)


def root6(sequence, r, s):
    # 1, w, w-1, -1, -w, 1-w in the integral basis (1,w).
    powers = [(1, 0), (0, 1), (-1, 1), (-1, 0), (0, -1), (1, -1)]
    a = b = 0
    for index, value in enumerate(sequence):
        u, v = divmod(index, 6)
        x, y = powers[(u * r + v * s) % 6]
        a += x * value
        b += y * value
    return a, b


def inspect(word):
    a = word.count('A')
    b = len(word) - a
    length = a * b
    cols = {}
    k, delta = [], []
    for u, v, order in states(word):
        t = u * b + v
        for edge in zip(order, order[1:]):
            if edge not in cols:
                cols[edge] = [0] * length
            cols[edge][t] = 1
        k.append(int(order.index(0) < order.index(a)))
        delta.append(len(word) - order.index(0) + k[-1])
    ab = cols.get((0, a), [0] * length)
    ba = cols.get((a, 0), [0] * length)
    for u, v in product(range(a), range(b)):
        l, j = (u - 1) % a, (v - 1) % b
        dd = k[u*b+v] - k[l*b+v] - k[u*b+j] + k[l*b+j]
        assert dd == int(u == v == 0) + ba[u*b+j] - ab[l*b+v]
    hidden = []
    if a == b == 6:
        for r, s in product([1, 5], repeat=2):
            if root6(ab, r, s) == root6(ba, r, s) == (0, 0):
                assert all(root6(col, r, s) == (0, 0) for col in cols.values())
                assert root6(k, r, s) == root6(delta, r, s) != (0, 0)
                hidden.append((r, s))
    real = length - len(hidden)
    for prime in [1009, 1013, 1019]:
        low = rank_lower(cols.values(), prime, length)
        if low == real:
            break
    assert low == real, (word, real, low)
    mod5 = rank_lower(cols.values(), 5, length) if len(word) <= 8 else None
    if len(word) < 8:
        assert mod5 == length
    return dict(size=length, real=real, hidden=hidden, mod5=mod5)


def twelve():
    word = 'ABBAABAAABBB'
    assert inspect(word)['hidden'] == [(1, 1), (5, 5)]
    fee_delta = []
    for u, v, order in states(word):
        assert sorted(order) == list(range(12))
        tokens, cost = 1, 0
        for task in order:
            cost += tokens * (1 + (task == 6)) + (task == 0)
            tokens += task == 0
        assert cost <= 500000
        fee_delta.append(cost - 13)
    # Each synchronized phase line admits its own legal endpoint potentials.
    for lag in range(6):
        potentials = [fee_delta[6*((-j) % 6) + ((lag - j) % 6)] for j in range(6)] + [0]*6
        for u, v, order in states(word):
            if (v - u) % 6 != lag:
                continue
            risks = [500 - potentials[i] + potentials[j] for i, j in zip(order, order[1:])]
            assert 0 <= min(risks) <= max(risks) <= 1000
            assert sum(risks) + fee_delta[6*u+v] == 5500
    return dict(word=word, fee_delta=fee_delta, signal=root6(fee_delta, 1, 1),
                synchronized_lines=6, independent_rank=inspect(word)['real'])


if __name__ == '__main__':
    assert __debug__
    digest = sha256()
    results = []
    for n in range(2, 13):
        freq, field = Counter(), Counter()
        for middle in product('AB', repeat=n - 2):
            word = 'A' + ''.join(middle) + 'B'
            data = inspect(word)
            freq[data['size'] - data['real']] += 1
            if n <= 8:
                field[data['size'] - data['mod5']] += 1
            digest.update((json.dumps([word, data], separators=(',', ':')) + '\n').encode())
        results.append(dict(n=n, words=sum(freq.values()), real_defect=dict(sorted(freq.items())),
                            mod5_defect=dict(sorted(field.items())) if n <= 8 else None))
    print(json.dumps(dict(geometry=results, twelve=twelve(), sha256=digest.hexdigest()), indent=2))
