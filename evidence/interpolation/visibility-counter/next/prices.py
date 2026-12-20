"""Only the prescribed 1+3+3+n quadratic tables and half-integer thresholds."""
from collections import Counter
from itertools import product
import json


def table_counts(n, d):
    masks = []
    rows = list(product(range(4), range(4), range(n+1)))
    for fixed in product(range(4), repeat=3):
        if sum(fixed) != d or fixed[-1] > n:
            continue
        for ones in product(*(range(1+t) for t in fixed)):
            eligible = tuple(i for i, p in enumerate(rows)
                             if all(w <= u <= m-s+w for w, u, s, m in zip(ones, p, fixed, (3, 3, n))))
            assert eligible
            masks.append(eligible)
    return rows, masks


def analyze(n, params, thresholds, tables):
    rows, pairs = tables[2]
    a, b, i, o = params
    pb, pi, po = thresholds
    values = [[], []]
    for x in (0, 1):
        for y, z, t in rows:
            m = x*a+y*b+z*i+t*o
            values[x].append((b+pb)*b*y+(i+pi)*i*z+(o+po)*o*t-m*m)
    u, v, w = rows.index((1, 1, 0)), rows.index((3, 3, 0)), rows.index((0, 3, 1))
    y = rows.index((0, 3, 0))
    bounds = [values[0][v], min(values[1][u], values[1][w])]
    for x in (0, 1):
        for ix in pairs:
            bounds[x] = min(bounds[x], max(values[x][j] for j in ix))
    if bounds[1] <= values[1][y]:
        return "forces_Y", None
    states = [[j for j in range(len(rows)) if values[x][j] >= bounds[x]] for x in (0, 1)]
    for j in states[0]:
        p, q, s = rows[j]
        for l in states[1]:
            g, h, t = rows[l]
            if abs(p-g)+abs(q-h)+abs(s-t) < 4:
                return "crosses_before_5", None
    all_states = set(states[0]+states[1])
    if any(not all_states.intersection(ix) for ix in tables[3][1]):
        return "needs_wider_cuts", [n, params, thresholds, bounds]
    return "candidate", [n, params, thresholds, bounds, [[rows[j] for j in ix] for ix in states]]


def run():
    sizes = (2, 4, 6, 8, 10)
    tables = {n: {d: table_counts(n, d) for d in (2, 3)} for n in sizes}
    count, by_n = Counter(), {n: Counter() for n in sizes}
    examples = []
    for b in range(3, 8):
        for i, o in product(range(1, b), repeat=2):
            for a in range(2*b+i+1, 3*b):
                y, v, u = a+3*i, 3*b+3*i, a+b+i
                params = [a, b, i, o]
                for pb, pi, po in product(range(2*(v-b)+1, 2*u), range(2*(v-i)+1, 2*u),
                                          range(2*y+1, 2*v)):
                    count["trials"] += 1
                    base = (pb+b)*b+(pi+i)*i-u*u
                    w = (po+o)*o+3*(pi+i)*i-(y+o)**2
                    low = max(3*(pi+i)*i-y*y, base+(pb-2*u)*b, base+(pi-2*u)*i)
                    if low >= min(w, base):
                        count["anchors_impossible"] += 1
                        continue
                    for n in sizes:
                        result, example = analyze(n, params, (pb, pi, po), tables[n])
                        by_n[n][result] += 1
                        if example and len(examples) < 6:
                            examples.append([result, example])
    print(json.dumps(dict(count=count, by_n=by_n, examples=examples), indent=2))


if __name__ == "__main__":
    run()
