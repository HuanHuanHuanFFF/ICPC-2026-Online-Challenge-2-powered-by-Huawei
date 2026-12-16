"""Hold out new precedence conflicts and enforce the proven minimum on the original six censored cases."""
from ranktree import *
import hashlib
COLD=CUT/'generalization.jsonl'
STORAGE=WORK/'pricerefs'
def witness_spec():
    for i in range(24):
        f=['uniform','rail','pins'][i%3];k=[2,4,7,10,14,18,22,26][i//3]
        n=[460,482,500][(i+i//3)%3]
        yield f'new{i}-{f}{k}',f,n,1310208637+2237*i,k
def freeze():
    STORAGE.mkdir(exist_ok=True)
    rows=[]
    for line in WIT.read_text().splitlines():
        a=json.loads(line)
        if not a['timeout']:continue
        old=json.loads((WORK/'tree-40.0'/(a['case']+'.json')).read_text())
        assert not old['timeout'] and old['optimum']<=a['optimum'] and old['input_sha']==a['input_sha']
        rows.append(dict(case=a['case'].replace('conf','hard'),f=a['f'],n=a['n'],seed=a['seed'],k=a['k'],
            B=old['optimum'],order=old['order'],complete=True,seconds=old['time'],nodes=old['nodes'],lower=old['lower']))
    for name,f,n,seed,k in witness_spec():
        raw=generate(f,n,seed,k)
        p=STORAGE/(name+'.json')
        if not p.exists():
            q=test_tree(raw,12)
            dump(p,dict(case=name,f=f,n=n,seed=seed,k=k,B=q['optimum'],order=q['order'],complete=not q['timeout'],
                seconds=q['time'],nodes=q['nodes'],lower=q['lower']))
        a=json.loads(p.read_text())
        rows.append(a)
        print(name,a['complete'],a['seconds'],a['nodes'],a['B']-a['lower'],flush=True)
    for a in rows:a['sha256']=hashlib.sha256(payload(a)).hexdigest()
    blob=''.join(json.dumps(a,separators=(',',':'),sort_keys=True)+'\n' for a in rows).encode()
    if COLD.exists():assert blob==COLD.read_bytes()
    else:COLD.write_bytes(blob)
def payload(a):
    raw=generate(a['f'],a['n'],a['seed'],a['k'])
    return b' '.join(raw.split(b'\n')[0].split()[:2]+[str(a['B']).encode()])+b'\n'+raw.split(b'\n',1)[1]
def remake():
    OUT.mkdir(parents=True,exist_ok=True)
    rows=list(map(json.loads,COLD.read_text().splitlines()))
    assert len(rows)==30
    for a in rows:
        p=casefile(a['case']);meta=p.with_suffix('.json')
        data=payload(a);assert hashlib.sha256(data).hexdigest()==a['sha256']
        if p.exists():assert p.read_bytes()==data
        else:p.write_bytes(data)
        if meta.exists():assert json.loads(meta.read_text())['sha256']==a['sha256']
        else:dump(meta,{k:a[k] for k in ('case','n','k','seed','sha256','B')})
        z=bench.parse(p);r=bench.inspect(z,' '.join(map(str,a['order'])))
        assert r['cost']==a['B'] and r['status']=='ok'
    print('validated',len(rows),'complete',sum(a['complete'] for a in rows),flush=True)
    return rows
def trial(rows,label,versions,slots,cutoff):
    r=random.Random(151738)
    jobs=[]
    for a in rows:
        part=[(v+'-raw',a['case'],4.52,0) for v in versions]
        r.shuffle(part);jobs+=part
    execute(label,jobs,slots,cutoff,False,timeout=5.)
def compare_test(labels,save):
    rows=[r for label in labels for r in load(label)]
    group=collections.defaultdict(dict)
    for r in rows:
        name=r['case'];key=r['version'];assert key not in group[name]
        group[name][key]=r
    names=sorted(set(r['version'] for r in rows))
    for v in names:
        for s in ['hard','new']:
            data=[r for r in rows if r['case'].startswith(s) and r['version']==v]
            if not data:continue
            print(v,s,collections.Counter(r['status'] for r in data),round(max(r['wall'] for r in data),4),
                [r['case'] for r in data if r['status']!='ok'])
    if save:
        assert len(group)==30 and all(sorted(v)==names for v in group.values())
        rows.sort(key=lambda a:(a['case'],a['version']))
        table(CUT/(save+'.csv'),[{k:r.get(k,'') for k in 'case version status score cost B wall cpu peak_ws source_sha input_sha'.split()} for r in rows])
        with (CUT/(save+'-orders.txt')).open('w',encoding='ascii',newline='\n') as f:
            for r in rows:print(r['case'],r['version'],*r.get('order',[]),file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--freeze',action='store_true');p.add_argument('--run')
    p.add_argument('--versions');p.add_argument('--slots',type=int,default=2)
    p.add_argument('--until');p.add_argument('--labels');p.add_argument('--save')
    o=p.parse_args()
    if o.freeze:freeze()
    rows=remake()
    if o.run:trial(rows,o.run,o.versions.split(','),o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None)
    if o.labels or o.run:compare_test((o.labels or o.run).split(','),o.save)
