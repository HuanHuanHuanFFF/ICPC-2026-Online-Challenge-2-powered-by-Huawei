"""Exhaustive independent reference: prefix invoice and raw edge Gram matrix."""
from fractions import Fraction as F
from itertools import permutations, product
from random import Random

from higher import explained
from layers import moments


def paths(word):
    slots = [[i for i, t in enumerate(word) if t == a] for a in sorted(set(word))]
    for choices in product(*(permutations(group) for group in slots)):
        path = [None]*len(word)
        for where, names in zip(slots, choices):
            for r, i in zip(where, names):
                path[r] = i
        assert sorted(path) == list(range(len(word)))
        assert all(word[i] == word[r] for r, i in enumerate(path))
        yield path


def ratio_from_gram(scatter):
    # Last entry is centered C. Pivoted Schur complements remove the edge columns.
    total = scatter[-1][-1]
    if total == 0:
        return None
    for k in range(len(scatter)-1):
        pivot = scatter[k][k]
        if pivot == 0:
            assert not any(scatter[k][k:])
            continue
        for i in range(k+1, len(scatter)):
            if scatter[i][k]:
                f = F(scatter[i][k], pivot)
                for j in range(k+1, len(scatter)):
                    scatter[i][j] -= f*scatter[k][j]
    return 1-F(scatter[-1][-1], total)


def brute(word, out, price, S, R):
    n = len(word)
    z = n*n + 1
    sums = [0]*z
    cross = [[0]*z for _ in range(z)]
    means, products = [0]*3, [[0]*3 for _ in range(3)]
    count = 0
    for order in paths(word):
        count += 1
        cost, history = 0, 11
        for i in order:
            cost += history*price[i] + 13*out[i]
            history += out[i]
        assert cost <= 10**15
        g = sum(S[i][j] for i, j in zip(order, order[1:]))
        e = sum(R[i][j] for i, j in zip(order, order[1:]))
        v = [cost, g, e]
        for i in range(3):
            means[i] += v[i]
            for j in range(3):
                products[i][j] += v[i]*v[j]
        observed = [(n*i+j, 1) for i, j in zip(order, order[1:])] + [(z-1, cost)]
        for i, x in observed:
            sums[i] += x
            for j, y in observed:
                cross[i][j] += x*y
    used = [i for i in range(z-1) if sums[i]] + [z-1]
    gram = [[count*cross[i][j]-sums[i]*sums[j] for j in used] for i in used]
    cov = [[F(count*products[i][j]-means[i]*means[j], count**2)
            for j in range(3)] for i in range(3)]
    return [F(x, count) for x in means], cov, ratio_from_gram(gram), count


def test(word, seed, mode):
    rng, n = Random(seed), len(word)
    out = [rng.randrange(31) for _ in word]
    price = [rng.randint(1, 10) for _ in word]
    S = [[0 if i == j else rng.randrange(101) for j in range(n)] for i in range(n)]
    R = [[0 if i == j else rng.randrange(1001) for j in range(n)] for i in range(n)]
    if mode == "flat":
        out = [3*p for p in price]
    if mode == "sym":
        S = [[S[min(i, j)][max(i, j)] for j in range(n)] for i in range(n)]
        R = [[0 if i == j else 500 for j in range(n)] for i in range(n)]
    if mode == "skew":
        S = [[0 if i == j else 50+((i-j)*7 % 19)-((j-i)*7 % 19)
              for j in range(n)] for i in range(n)]
    if mode == "phase":
        # A tasks satisfy O = p - 1, each B task has p=1, O=3.
        price = [1 + i % 2 if a == "A" else 1 for i, a in enumerate(word)]
        out = [p-1 if a == "A" else 3 for p, a in zip(price, word)]
        S = [[int(i != j and a == b == "A")*price[i]
              for j, b in enumerate(word)] for i, a in enumerate(word)]
    base = 11*sum(price)+13*sum(out)
    ans = moments(word, out, price, S, R, base)
    obs = brute(word, out, price, S, R)
    assert ans[:3] == obs[:3], (word, ans, obs)
    if mode == "phase":
        assert obs[1][0][1]**2 == obs[1][0][0]*obs[1][1][1] > 0
    if list(word) == sorted(word) and obs[1][0][0]:
        v = f = 0
        for a in set(word):
            ids = [i for i in range(n) if word[i] == a]
            if len(ids) > 1:
                D = [[out[i]*price[j]-out[j]*price[i] for j in ids] for i in ids]
                V = F(sum(sum(row)**2 for row in D) + sum(x*x for row in D for x in row)//2, 12)
                v += V
                f += V*explained(len(ids), 1)
        assert obs[2] == f/v
    print(word, seed, mode, obs[-1], " ".join(map(str, obs[0])),
          *(str(obs[1][i][j]) for i in range(3) for j in range(i, 3)),
          obs[2], *(f"{u}:{v}" for u, v in ans[-1].values()))
    return obs[-1]


if __name__ == "__main__":
    print("layers seed mode words C G 1000E CC CG CE GG GE EE F "
          "single:fit within:fit across:fit (all E entries in thousandths)")
    cases = [(s, "directed") for s in [
        "A", "AB", "AA", "AAA", "AAAA", "AAAAA", "AAAAAA", "AAAAAAA", "AAAAAAAA",
        "AAAABBBC", "AAABBBBB", "AABBCDD", "AABC", "ABAC", "ABBA", "ABABAB",
        "AABBAABB", "AABABAB", "ABCCBACB", "AAABBAAA", "ABBAABAA", "ACACBBAA",
        "AAABACBA", "ABAABABB", "AABACABA", "ABAABCC", "ABCABACB"]]
    cases += [(word, mode) for word in ["AAAAAA", "ABABCBA", "AABBAABB"]
              for mode in ["sym", "skew", "flat"]]
    cases += [("AABAAB", "phase")]
    total = sum(test(word, 20261220+i, mode) for i, (word, mode) in enumerate(cases))
    print(f"exact checks OK, {len(cases)} cases, {total} words")
