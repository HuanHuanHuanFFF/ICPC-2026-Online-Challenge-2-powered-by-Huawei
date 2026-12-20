"""Read only recorded endpoints. Slot labels are 0-based, agent ids 1-based."""
from collections import Counter, defaultdict
from itertools import combinations, product, permutations
from pathlib import Path
import csv
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'given-routes'))
from given_routes import panels, route_sha


def interlace(c, d):
    word = sorted([(x, 0) for x in c]+[(x, 1) for x in d])
    return sum(u != v for (_, u), (_, v) in zip(word, word[1:])) >= 3


def decompose(a, b):
    dest = {task: i for i, task in enumerate(b)}
    rem = {j for j, (x, y) in enumerate(zip(a, b)) if x != y}
    raw = []
    while rem:
        v = min(rem)
        seq = []
        while v in rem:
            rem.remove(v)
            seq.append(v)
            v = dest[a[v]]
        assert v == seq[0]
        raw.append(tuple(sorted(seq)))
    groups = []
    for j, c in enumerate(raw):
        hits = [i for i, block in enumerate(groups)
                if any(interlace(c, raw[v]) for v in block)]
        cell = [j]
        for i in reversed(hits):
            cell.extend(groups.pop(i))
        groups.append(cell)
    blocks = sorted(tuple(sorted(slot for j in block for slot in raw[j])) for block in groups)
    assert not any(interlace(c, d) for c, d in combinations(blocks, 2))
    owners = [-1]*len(a)
    for i, block in enumerate(blocks):
        for v in block:
            owners[v] = i
    return raw, blocks, owners


def prefix_count(a, b):
    s = set()
    k = 0
    for x, y in zip(a,b):
        if x == y:
            continue
        for u in (x, y):
            if u in s: s.remove(u)
            else: s.add(u)
        if not s:
            k += 1
    return k


def seams(owners):
    return [(u, v) for u, v in zip(owners, owners[1:]) if min(u, v) >= 0 and u != v]


def check_cactus(k, arcs):
    # Each fundamental circuit uses disjoint tree edges, including parallel edges.
    near = defaultdict(list)
    for i, (u, v) in enumerate(arcs):
        near[u].append((v, i))
        near[v].append((u, i))
    seen = {}
    tree = set()
    for i in range(k):
        if i in seen: continue
        seen[i] = set()
        pending = [i]
        while pending:
            u = pending.pop()
            for v, edge in near[u]:
                if v in seen: continue
                tree.add(edge)
                seen[v] = seen[u] | {edge}
                pending.append(v)
    taken = set()
    for i, (u, v) in enumerate(arcs):
        if i not in tree:
            path = seen[u] ^ seen[v]
            assert path and not taken & path
            taken |= path


def polynomial(a, b, groups, owners, g):
    base = g.judge(a)
    k = len(groups)
    C = []
    G = []
    R = []
    for j in range(k):
        route = tuple(y if u == j else x for u, x, y in zip(owners, a, b))
        f = g.judge(route)
        assert f.reason in ('ok','budget')
        C.append(f.C-base.C)
        G.append(f.G-base.G)
        R.append(f.R-base.R)
    cut = defaultdict(lambda: [0, 0])
    for i, (u, v) in enumerate(zip(owners, owners[1:])):
        if u < 0 or v < 0 or u == v:
            continue
        key = min(u,v), max(u,v)
        for z, mat in enumerate((g.G, g.R)):
            d = mat[a[i]][a[i+1]] + mat[b[i]][b[i+1]] - mat[a[i]][b[i+1]] - mat[b[i]][a[i+1]]
            cut[key][z] += d
    return base, C, G, R, cut


