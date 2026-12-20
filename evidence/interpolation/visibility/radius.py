"""Exhaustive discrete readings on the 943 recorded pairs; the masks are already fixed."""
from collections import Counter,defaultdict
from pathlib import Path
from decimal import Decimal
import csv
import json
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from slots import route_sha
from angles import old_pairs


def metrics(row,a,b):
    k=row['k']
    above=row['high']
    colors=defaultdict(list)
    for j in range(k):
        colors[tuple(w>>j&1 for w in above)].append(j)
    groups=list(colors.values())
    d=max(map(len,groups),default=0)
    wt=row['weight']
    point=max((sum(wt[j] for j in gr) for gr in groups),default=0)
    set_above=set(above)
    assert above==sorted(set_above)
    lattice=all((x&y) in set_above and (x|y) in set_above for p,x in enumerate(above) for y in above[:p])
    ids={}
    edges=[]
    for w in above:
        word=[v if s>=0 and w>>s&1 else u for s,u,v in zip(row['who'],a,b)]
        bits=0
        for e in zip(word,word[1:]):
            bits|=1<<ids.setdefault(e,len(ids))
        assert bits.bit_count()==len(a)-1
        edges.append(bits)

    all_words=len(above)
    distances=[[] for _ in range(3)]
    for pos,v in enumerate(above):
        for i,w in enumerate(above[:pos]):
            diff=w^v
            tasks=sum(t for j,t in enumerate(wt) if diff>>j&1)
            nb=(edges[pos]^edges[i]).bit_count()//2
            for arr,z in zip(distances,(diff.bit_count(),tasks,nb)):
                arr.append((z,i,pos))

    def diameter_between_ends(arr):
        if all_words==1: return 0
        roots=list(range(all_words))
        def root(x):
            while roots[x]!=x:
                roots[x]=roots[roots[x]]
                x=roots[x]
            return x
        for h,i,j in sorted(arr):
            u,v=root(i),root(j)
            if u==v: continue
            roots[v]=u
            if root(0)==root(all_words-1): return h
        raise AssertionError

    r,t,broke=[diameter_between_ends(arr) for arr in distances]
    for arr in distances: arr.clear()
    assert r>=d and t>=point and (not lattice or (r==d and t==point))
    assert (r>1)==(Decimal(row['gap'])>0)
    assert (r==k)==(all_words==2 or k==0)
    sync={sum(1<<i for i in gr) for gr in groups}
    full=(1<<k)-1
    certificate=0
    if r>d:
        # find the first locked obstruction to movement at capacity d
        todo=[0]
        seen={0}
        while todo:
            x=todo.pop()
            for y in above:
                if y not in seen and (x^y).bit_count()<=d:
                    seen.add(y)
                    todo.append(y)
        assert full not in seen
        certificate=len(seen)
    return dict(panel=row['group'],case=row['case'],index=row['index'],k=k,labels=len(groups),
                above=all_words,lattice=int(lattice),d=d,r=r,sync_tasks=point,r_tasks=t,
                r_lost=broke,d_component=certificate,gap=row['gap'],
                parts=' '.join(f'{m:x}' for m in sorted(sync)))


def summary(rows):
    yes=[x for x in rows if x['r']>1]
    ones=[x for x in rows if x['k']==1]
    return dict(total=len(rows),one=len(ones),dip=len(yes),only_ends=sum(r['above']==2 for r in yes),
                d_equals_r=sum(x['d']==x['r'] for x in yes),
                d1_obstructions=sum(x['d']==1 for x in yes),
                lattice=sum(x['lattice'] for x in yes),tasks_exact=sum(x['sync_tasks']==x['r_tasks'] for x in yes),
                radius=dict(sorted(Counter(x['r'] for x in yes).items())),
                max_gap=max((x['r']-x['d'] for x in yes),default=0),
                max_task_gap=max((x['r_tasks']-x['sync_tasks'] for x in yes),default=0))


def run():
    rows=[]
    words={}
    for _,_,_,_,a,b,_ in old_pairs():
        words[route_sha(a)]=a
        words[route_sha(b)]=b
    with gzip.open(HERE/'angles.jsonl.gz','rt',encoding='utf8') as stream:
        for line in stream:
            rec=json.loads(line)
            rows.append(metrics(rec,words[rec['a']],words[rec['b']]))
    assert len(rows)==943
    with (HERE/'radius.tsv').open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=rows[0],delimiter='\t',lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    stats={t:summary([r for r in rows if r['panel']==t or r['panel'].startswith(t)])
           for t in ('record','4','6','H','P','S','Z')}
    stats['total']=summary(rows)
    print(json.dumps(stats['total']))
    print([r for r in rows if r['r']>r['d']][:4])
    (HERE/'radius.json').write_bytes((json.dumps(stats,indent=2)+'\n').encode())


if __name__=='__main__':
    run()
