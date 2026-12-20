"""Smallest visible coordinate sets that witness a dip in the fixed panels."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations
import csv
import json

from valleys import graph_threshold, corners
from slots import HERE, decompose, panels, seams


def visible(path, support, k):
    # Flips are restricted to one visible bit. Every step may freely change hidden bits.
    shadows = {s & support for s in path}
    if support not in shadows or 0 not in shadows:
        return False
    bits = [1<<i for i in range(k) if (1<<i) & support]
    front = {0}
    shadows.remove(0)
    while front:
        cur = front.pop()
        for bit in bits:
            j = cur ^ bit
            if j == support: return True
            if j in shadows:
                shadows.remove(j)
                front.add(j)
    return False


def witness(path, k, cuts):
    direct = [j for j in cuts if not visible(path,j,k)]
    if direct: return 2, min(direct), len(direct)
    for r in range(2,k+1):
        for select in combinations(range(k),r):
            mask = sum(1<<i for i in select)
            if not visible(path,mask,k):
                return r,mask,0
    raise AssertionError('claimed dip was absent')


def audit(case, arm, i, a, b, old):
    g = case.graph
    _, blocks, who = decompose(a,b)
    k = len(blocks)
    cuts = {(1<<u)|(1<<v) for u,v in seams(who)}
    assert (old['case'],int(old['index']),int(old['k'])) == (case.name,i,k)
    entries = list(corners(g, a,b,who,k))
    def readouts(edit_g,edit_r):
        return [None if C>g.B else D(50)*(h if edit_g else H)/(g.Q+100000*(g.n-1))*
                (-D(C)/g.B-D(r if edit_r else R)/1000000).exp()
                for H,C,R,h,r in entries]
    points = readouts(False,False)
    lo = min(points[0],points[-1])
    floor = graph_threshold(k,points,False)
    assert D(old['real_r']) == round(lo-floor,24)
    row = dict(case=case.name,arm=old['arm'],index=i,k=k,cuts=len(cuts),gap=old['real_r'])
    for name,path in [('dip',[t for t,v in enumerate(points) if v is not None and v>=lo]),
                       ('tight',[t for t,v in enumerate(points) if v is not None and v>floor])]:
        level,mark,local = witness(path,k,cuts) if lo>floor else (0,0,0)
        row.update({name+'_size':level,name+'_mask':mark,name+'_seams':local})
    for z, (mat,cap,tag) in enumerate([(g.G,100000,'G'),(g.R,1000,'R')]):
        count = 0
        for j,(x,y) in enumerate(zip(who,who[1:])):
            if min(x,y)<0 or x==y: continue
            v = mat[a[j]][a[j+1]]+mat[b[j]][b[j+1]]
            diff = abs(mat[a[j]][b[j+1]]-mat[b[j]][a[j+1]])
            count += int(diff > min(v,2*cap-v))
        row[tag+'_clipped'] = count
        f = graph_threshold(k,readouts(not z,z),False)
        row[tag+'_removed_loss'] = str(round(lo-f,18))
    return row


def main():
    out = []
    summaries = {}
    with (HERE/'valleys.tsv').open(encoding='utf8') as f:
        old = list(csv.DictReader(f,delimiter='\t'))
    for group,arm in [('probes',4),('dev',4),('dev',6)]:
        rows = []
        for case in panels(group,native=True):
            for i,a,b in case.pairs(arm):
                rows.append(audit(case,arm,i,a,b,old[len(out)+len(rows)]))
        out.extend(rows)
        gaps = [r for r in rows if D(r['gap'])>0]
        summary = {'with_dip':len(gaps),'with_cut':sum(x['cuts']>0 for x in rows)}
        for tag in ['dip','tight']:
            summary[tag+'_size'] = dict(sorted(Counter(x[tag+'_size'] for x in gaps).items()))
            summary[tag+'_by_seam'] = sum(x[tag+'_seams']>0 for x in gaps)
        for tag in ['G','R']:
            col = tag+'_removed_loss'
            summary[tag+'_clipped'] = sum(x[tag+'_clipped'] for x in rows)
            summary[tag+'_eliminated'] = sum(D(x[col])==0 for x in gaps)
            summary[tag+'_created'] = sum(D(x[col])>0 and D(x['gap'])==0 for x in rows)
        print(group,arm,summary)
        summaries[f'{group}-{arm}']=summary
    assert len(out)==len(old)
    with (HERE/'certificates.tsv').open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=out[0],delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(out)
    (HERE/'certificates.json').write_bytes((json.dumps(summaries,indent=2)+'\n').encode())


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=48
        main()