def per_pair(case, arm, index, a, b):
    g = case.graph
    raw, blocks, who = decompose(a,b)
    k = len(blocks)
    arcs = seams(who)
    check_cactus(k, arcs)
    base, C, G, R, cut = polynomial(a, b, blocks, who, g)
    end = g.judge(b)
    assert base.legal and end.legal
    def verify(ss):
        route = tuple(y if t in ss else x for x, y, t in zip(a,b,who))
        f = g.judge(route)
        assert f.reason in ('ok', 'budget')
        assert f.C == base.C + sum(C[t] for t in ss)
        assert f.G == base.G + sum(G[t] for t in ss) + sum(j for (x,y), (j,_) in cut.items() if x in ss and y in ss)
        assert f.R == base.R + sum(R[t] for t in ss) + sum(j for (x,y), (_,j) in cut.items() if x in ss and y in ss)
        return f
    tested = set()
    def path(order):
        low = min(base.score, end.score)
        invalid = 0
        maxcut = 0
        ss = set()
        for j in order:
            ss.add(j)
            f = verify(ss)
            tested.add(tuple(sorted(ss)))
            if not f.legal: invalid += 1
            else: low = min(low, f.score)
            maxcut = max(maxcut, sum((x in ss) != (y in ss) for x,y in arcs))
        return invalid, maxcut, ('na' if invalid else str(round(min(base.score, end.score)-low, 12)))
    natural = path(range(k))
    bycost = path(sorted(range(k), key=lambda j: C[j]))
    assert bycost[0] == 0
    # Rotate the natural order at the largest centered cost prefix.
    acc = [0]
    for c in C:
        acc.append(acc[-1] + k*c - sum(C))
    z = acc.index(max(acc))
    rotate = path(list(range(z,k))+list(range(z)))
    assert rotate[0] == 0
    row = dict(case=case.name, arm=arm, index=index, graph=case.sha256, A=route_sha(a),
               B=route_sha(b), n=len(a), moved=sum(x!=y for x,y in zip(a,b)), raw=len(raw),
               prefix=prefix_count(a,b), k=k, max_block=max(map(len,blocks),default=0),
               seams=len(arcs), nonzero=sum(z!=[0,0] for z in cut.values()),
               excess=max(0,base.C+sum(max(c,0) for c in C)-g.B),
               natural_budget_failures=natural[0], natural_cut=natural[1], natural_loss=natural[2],
               cost_cut=bycost[1],cost_loss=bycost[2],rotated_cut=rotate[1],rotated_loss=rotate[2])
    if k <= 12:
        feasible = 0
        for size in range(k+1):
            for ss in combinations(range(k),size):
                feasible += verify(set(ss)).legal
                tested.add(ss)
        row['legal_corners'] = feasible
    else:
        row['legal_corners'] = 'na'
    row['corners_checked'] = len(tested)
    assert row['prefix'] <= k
    return row


def observed():
    res = []
    stats = {}
    for tag, arm in [('probes',4),('dev',4),('dev',6)]:
        rows = [per_pair(case,arm,i,a,b) for case in panels(tag,native=True)
                for i,a,b in case.pairs(arm)]
        if tag == 'probes':
            for row in rows: row['arm'] = 'record'
        res.extend(rows)
        summ = dict(total=len(rows), k=dict(sorted(Counter(r['k'] for r in rows).items())),
                    plus=sum(r['prefix'] < r['k'] for r in rows),
                    invisible=sum(1 == r['prefix'] < r['k'] for r in rows),
                    budget_sensitive=sum(r['excess']>0 for r in rows),
                    any_mixed_seam=sum(r['nonzero']>0 for r in rows),
                    budget_fail=sum(r['natural_budget_failures']>0 for r in rows),
                    checks=sum(r['corners_checked'] for r in rows))
        for col in ['natural_loss','cost_loss','rotated_loss']:
            values = [float(r[col]) for r in rows if r[col]!='na']
            summ[col] = [sum(x>0 for x in values),max(values)]
        stats[f'{tag}-{arm}'] = summ
        print(tag,arm,summ)
    with (HERE/'observed.tsv').open('w', newline='',encoding='utf-8') as f:
        out = csv.DictWriter(f, fieldnames=res[0], delimiter='\t', lineterminator='\n')
        out.writeheader()
        out.writerows(res)
    (HERE/'observed.json').write_bytes((json.dumps(stats, indent=2)+'\n').encode())


def small():
    stats = []
    for n in range(1,9):
        a = tuple(range(n))
        count = total = distinct = 0
        for b in permutations(a):
            count += 1
            raw, blocks, who = decompose(a,b)
            arcs = seams(who)
            check_cactus(len(blocks),arcs)
            # For every slot-mask, compare all consensus pairs with closure membership.
            for siz in range(len(raw)+1):
                for pack in combinations(raw,siz):
                    ss = set().union(*pack)
                    candidate = [b[t] if t in ss else t for t in a]
                    pos = {v: i for i,v in enumerate(candidate)}
                    end = {v: i for i,v in enumerate(b)}
                    assert len(pos) == n
                    consensus = all(pos[i]<pos[j] or end[i]>end[j] for i,j in combinations(a,2))
                    agrees = all(len(set(group) & ss) in (0,len(group)) for group in blocks)
                    assert consensus == agrees
                    total += 1
                    distinct += agrees
                    if agrees:
                        for i,j in permutations(a,2):
                            # Entrywise triangular order kernel, so all O,p are covered.
                            if who[i] == who[j] or min(who[i],who[j]) < 0: continue
                            assert ((i<j)+(end[i]<end[j]) == (i<end[j])+(end[i]<j))
        stats.append([n,count,total,distinct])
        print(stats[-1])
    (HERE/'small.json').write_bytes((json.dumps(stats,indent=2)+'\n').encode())


if __name__ == '__main__':
    if sys.argv[1:] == ['small']:
        small()
    else:
        observed()
