"""Freeze the actual budgets from a time-capped run. Rebuild pressure inputs from those, not a new timed run."""
from conflict import *
import hashlib
CUT=HERE/'findings/cut'
WIT=CUT/'witnesses.jsonl'
def export():
    rows=sorted([json.loads(p.read_text()) for p in DIR.glob('conf*.json')],key=lambda x:x['seed'])
    assert len(rows)==18
    blob=''.join(json.dumps(r,separators=(',',':'),sort_keys=True)+'\n' for r in rows).encode()
    CUT.mkdir(exist_ok=True)
    if WIT.exists():assert WIT.read_bytes()==blob
    else:WIT.write_bytes(blob)
def rebuild():
    rows=[json.loads(x) for x in WIT.read_text().splitlines()]
    OUT.mkdir(parents=True,exist_ok=True)
    for a in rows:
        blob=generate(a['f'],a['n'],a['seed'],a['k'])
        p=casefile(a['case'])
        raw=b' '.join(blob.split(b'\n')[0].split()[:2]+[str(a['optimum']).encode()])+b'\n'+blob.split(b'\n',1)[1]
        assert hashlib.sha256(raw).hexdigest()==a['input_sha']
        if p.exists():assert p.read_bytes()==raw
        else:p.write_bytes(raw)
        meta=p.with_suffix('.json')
        if meta.exists():assert json.loads(meta.read_text())['sha256']==a['input_sha']
        else:dump(meta,dict(sha256=a['input_sha'],name=a['case'],n=a['n'],seed=a['seed'],B=a['optimum']))
        z=bench.parse(p)
        v=bench.inspect(z,' '.join(map(str,a['order'])))
        assert v['status']=='ok' and v['cost']==a['optimum']==z.B
    print('rebuilt',len(rows),'valid',sum(1-r['timeout'] for r in rows),'finished',flush=True)
    return [a['case'] for a in rows]
def report(labels,save):
    rows=sorted((r for label in labels for r in load(label)),key=lambda x:(x['case'],x['version']))
    names=sorted(set(r['version'] for r in rows))
    print('versions',names)
    groups=collections.defaultdict(dict);allrows=[]
    for r in rows:
        k=r['case'];v=r['version'];assert v not in groups[k]
        groups[k][v]=r
        entry={j:r.get(j) for j in 'case version status score cost B wall cpu peak_ws source_sha input_sha'.split()}
        entry['delta']=r['cost']-r['B'] if 'cost' in r else ''
        allrows.append(entry)
    for case,g in sorted(groups.items(),key=lambda kv:int(kv[0][4:].split('-')[0])):
        print(case,' '.join(str(g[x]['cost']-g[x]['B']) if x in g and 'cost' in g[x] else g.get(x,{}).get('status','_') for x in names))
    for x in names:
        rr=[r for r in rows if r['version']==x]
        print(x,collections.Counter(r['status'] for r in rr),max(r['wall'] for r in rr))
    if save:
        assert all(sorted(g)==names for g in groups.values()) and len(groups)==18
        table(CUT/(save+'.csv'),allrows)
        with (CUT/(save+'-orders.txt')).open('w',encoding='ascii',newline='\n') as f:
            for r in rows:print(r['case'],r['version'],*r.get('order',[]),file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--export',action='store_true')
    p.add_argument('--run');p.add_argument('--versions');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until');p.add_argument('--labels');p.add_argument('--save')
    o=p.parse_args()
    if o.export:export()
    graphs=rebuild()
    if o.run:
        rng=random.Random(58322673)
        jobs=[]
        for case in graphs:
            x=[(name+'-raw',case,4.52,0) for name in o.versions.split(',')]
            rng.shuffle(x);jobs+=x
        execute(o.run,jobs,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,False,timeout=5.)
    if o.labels or o.run:report((o.labels or o.run).split(','),o.save)
