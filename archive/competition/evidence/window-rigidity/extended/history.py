"""Structural diagnostics for fixed endpoints only. No graph matrices or candidate generation."""
from collections import Counter
from decimal import Decimal
from hashlib import sha256
from itertools import permutations
from math import prod
from pathlib import Path
import csv
import json
import sys

from margins import full_domain

HERE = Path(__file__).resolve().parent
EVIDENCE = HERE.parents[1]
ROUTES = EVIDENCE/'given-routes'
INTERP = EVIDENCE/'interpolation'
sys.path.insert(0,str(ROUTES))
from route_sources import dev_rows,probe_rows,h10_sources


def read(path):
    return list(csv.DictReader(path.read_text(encoding='utf8').splitlines(),delimiter='\t'))


def sha(word):
    return sha256((' '.join(map(str,word))+'\n').encode('ascii')).hexdigest()


def blocks(a,b):
    target = {v:i for i,v in enumerate(b)}
    mapping = [target[x] for x in a]
    remaining = {i for i,v in enumerate(mapping) if i!=v}
    cycles = []
    while remaining:
        x = min(remaining)
        c = [x]
        y = mapping[x]
        while x!=y:
            c.append(y)
            y=mapping[y]
        remaining.difference_update(c)
        cycles.append(c)
    # Merge precisely the interleaved support sets. A second support has to
    # sit inside a single circular gap of the first one to avoid a crossing.
    sets = []
    for c in cycles:
        cur = list(c)
        rest = []
        for S in sets:
            pos = [i in cur for i in sorted(S+cur)]
            if sum(p!=q for p,q in zip(pos,pos[1:]+pos[:1]))>=4:
                cur.extend(S)
            else:
                rest.append(S)
        sets = rest+[sorted(cur)]
    groups = sorted(sets)
    owner = [-1]*len(a)
    for j,group in enumerate(groups):
        for i in group:
            owner[i] = j
    def choices(i):
        if owner[i]<0:
            return {a[i]}
        group = groups[owner[i]]
        tasks = {a[j] for j in group if (j-i)*(mapping[j]-i)<=0}
        assert (len(tasks)==2)==(i in (group[0],group[-1]))
        return tasks
    return cycles,groups,owner,choices


def finite():
    total = Counter()
    for n in range(1,8):
        for b in permutations(range(1,n+1)):
            a,slots,whole = full_domain(b)
            cs,gs,who,choices = blocks(a,b)
            assert (len(slots)==len(whole))==(sum(map(len,cs))==2*len(gs))
            total['pairs']+=1
            for i in range(n):
                x = choices(i)
                assert x=={w[i] for w in whole}
                total['positions'] += 1
                if i and who[i]!=who[i-1] and min(who[i-1:i+1])>=0:
                    s = {(u,v) for u in choices(i-1) for v in x}
                    assert s=={w[i-1:i+1] for w in whole}
                    total['joins'] += 1
    return total


def historical():
    reports = read(INTERP/'observed.tsv')
    evidence = read(INTERP/'certificates.tsv')
    sources = {}
    probe = probe_rows(h10_sources()[1])
    dev = dev_rows({r['case']:{'sha256':r['graph_sha']} for r in read(ROUTES/'dev-graphs.tsv')})
    for stream in [probe,dev]:
        for case,items in stream:
            for word,report in items.values():
                sources[case,sha(word)] = word
    assert len(evidence)==len(reports)==433
    rows = []
    for ref,old in zip(reports,evidence):
        assert all(ref[tag]==old[tag] for tag in ['case','arm','index','k'])
        a,b = (sources[ref['case'],ref[tag]] for tag in ['A','B'])
        assert sorted(a)==sorted(b)==list(range(1,len(a)+1))
        cs,gs,who,choices = blocks(a,b)
        k = len(gs)
        m = sum(map(len,cs))
        assert (len(cs),m,k)==tuple(int(ref[key]) for key in ('raw','moved','k'))
        seen = set()
        for i,(u,v) in enumerate(zip(who,who[1:])):
            if u==v:
                seen.update([(a[i],a[i+1]),(b[i],b[i+1])])
            else:
                seen.update((x,y) for x in {a[i],b[i]} for y in {a[i+1],b[i+1]})
        info = dict(case=ref['case'],arm=ref['arm'],index=ref['index'],k=k,moved=m,
                    same_domain=int(m==2*k),full_count_lb=prod(map(len,cs)),
                    slot_count=2**k,has_dip=int(Decimal(old['gap'])>0))
        for tag in ('dip','tight'):
            mask = int(old[tag+'_mask'])
            counts = []
            if int(old[tag+'_seams'])>0:
                assert mask.bit_count()==2
                for i,(u,v) in enumerate(zip(who,who[1:])):
                    if min(u,v)>=0 and u!=v and ((1<<u)|(1<<v))==mask:
                        labels = {(x,y) for x in choices(i) for y in choices(i+1)}
                        assert len(labels&seen)==4
                        assert len(labels)%2==0
                        counts.append(len(labels))
                assert counts
            info[tag+'_mask'] = mask
            info[tag+'_edge_options'] = counts
        rows.append(info)
    return rows


def summarize(rows):
    summary = dict(all=len(rows),same_domain=sum(r['same_domain'] for r in rows),
                   has_dip=sum(r['has_dip'] for r in rows))
    for tag in ['dip','tight']:
        sel=[r for r in rows if r[tag+'_edge_options']]
        opts=[r[tag+'_edge_options'] for r in sel]
        summary[tag] = dict(certified=len(sel),same_domain=sum(r['same_domain'] for r in sel),
                            min_options_4=sum(min(v)==4 for v in opts),
                            max_options_4=sum(max(v)==4 for v in opts),
                            physical_joins=sum(map(len,opts)),
                            joins_with_4=sum(v.count(4) for v in opts),
                            newly_visible=sum(sum(m-4 for m in v) for v in opts),
                            max_options=max(max(v) for v in opts),
                            at_least_100_fold=sum(r['full_count_lb']>=100*r['slot_count'] for r in sel))
    return summary


if __name__=='__main__':
    small = finite()
    rows = historical()
    summary = {a:summarize([r for r in rows if r['arm']==a]) for a in ['record','4','6']}
    summary['total']=summarize(rows)
    fingerprints = {p.name:sha256(p.read_bytes()).hexdigest() for p in
                    [INTERP/'observed.tsv',INTERP/'certificates.tsv',ROUTES/'route_sources.py']}
    print(small,summary)
    data = dict(sources=fingerprints,finite=small,summary=summary,rows=rows)
    assert Path(__file__).with_suffix('.json').read_text(encoding='utf-8')==json.dumps(data,indent=2)+'\n'
