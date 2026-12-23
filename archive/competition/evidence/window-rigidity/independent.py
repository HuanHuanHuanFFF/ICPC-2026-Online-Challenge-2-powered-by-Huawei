"""Independent finite audit. No command-line instance, solver or scoring feedback."""
from collections import Counter
from itertools import combinations, permutations, product
from math import exp, factorial, prod
from pathlib import Path
import json

HERE = Path(__file__).resolve().parent


def indices(mask):
    while mask:
        low = mask & -mask
        yield low.bit_length()-1
        mask -= low


def parts_and_graph(b):
    # Reconstruct slot blocks by undirected union, not by tracing b.
    groups = [{i} for i in range(len(b))]
    for x,y in enumerate(b):
        if groups[x] is groups[y]:
            continue
        merged = groups[x] | groups[y]
        for i in merged:
            groups[i] = merged
    cs = [sorted(g) for i,g in enumerate(groups) if i == min(g) and len(g)>1]
    # A pair of cuts at least the maximum displacement apart.
    active = [sum(c[0]<u<=c[-1] for c in cs) for u in range(len(b)+1)]
    bound = max(abs(i-v) for i,v in enumerate(b))
    assert all(active[u]+active[v] <= v-u for u,v in combinations(range(len(b)+1),2)
               if v-u>=bound)
    edges = set()
    for i,j in combinations(range(len(cs)),2):
        s = sorted(cs[i]+cs[j])
        labels = [u in cs[i] for u in s]
        if sum(x != y for x,y in zip(labels,labels[1:])) >= 3:
            edges.add((i,j))
    remaining = set(range(len(cs)))
    comps = []
    while remaining:
        reached = {min(remaining)}
        while True:
            add = {u for e in edges if reached.intersection(e) for u in e} - reached
            if not add:
                break
            reached.update(add)
        comps.append(reached)
        remaining.difference_update(reached)
    return cs, edges, comps


def no_nesting(cs,comps):
    return all(not (cs[i][0] < cs[j][0] < cs[j][1] < cs[i][1])
               for comp in comps for i,j in combinations(sorted(comp),2))


def directions(b):
    return tuple((x>i)-(x<i) for i,x in enumerate(b))


def direct(n,rows):
    # Every column of a literal n! truth table is packed into a Python integer.
    # Permutations here are task words; b, by contrast, is an endpoint rank vector.
    words = list(permutations(range(n)))
    universe = (1 << factorial(n))-1
    pos = [[0]*n for _ in range(n)]
    before = [[0]*n for _ in range(n)]
    for idx,w in enumerate(words):
        bit = 1 << idx
        for p,i in enumerate(w):
            pos[i][p] |= bit
            for j in w[p+1:]:
                before[i][j] |= bit
    groups = {}
    audit = Counter()
    for w in words:
        b = tuple(w.index(i) for i in range(n))
        win = order = slots = universe
        for i,t in enumerate(b):
            win &= sum(pos[i][min(i,t):max(i,t)+1])
            slots &= pos[i][i] | pos[i][t]
            for j in range(i):
                if b[j] < t:
                    order &= before[j][i]
        assert slots & win == slots
        cs,edges,comps = parts_and_graph(b)
        lengths = tuple(sorted(map(len,cs)))
        key = ','.join(map(str,lengths))
        h = (win & order).bit_count()
        raw = slots.bit_count()
        mixed = (slots & order).bit_count()
        assert raw == 2**len(cs) and mixed == 2**len(comps)
        assert (order & win == order) == (not any(b[i]>b[j]>b[k] for i,j,k in combinations(range(n),3)))
        signs = directions(b)
        def get_words(mask):
            return {tuple(signs[i] for i in words[q]) for q in indices(mask)}
        sign_words = get_words(win)
        assert sign_words == get_words(win & order)
        lower = prod(lengths)
        eq = (not edges) and all(min(sum(signs[i]==1 for i in c),sum(signs[i]==-1 for i in c))==1 for c in cs)
        assert h >= len(sign_words) >= lower and (h==lower)==eq and (len(sign_words)==lower)==eq
        if all(a==2 for a in lengths):
            z = 2**len(comps) * 3**(len(cs)-len(comps))
            forest = len(edges)==len(cs)-len(comps)
            assert len(sign_words) >= z and (len(sign_words)==z)==forest
            assert h >= z and (h==z)==(forest and no_nesting(cs,comps))
        deg = [sum(i in e for e in edges) for i in range(len(cs))]
        d = max(abs(i-t) for i,t in enumerate(b))
        if d <= 2:
            assert max(deg,default=0)<=1
        if d <= 3:
            for comp in comps:
                size = len(comp)
                assert sum(deg[i] for i in comp)==2*(size-1) or (
                    size==3 and all(deg[i]==2 and len(cs[i])==2 for i in comp))
        g = groups.setdefault(key,dict(all=0,min=h,max=h,min_count=0,slot_min=mixed,slot_min_count=0))
        if h<g['min']:
            g.update(min=h,min_count=0)
        if mixed<g['slot_min']:
            g.update(slot_min=mixed,slot_min_count=0)
        g['all'] += 1
        g['max'] = max(g['max'],h)
        g['min_count'] += h==g['min']
        g['slot_min_count'] += mixed==g['slot_min']
        audit['endpoint_pairs'] += 1
        audit['all_permutations'] += factorial(n)
        audit['window_pass'] += win.bit_count()
        audit['common_and_window_pass'] += h
        audit['distinct_sign_words'] += len(sign_words)
        audit['violates_power'] += h*h < 2**sum(lengths)
    assert groups.keys()==rows.keys()
    for k,g in groups.items():
        assert all(rows[k][name]==v for name,v in g.items())
    return dict(n=n, **audit)


