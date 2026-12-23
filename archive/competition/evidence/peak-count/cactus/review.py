"""Independent small-cube checks of the path proof, odd cycles and their witnesses."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations, product
import json
from math import comb


def odd_slice():
    results = []
    for u, v in product((0, 1), repeat=2):
        r = {(0, 0): 1, (1, 0): 1 + u, (0, 1): 1 + v, (1, 1): u + v or 2}
        tables = {}
        for (y, z), target in r.items():
            tables[y, z] = {(a, b, c) for a, b, c in product((0, 1), repeat=3)
                            if (a ^ (u*y)) + (b ^ (y | z)) + (c ^ (v*z)) == target}
            assert len(tables[y, z]) == 3
        if u + v:
            assert (0, 1, 0) in tables[0, 0] & tables[1, 1]
            assert (0, 1, 1) in tables[1, 0] and (1, 1, 0) in tables[0, 1]
        else:
            assert (1, 0, 0) in tables[0, 0] & tables[1, 1]
            assert (0, 0, 0) in tables[0, 1] & tables[1, 0]
        results.append(dict(orientations=[u, v], targets=list(r.values())))
    return results


def path_patterns(k):
    left, outer = range(0, k, 2), range(1, k, 2)
    a = len(left)
    seen = set()
    counts = Counter()
    for assign in product(*[[-1] + [y for y in outer if abs(x-y) == 1] for x in left]):
        exceptional = [y for y in outer if assign.count(y) != 1]
        if len(exceptional) > a % 2:
            continue
        kind = "matching" if not exceptional else "degree_" + str(assign.count(exceptional[0]))
        states = []
        for center in range(1 << a):
            if not (a % 2) and center >= 1 << (a-1):
                continue
            peaks = []
            for mask in range(1 << k):
                val = 0
                for i, (x, y) in enumerate(zip(left, assign)):
                    val += (mask >> x ^ center >> i ^ (mask >> y if y >= 0 else 0)) & 1
                if exceptional:
                    val += mask >> exceptional[0] & 1
                if val == (a + int(bool(exceptional))) // 2:
                    peaks.append(mask)
            assert len(peaks) == 2 ** len(outer) * comb(a, a//2)
            assert len({x.bit_count() % 2 for x in peaks}) == 1
            states.append(tuple(peaks))
        if a >= 3:
            assert not (seen & set(states))
        seen.update(states)
        counts[kind] += 1
    if k in (5, 6):
        assert len(seen) == {5: 72, 6: 56}[k]
    return dict(groups=k, relations=counts, distinct=len(seen))


def local_stability():
    checked = 0
    for a in range(4, 251, 2):
        b = comb(a, a // 2)
        assert b == 2 * comb(a-1, a//2-1)
        assert 2 * comb(a-2, a//2-1) * 2 * (a-1) == a*b
        assert comb(a-2, a//2-2) * 4 * (a-1) == (a-2)*b
        checked += 1
    return checked


def five_cycle():
    # Mixed sides: identify parity classes via the final coordinate.
    # A forbidden neighborhood in the opposite side becomes a closed Q4 ball.
    mixed = 0
    neighborhoods = [sum(1 << (x ^ d) for d in (0, 1, 2, 4, 8)) for x in range(16)]
    for subset in range(1, 1 << 16):
        union = 0
        for x in range(16):
            if subset >> x & 1:
                union |= neighborhoods[x]
        if union.bit_count() < 16:
            mixed = max(mixed, 16 + subset.bit_count() - union.bit_count())
    assert mixed == 12
    # Positive derivative at a pair's four possible neighbor states.
    # All affine signs on two bits except xor and its complement.
    maps = [f for f in range(16) if f not in (6, 9)]
    both = [f for f in maps if f.bit_count() in (1, 3)]
    compat = {}
    for side, f, g in product((0, 1), maps, maps):
        oks = 0
        for a, shared, b in product((0, 1), repeat=3):
            sf = f >> (2*a + shared) & 1
            sg = g >> (2*shared + b) & 1
            oks += (sf ^ sg) == (1 ^ side ^ a ^ shared ^ b)
        compat[side, f, g] = oks
        if oks > 4:
            assert ((f & 3) != (f >> 2)) and ((g & 5) != (g >> 1 & 5))
    survivors = 0
    for side in (0, 1):
        for fs in product(both, repeat=5):
            if not all(compat[side, fs[(i-1) % 5], fs[(i+1) % 5]] > 4 for i in range(5)):
                continue
            survivors += 1
            forced = []
            for k in range(5):
                i, j = (k-1) % 5, (k+1) % 5
                for a, shared, b in product((0, 1), repeat=3):
                    sf = fs[i] >> (2*a+shared) & 1
                    sg = fs[j] >> (2*shared+b) & 1
                    if (sf ^ sg) == (1 ^ side ^ a ^ shared ^ b):
                        continue
                    base = a << ((k-2) % 5) | shared << k | b << ((k+2) % 5)
                    parity = side ^ a ^ shared ^ b
                    forced.append({base | (parity << j), base | (1 << i) | ((1-parity) << j)})
            assert any(len(set.union(*collection)) == 10 for collection in combinations(forced, 5))
    return dict(mixed=mixed, orientations=len(both)**5*2, survivors=survivors)


def odd_word(k):
    # The last singleton contributes at the adjacent two occurrences of k-1.
    labels = [0] + [j for i in range(1, k) for j in (i, i)] + [0]
    pairs = [(labels.index(i), 2*k - 1 - labels[::-1].index(i)) for i in range(k)]
    heavy = {(i, i+1) for i in range(0, k-1, 2)}
    extra = k - len(heavy)
    q = (k - len(heavy)) // 2
    base = 250000 - 500*q - extra//2
    total_q = [max(0, min(100000, base-100000*i)) for i in range(2*k)]
    value, risk = {}, {}
    for t in range(2*k-1):
        i, j = labels[t:t+2]
        if i == j:
            for state in (0, 1):
                edge = pairs[i][state], pairs[i][1-state]
                value[edge] = 500 * state * (i == k-1)
                risk[edge] = 2 * value[edge]
        else:
            for x, y in product((0, 1), repeat=2):
                edge = pairs[i][(t == pairs[i][1]) ^ x], pairs[j][(t+1 == pairs[j][1]) ^ y]
                value[edge] = (500 if (i, j) in heavy else 1) * (x ^ y)
                risk[edge] = 2 * value[edge]
    scores = []
    cache = {}
    for mask in range(1 << k):
        order = list(range(2*k))
        for i, (l, r) in enumerate(pairs):
            if mask >> i & 1:
                order[l], order[r] = order[r], order[l]
        assert sorted(order) == list(range(2*k))
        assert all(pairs[labels[u]][0] <= pos <= pairs[labels[u]][1] for pos, u in enumerate(order))
        edges = list(zip(order, order[1:]))
        gain = sum(value[e] for e in edges)
        penalty = sum(risk[e] for e in edges)
        if (gain, penalty) not in cache:
            with localcontext() as ctx:
                ctx.prec = 70
                raw = 100 * D(sum(total_q)+gain) / (sum(total_q)+100000*(2*k-1))
                raw *= (-D(1) - D(penalty)/500000).exp()
                cache[gain, penalty] = raw.quantize(D("0.0000000001"))
        scores.append(cache[gain, penalty])
    peaks = sum(all(s > scores[m ^ (1 << j)] for j in range(k)) for m, s in enumerate(scores))
    assert peaks == 2 ** len(heavy) * comb(k-len(heavy), q)
    return dict(k=k, peaks=peaks)


def main():
    result = dict(slices=odd_slice(), paths=[path_patterns(k) for k in range(3, 9)],
                  even_sizes=local_stability(), five=five_cycle(),
                  cycles=[odd_word(k) for k in range(3, 14, 2)])
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == "__main__":
    main()
