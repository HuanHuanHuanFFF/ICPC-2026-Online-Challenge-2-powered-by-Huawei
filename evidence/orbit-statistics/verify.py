"""Independent all-labellings check and paired descriptive errors."""

from collections import Counter, defaultdict
from fractions import Fraction as F
from functools import lru_cache
from gzip import decompress
from itertools import permutations, product
from json import loads, dumps
from math import prod, isclose, sqrt, gcd

from colors import word, STATS
from flows import HERE
from local import local
from audit import cycles


def ordered():
    summaries = []
    for sizes in ((3,5,7),(3,5,5,7),(7,9,11),(3,3,3,3,3)):
        n, k = sum(sizes), len(sizes)
        offsets = [sum(sizes[:i]) for i in range(k)]
        steps = [max(d for d in range(1,m) if gcd(d*(d+1),m)==1) for m in sizes]
        join = dict(zip(offsets, offsets[1:]+offsets[:1]))
        endpoints = []
        for r in (0,1):
            p = [x+(y+d+r)%m for x,m,d in zip(offsets,sizes,steps) for y in range(m)]
            p = [join.get(j,j) for j in p]
            assert list(cycles(p)) == [n]
            endpoints.append(p)
        truth = Counter()
        for phases in product(*(range(m) for m in sizes)):
            b = [x+(h-y)%m for x,m,h in zip(offsets,sizes,phases) for y in range(m)]
            mid = [endpoints[0][x] for x in b]
            counts = Counter(cycles(mid))
            assert counts[1]+counts[2] == (n-k)//2
            truth[counts[1]] += 1
        coefficients = [1]
        for m in sizes:
            coefficients = [a+(m-1)*b for a,b in zip(coefficients+[0],[0]+coefficients)]
        assert coefficients == [truth[j] for j in range(k+1)]
        summaries.append(dict(sizes=sizes,steps=steps,axes=prod(sizes),fixed_hist=coefficients))
    return summaries


@lru_cache(maxsize=None)
def direct(w):
    n = len(w)
    sizes = Counter(w)
    all_n, good = 0, 0
    totals, dual = Counter(), Counter()
    places = [[v for v in range(n) if w[v]==i] for i in sorted(sizes)]
    for order in product(*(permutations(x) for x in places)):
        previous, q, mid = [0]*n, [0]*n, [0]*n
        for orbit in order:
            m = len(orbit)
            for t,x in enumerate(orbit):
                previous[x] = orbit[t-1]
                q[x] = (orbit[(t+1)%m]+1)%n
                mid[x] = (orbit[(1-t)%m]+1)%n
        y, length = q[0], 1
        while y:
            length += 1
            y = q[y]
        for x, y in enumerate(mid):
            if x > y or mid[y] != x:
                continue
            if w[x] != w[y]:
                totals['two_cross'] += 1
                if sizes[w[x]]%2 and sizes[w[y]]%2:
                    totals['odd_cross'] += 1
                if length == n:
                    dual['two_cross'] += 1
                    if sizes[w[x]]%2 and sizes[w[y]]%2:
                        dual['odd_cross'] += 1
                continue
            m = sizes[w[x]]
            if x == y:
                totals['one'] += 1
                totals['odd_one'] += m%2
            else:
                totals['same_two'] += 1
            if length == n:
                if x == y:
                    dual['odd_one' if m%2 else 'even_one'] += 1
                s = (y-1)%n
                jump = q[s]==(s+2)%n or q[y]==(previous[s]+1)%n
                label = 'tri' if m==3 else 'unit' if jump else 'other'
                dual[('one_' if x==y else 'two_') + label] += 1
        if length == n:
            dual['jumps'] += sum(int(q[x]==(x+2)%n)+int(q[q[x]]==(x+1)%n)
                                 for x in range(n) if sizes[w[x]]>3)
            good += 1
        all_n += 1
    dual['one'] = dual['odd_one'] + dual['even_one']
    dual['same_two'] = dual['two_tri'] + dual['two_unit'] + dual['two_other']
    dual['unit'] = dual['one_unit'] + dual['two_unit']
    for c in (totals, dual):
        c['two'] = c['same_two'] + c['two_cross']
        c['short'] = c['one'] + c['two']
    assert all(F(totals[k], all_n)==v for k,v in local(w).items())
    assert F(dual['odd_cross'], good)==F(totals['odd_cross'], all_n)
    return all_n, good, dual


def errors(rows):
    result = {}
    for truth in ('given','free'):
        for ref in ('ends','color','simple'):
            err = [x[ref]-x[truth] for x in rows]
            result[truth+'_'+ref] = dict(mae=sum(map(abs,err))/len(rows),
                                        rmse=sqrt(sum(v*v for v in err)/len(rows)),
                                        total=sum(err))
    return result


def run():
    review = HERE.parent / 'receipt-audit/circle-review'
    reader = lambda x: loads((HERE/x).read_bytes())
    frozen = list(map(loads, decompress((review/'pairs.jsonl.gz').read_bytes()).splitlines()))
    shapes = {tuple(s):entry for s,entry in loads(decompress((review/'types.json.gz').read_bytes()))}
    observed = loads((review/'results.json').read_bytes())['shape_order']
    orders = reader('orders.json')['pairs']
    counts = reader('flows.json')['profiles']
    colors = reader('colors.json')
    assert colors['columns']==STATS
    draws, tests = set(), 0
    groups = defaultdict(list)
    for j, (r, f, row, c) in enumerate(zip(orders,frozen,counts,colors['runs'],strict=True)):
        assert c['row']==j
        for key in ('arm','case','member','panel','stage','source','target'):
            assert f[key]==r[key]
        s = observed[f['type_id']]
        info = shapes[tuple(s)]
        assert s==sorted(r['lengths'])
        ends, free, pinned, actual = (list(map(F, x)) for x in row)
        for x, pair in ((ends, (info['e_one'],info['e_two'])), (pinned, (f['axis_one'],f['axis_two'])),
                        (actual, (f['one'],f['two']))):
            assert (sum(x[:3]),sum(x[3:])) == tuple(map(F,pair))
        w = tuple(word(r))
        n = c['accepted']
        if len(w)<=9:
            all_n, good, dual = direct(w)
            mult = prod(r['lengths'])
            assert c['seed'] is None and n*mult==good and c['trials']*mult==all_n
            for k, (total, _) in zip(STATS, c['moments'], strict=True):
                assert isclose(total*mult, dual[k], rel_tol=1e-10, abs_tol=1e-10)
            draws.add(w)
            tests += 1
        t = c['moments'][STATS.index('short')][0]/n
        group = 'REC' if r['panel']=='REC' else r['member']
        groups[group].append(dict(given=float(sum(actual)), free=float(sum(free)), ends=float(sum(ends)),
                                  color=t, simple=float(local(w)['short'])))
    return dict(frozen_count=len(orders), rows_n_le_9=tests, distinct_words=len(draws),
                all_labellings=sum(direct(w)[0] for w in draws), both_single=sum(direct(w)[1] for w in draws),
                errors={k:errors(rows) for k,rows in groups.items()}, ordered=ordered())


if __name__ == '__main__':
    print(dumps(run(),indent=2))
