"""Measure the bridge on fixed record pairs, no new search trajectories."""
from collections import Counter, defaultdict
from decimal import Decimal, localcontext
import csv
import json
import sys

from intersection import HERE, profile, decompose
from slots import route_sha, panels, seams
from valleys import graph_threshold

sys.path.insert(0, str(HERE.parent/'receipt-audit'/'circle-review'))
from pairs import additions


def response(g,a,b,who,k):
    # A single case: physical two-matrix control with every off-parent
    # seam set to its best or worst possible original grid reading.
    grids = [(list(map(list,g.G)),list(map(list,g.R))) for _ in range(2)]
    entries = set()
    old = set(zip(a,a[1:]))|set(zip(b,b[1:]))
    for j,(u,v) in enumerate(zip(who,who[1:])):
        if min(u,v)<0 or u==v: continue
        for x,y in [(a[j],b[j+1]),(b[j],a[j+1])]:
            assert x!=y and (x,y) not in entries and (x,y) not in old
            entries.add((x,y))
            grids[0][0][x][y],grids[0][1][x][y]=100000,0
            grids[1][0][x][y],grids[1][1][x][y]=0,1000
    def values(c,d):
        if c>g.B: return [None,None]
        out=[]
        for G,R in grids:
            X = g.Q+sum(G[x][y] for x,y in zip(d,d[1:]))
            T = Decimal(c)/g.B+Decimal(sum(R[x][y] for x,y in zip(d,d[1:])))/500000
            out.append(Decimal(100)*X/(g.Q+100000*(g.n-1))*(-T).exp())
        return out
    tab=[[],[]]
    for m in range(1<<k):
        d=tuple(y if t>=0 and m>>t&1 else x for t,x,y in zip(who,a,b))
        cur=g.judge(d)
        assert cur.reason in ('ok','budget')
        for row,x in zip(tab,values(cur.C,d)):
            row.append(x)
            if m in (0,(1<<k)-1):
                assert abs(x-cur.score)<Decimal('1e-35')
    return tuple(round(min(row[0],row[-1])-graph_threshold(k,row,False),24) for row in tab)


def check(panel,name,key,a,b,rgap,g=None):
    A,B,edges,bits,boss,cluster,slot,c=profile(a,b)
    raw,blocks,who=decompose(a,b)
    k=len(blocks)
    d=len(bits)
    overlaps=seams(who)
    assert k>=c and d>=c and (c==0)==(a==b)
    shifts=sum(t!=j for j,t in enumerate(cluster))
    out=dict(panel=panel,name=name,key=key,first=route_sha(a),last=route_sha(b),n=len(a),
             raw_slot=len(raw),raw_arc=len(edges),k=k,d=d,c=c,
             slot_locks=k-c,shift_locks=shifts,seams=len(overlaps),gap=rgap,
             best=None,worst=None)
    if g is not None:
        best,worst=response(g,a,b,who,k)
        assert best<=Decimal(rgap)<=worst
        out['best']=str(best)
        out['worst']=str(worst)
    return out


def summarize(rows):
    nontrivial = [r for r in rows if r['c']]
    gaps=[r for r in rows if Decimal(r['gap'])>0]
    ans=dict(size=len(rows),nontrivial=len(nontrivial),
             c=dict(sorted(Counter(r['c'] for r in rows).items())),
             shift=sum(r['d']>r['c'] for r in rows),
             any_slot_not_arc=sum(r['k']>r['c'] for r in rows),
             both=sum(r['k']>r['c'] and r['d']>r['c'] for r in rows),
             only_endpoints=sum(r['c']==1 for r in nontrivial),
             shifted_to_endpoints=sum(r['d']>r['c']==1 for r in rows),
             deeper_than_joint=sum(r['k']>r['c']>1 for r in gaps),
             dip=sum(1 for _ in gaps), dip_no_seam=sum(not r['seams'] for r in gaps),
             intersections=sum(1<<r['c'] for r in rows),
             prod_slot=sum(1<<r['k'] for r in rows),prod_successor=sum(1<<r['d'] for r in rows))
    if rows[0]['best'] is not None:
        ans.update(positive_best=sum(Decimal(r['best'])>0 for r in rows),
                   positive_worst=sum(Decimal(r['worst'])>0 for r in rows),
                   with_seams_zero_worst=sum(r['seams']>0 and Decimal(r['worst'])==0 for r in rows),
                   worst_max=str(max(Decimal(r['worst']) for r in rows)))
    return ans


def run():
    bygroup=defaultdict(list)
    with (HERE/'valleys.tsv').open(encoding='utf8') as f:
        old={(r['case'],r['arm'],int(r['index'])):r for r in csv.DictReader(f,delimiter='\t')}
    for tag in ('dev','probes'):
        for c in panels(tag,native=True):
            for arm in (['record'] if tag=='probes' else ['4','6']):
                for key,a,b in c.pairs(6 if arm=='6' else 4):
                    gap=old[c.name,arm,key]['real_r']
                    bygroup[arm].append(check(arm,c.name,key,a,b,gap,c.graph))
    with (HERE/'crosscheck'/'holdout.tsv').open(encoding='utf8') as f:
        other={(r['case'],r['member'],r['panel'],r['arm'],int(r['stage'])):r
               for r in csv.DictReader(f,delimiter='\t')}
    for tags,a,b in additions({}):
        name,member,panel,arm,stage=[tags[k] for k in ('case','member','panel','arm','stage')]
        extra=other[name,member,panel,arm,stage]
        assert (route_sha(a),route_sha(b))==(extra['source'],extra['target'])
        rec=check(member,name,f'{panel}_{arm}_{stage}',a,b,extra['real_r'])
        bygroup[member].append(rec)
    assert len(old)+len(other)==727
    summary={key:summarize(rows) for key,rows in bygroup.items()}
    print(summary)
    (HERE/'joint.json').write_bytes((json.dumps(summary,indent=2)+'\n').encode())
    with (HERE/'joint.tsv').open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f, fieldnames=bygroup['record'][0], delimiter='\t',lineterminator='\n')
        w.writeheader()
        for group in bygroup.values(): w.writerows(group)


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=48
        run()
