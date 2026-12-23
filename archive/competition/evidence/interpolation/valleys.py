"""Exact finite panels of specified two-endpoint masks. Does not read unknown instances."""
from decimal import Decimal as D, localcontext
import csv
import json

from slots import HERE, decompose, panels

ARM = ('real','free','add','free_add','chord','free_chord','add_chord','free_add_chord')


def corners(g, a, b, who, k):
    # Project mixed directed entries onto a rectangle of zero cross difference.
    # Twice millipoints avoids rounding when the average is half a unit.
    assert k <= 11
    replace = []
    for j in range(len(a)-1):
        i,t = who[j:j+2]
        if min(i,t) < 0 or i == t:
            continue
        fixes = []
        for mat,cap in ((g.G,100000),(g.R,1000)):
            v = mat[a[j]][a[j+1]] + mat[b[j]][b[j+1]]
            ab, ba = mat[a[j]][b[j+1]], mat[b[j]][a[j+1]]
            x = min(2*min(v,cap), max(2*max(0,v-cap),v+ab-ba))
            fixes.append((x-2*ab, 2*v-x-2*ba))
        replace.append((i,t,*fixes))
    for m in range(1<<k):
        x = [int(t >= 0 and m >> t & 1) for t in who]
        perm = tuple(v if t else u for t,u,v in zip(x,a,b))
        f = g.judge(perm)
        assert f.reason in ('ok','budget')
        C = f.C
        H = 2*(g.Q+f.G)
        R = 2*f.R
        h, r = H, R
        for i,t,d,e in replace:
            if (m >> t ^ m >> i) & 1:
                z = m >> i & 1
                h += d[z]
                r += e[z]
        assert h >= 0 and H > 0 and r >= 0
        yield (H, C, R, h, r)


def graph_threshold(k, values, mono, rising=False):
    # Superlevel component of the starting word, descending through frozen readings.
    neighbors = [1<<i for i in range(k)]
    full = len(values)-1
    if not k: return 1 if rising else values[0]
    if rising:
        # A distinct audit: every transition must follow the endpoint score direction.
        walk = 1 if values[-1] >= values[0] else -1
        here, pending = {0}, [0]
        while pending:
            t = pending.pop()
            for bit in neighbors:
                if mono and bit & t: continue
                q = t ^ bit
                if q not in here and values[q] is not None and walk*(values[q]-values[t]) >= 0:
                    pending.append(q)
                    here.add(q)
        return int(full in here)
    present = [False]*len(values)
    live = set()
    for t in sorted((j for j,v in enumerate(values) if v is not None),key=values.__getitem__,reverse=True):
        present[t] = True
        if t and not any((not mono or bit & t) and (t^bit) in live for bit in neighbors):
            continue
        pending = [t]
        live.add(t)
        while pending:
            x = pending.pop()
            for bit in neighbors:
                if mono and bit & x: continue
                q = x ^ bit
                if present[q] and q not in live:
                    live.add(q)
                    pending.append(q)
        if full in live: return values[t]
    raise AssertionError("Missing legal chain")


def one(case, arm, i, a, b):
    _, blocks, who = decompose(a,b)
    g = case.graph
    k = len(blocks)
    tab = list(corners(g, a, b, who, k))
    x,y = tab[0][0],tab[-1][0]
    assert tab[0][:1] == tab[0][3:4] and tab[0][2]==tab[0][4]
    assert tab[-1][:1] == tab[-1][3:4] and tab[-1][2]==tab[-1][4]
    unit = D(50)/(g.Q+100000*(g.n-1))
    chord = (D(y).ln()-D(x).ln())/(y-x) if x!=y else 1/D(x)
    coeff = [tuple(t-u for t,u in zip(tab[1<<j],tab[0])) for j in range(k)]
    vals = [[] for _ in ARM]
    for m,(H,C,R,h,r) in enumerate(tab):
        for z in (1,3,4):
            assert tab[m][z] == tab[0][z]+sum(l[z] for j,l in enumerate(coeff) if m >> j & 1)
        for t in range(8):
            if C > g.B and not t&1:
                vals[t].append(None)
                continue
            quality,risk = (h,r) if t&2 else (H,R)
            pen = D(C)/g.B+D(risk)/1000000
            # Keep the endpoint exactly unchanged.
            if t & 4 and quality not in (x,y):
                value = unit*x*(chord*(quality-x)-pen).exp()
            else:
                value = unit*quality*(-pen).exp()
            vals[t].append(value)
    for word,t in [(a,0),(b,-1)]:
        assert abs(vals[0][t]-g.judge(word).score)<D('1e-40')
    lo = min(vals[0][0],vals[0][-1])
    row = dict(case=case.name, arm=arm, index=i, k=k, lower=str(lo),
               direction_path=graph_threshold(k,vals[0],True,True),
               direction_backtrack=graph_threshold(k,vals[0],False,True))
    for label, val in zip(ARM,vals):
        assert min(val[0],val[-1])==lo
        for mono in (True,False):
            peak = graph_threshold(k,val,mono)
            gap = lo-peak
            assert gap == 0 or gap > D('1e-28')
            row[label+('_m' if mono else '_r')] = str(round(gap,24))
            if label=='real':
                row['display_'+('m' if mono else 'r')] = str(round(lo,10)-round(peak,10))
    assert D(row['real_m']) >= D(row['real_r'])
    assert D(row['free_add_chord_m'])==0
    return row


def run():
    out, stats = [], {}
    for group, arm in [('probes',4),('dev',4),('dev',6)]:
        sub = [one(c,arm,i,a,b) for c in panels(group,native=True) for i,a,b in c.pairs(arm)]
        if group=='probes':
            for r in sub:
                r['arm']='record'
        out.extend(sub)
        def count(k):
            return sum(D(r[k])>0 for r in sub)
        summary = {label:[count(label+'_m'),count(label+'_r')] for label in (*ARM,'display')}
        summary['all_steps_in_direction'] = [count('direction_path'),count('direction_backtrack')]
        summary['max_loss'] = [str(max(D(r['real_'+kind]) for r in sub)) for kind in 'mr']
        summary['allow_returns_helps'] = sum(D(r['real_r']) < D(r['real_m']) for r in sub)
        summary['removed_losses'] = {col:sum(D(r[col+'_m'])==0<D(r['real_m']) for r in sub)
                                      for col in ARM[1:]}
        summary['more_than_one_cent'] = sum(D(r['real_r'])>D('.01') for r in sub)
        stats[f'{group}-{arm}'] = summary
        print(group,arm,summary)
    with (HERE/'valleys.tsv').open('w',encoding='utf8',newline='') as f:
        w = csv.DictWriter(f,fieldnames=out[0],delimiter='\t',lineterminator='\n')
        w.writeheader(); w.writerows(out)
    (HERE/'valleys.json').write_bytes((json.dumps(stats,indent=2)+'\n').encode())


if __name__ == "__main__":
    with localcontext() as ctx:
        ctx.prec = 48
        run()