def perfect_pairs(n):
    # Distinct from pairs.py: grow an opening/closing word from left to right.
    def grow(t,opened,done):
        if t==n:
            yield tuple(sorted(done))
            return
        if len(opened) < n-t:
            yield from grow(t+1,opened+[t],done)
        for a in opened:
            yield from grow(t+1,[x for x in opened if x!=a],done+[(a,t)])
    return grow(0,[],[])


def audit_pair_words(k,raw):
    n = 2*k
    # For each sign, an interval must contain at least as many eligible slots
    # as there are pairs wholly inside it. Simultaneous bit columns for all words.
    words = list(combinations(range(n),k))
    universe = (1<<len(words))-1
    gates = {}
    for a,b in combinations(range(n),2):
        for h in range(1,(b-a+1)//2+1):
            gates[a,b,h] = sum(1<<i for i,w in enumerate(words)
                               if h <= sum(a<=x<=b for x in w) <= b-a+1-h)
    total = linked = equal = 0
    for ps in perfect_pairs(n):
        total += 1
        b = [0]*n
        for p,q in ps:
            b[p],b[q] = q,p
        cs,edges,comps = parts_and_graph(b)
        good = universe
        for a,_ in ps:
            for _,z in ps:
                if a<z:
                    inside = sum(a<=i<j<=z for i,j in ps)
                    if inside:
                        good &= gates[a,z,inside]
        size = good.bit_count()
        lower = 2**len(comps)*3**(k-len(comps))
        assert size>=lower and (size==lower)==(len(edges)==k-len(comps))
        if len(comps)==1:
            linked += 1
            equal += size==lower
    assert total==raw['number']['all'] and linked==raw['number']['connected']
    assert equal==raw['record']['words']['frequency']
    return dict(k=k,all=total,connected=linked,connected_word_equal=equal)


def hard_check(word,arcs,bands):
    # Original one-based slots are shifted down by one. All Q,O,p,q,L0 are 1.
    n = len(word)
    assert sorted(word)==list(range(n))
    pos = [0]*n
    t,c,q = 1,0,0
    for j,x in enumerate(word):
        pos[x]=j
        c += t+1
        t += 1
        q += 1
        assert bands[x][0]<=j<=bands[x][1]
    assert all(pos[x]<pos[y] for x,y in arcs)
    B = n*(n+3)//2
    assert c==B and 1<=n<=500 and 0<B<=10**15
    assert len(arcs)==len(set(arcs))<=5000
    return dict(n=n,B=B,points=f'{100*q/(q+100*(n-1))*exp(-c/B):.10f}')


def verify_two(b,arcs,matching=False):
    n = len(b)
    bands = [(min(i,j),max(i,j)) for i,j in enumerate(b)]
    start = list(range(n))
    end = sorted(start,key=lambda i:b[i])
    res = hard_check(start,arcs,bands)
    assert res==hard_check(end,arcs,bands)
    if matching:
        assert len({i for e in arcs for i in e})==2*len(arcs)
    return res


def edge_minima(k):
    b = [(x+k)%(2*k) for x in range(2*k)]
    witnesses = [(i,j) for i,j in permutations(range(k),2) if i<j]
    witnesses += [(i+k,j+k) for i,j in witnesses]
    best = {}
    for chosen in range(1<<len(witnesses)):
        arcs = [witnesses[i] for i in indices(chosen)]
        passed = 0
        for bits in product((0,1),repeat=k):
            pos = [b[i] if bits[i%k] else i for i in range(2*k)]
            passed += all(pos[i]<pos[j] for i,j in arcs)
        m = len(arcs)
        best[m] = min(best.get(m,2**k),passed)
    for m,v in best.items():
        expected = 2**k if m==0 else 3*2**(k-2) if m==1 else 2**max(1,k-m+1)
        assert expected==v
    return dict(k=k,subsets=2**len(witnesses),min_by_edge_count=best)


def witness_arc(i,j,pairs):
    a,b = pairs[i]
    c,d = pairs[j]
    if a<c<b<d:
        return (a,c)
    assert c<a<d<b
    return (d,b)


def certify_lock(b,arcs,k):
    # Reconstruct implications from the actual endpoint positions on each DAG edge.
    labels = {}
    for i in range(len(b)):
        x = i
        while x not in labels:
            labels[x] = i
            x = b[x]
    vs = set(labels.values())
    assert len(vs)==k
    adj = {x:set() for x in vs}
    for i,j in arcs:
        assert i<j and b[i]<b[j]
        if b[i]>j:
            adj[labels[i]].add(labels[j])
        if b[j]<i:
            adj[labels[j]].add(labels[i])
    for g in [adj,{x:{y for y in vs if x in adj[y]} for x in vs}]:
        done = set()
        pending = [min(vs)]
        while pending:
            q = pending.pop()
            if q not in done:
                done.add(q)
                pending.extend(g[q]-done)
        assert done==vs


def examples():
    receipt = {}
    for k in range(2,251):
        shifts = int(k%2)
        u = k-shifts
        n = 2*u+3*shifts
        pairs = [(i+shifts,i+u+2*shifts) for i in range(u)]
        b = [0]*n
        for p,q in pairs:
            b[p],b[q] = q,p
        order = [x for i in range(u//2) for x in (i,i+u//2)]
        arcs = [witness_arc(i,j,pairs) for i,j in zip(order,order[1:]+order[:1])]
        if shifts:
            a,mid,z = 0,u+1,n-1
            b[a],b[mid],b[z] = mid,z,a
            left,right = arcs.pop(0)
            arcs += [(left,mid),(a,right)]
        assert len(arcs)==k
        r = verify_two(b,arcs,True)
        certify_lock(b,arcs,k)
        if k in (2,3,249,250):
            receipt[f'matching_{k}'] = r
        if k>=4:
            left = [0,1]+list(range(2,2*k-3,2))
            right = list(range(3,2*k-2,2))+[2*k-2,2*k-1]
            pairs = list(zip(left,right))
            assert len(pairs)==k
            order = list(range(0,k,2))+list(reversed(range(1,k,2)))
            arcs = [witness_arc(i,j,pairs) for i,j in zip(order,order[1:]+order[:1])]
            b = [0]*(2*k)
            for p,q in pairs:
                b[p],b[q] = q,p
            assert max(abs(i-j) for i,j in enumerate(b))==min(k,5)
            r = verify_two(b,arcs)
            certify_lock(b,arcs,k)
            if k in (4,5,250):
                receipt[f'tight_span_{k}'] = r
        pairs = [(max(0,2*i-1),min(2*k-1,2*i+2)) for i in range(k)]
        b = [0]*(2*k)
        for p,q in pairs:
            b[p],b[q] = q,p
        arcs = [(pairs[i][j],pairs[i+1][j]) for i in range(k-1) for j in (0,1)]
        r = verify_two(b,arcs)
        certify_lock(b,arcs,k)
        if k in (2,3,250):
            receipt[f'path_{k}'] = r
    branches = [(2,4,7,10,13,11,8,5),(1,3),(6,9),(12,14)]
    b = [0]*14
    for cycle in branches:
        for i,j in zip(cycle,cycle[1:]+cycle[:1]):
            b[i-1]=j-1
    _,edges,_ = parts_and_graph(b)
    assert max(abs(i-j) for i,j in enumerate(b))==3 and edges=={(0,1),(1,2),(1,3)}
    receipt['branch'] = dict(cycles_one_based=branches,**verify_two(b,[]))
    return receipt


def multiple():
    total = 0
    for n in range(3,5):
        start = tuple(range(n))
        words = list(permutations(start))
        for x,y in combinations(words[1:],2):
            endpoints = (start,x,y)
            edges = [(i,j) for i,j in combinations(start,2) if all(w.index(i)<w.index(j) for w in endpoints)]
            lo = [min(w.index(i) for w in endpoints) for i in start]
            hi = [max(w.index(i) for w in endpoints) for i in start]
            feasible = [w for w in words if all(w.index(i)<w.index(j) for i,j in edges)]
            for i in start:
                assert min(w.index(i) for w in feasible)==sum(v==i for _,v in edges)
                assert max(w.index(i) for w in feasible)==n-1-sum(u==i for u,_ in edges)
            groups = [{i} for i in start]
            for w in endpoints:
                for pos,i in enumerate(w):
                    both = groups[pos] | groups[i]
                    for v in both:
                        groups[v]=both
            blocks = [g for i,g in enumerate(groups) if i==min(g)]
            valid = True
            for labels in product(endpoints,repeat=len(blocks)):
                z = [0]*n
                for block,w in zip(blocks,labels):
                    for i in block:
                        z[i]=w[i]
                assert sorted(z)==list(start) and all(lo[i]<=z.index(i)<=hi[i] for i in start)
                valid &= all(z.index(i)<z.index(j) for i,j in edges)
            assert valid==all(groups[i] is groups[j] or hi[i]<lo[j] for i,j in edges)
            total += 1
    for q,k in [(2,2),(3,3),(4,3),(3,4)]:
        n = q*k
        arcs = [(i,i+1) for i in range(n) if i%k+1<k]
        held = 0
        for labels in product(range(q),repeat=k):
            word = [((i//k+labels[i%k])%q)*k+i%k for i in range(n)]
            if all(word.index(i)<word.index(j) for i,j in arcs):
                hard_check(word,arcs,[(0,n-1)]*n)
                held += 1
        assert held==q
    return dict(three_parent_families=total,grid_checks=4)


if __name__=='__main__':
    raw = json.loads((HERE/'census.json').read_text(encoding='utf-8'))
    pairs = json.loads((HERE/'pairs.json').read_text(encoding='utf-8'))
    data = dict(direct=[direct(row['n'],row['groups']) for row in raw],
                pair_words=[audit_pair_words(row['k'],row) for row in pairs],
                edges=[edge_minima(k) for k in range(2,5)],
                witnesses=examples(),multiple=multiple())
    print(json.dumps(data,indent=2))
    assert (HERE/'independent.json').read_text(encoding='utf-8') == json.dumps(data,indent=2)+'\n'
