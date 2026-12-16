"""More exact budgets and a separately seeded final pressure panel. Freeze before evaluating the latter."""
from trident import *
from tree_cases import payload,trial
LAST=HERE/'findings/cut'
def path(kind):return LAST/(kind+'.jsonl')
def freeze(kind):
    rows=[]
    if kind=='strict':
        for old,a in zip(map(json.loads,COLD.read_text().splitlines()),roots()):
            if not old['complete']:
                q=json.loads((WORK/'steps32.0'/(a['case']+'-2.json')).read_text())
                rows.append(dict(a,case=a['case'].replace('new','strict'),seconds=q['time'],nodes=q['nodes'],lower=q['lower']))
    else:
        folder=WORK/'coldproof';folder.mkdir(exist_ok=True)
        for i in range(15):
            f=['uniform','rail','pins'][i%3];k=[2,6,10,15,21][i//3]
            n=[499,463,483][(i+2*(i//3))%3];seed=1416782417+i*3187
            name=f'guard{i}-{f}{k}'
            filename=folder/(name+'.json')
            if not filename.exists():
                q=probe(generate(f,n,seed,k),32,2)
                dump(filename,dict(case=name,f=f,n=n,k=k,seed=seed,B=q['optimum'],order=q['order'],complete=not q['timeout'],
                    seconds=q['time'],nodes=q['nodes'],lower=q['lower']))
            rows.append(json.loads(filename.read_text()))
    import hashlib
    for a in rows:a['sha256']=hashlib.sha256(payload(a)).hexdigest()
    data=''.join(json.dumps(a,separators=(',',':'),sort_keys=True)+'\n' for a in rows).encode()
    if path(kind).exists():assert data==path(kind).read_bytes()
    else:path(kind).write_bytes(data)
def restore(kind):
    OUT.mkdir(parents=True,exist_ok=True)
    rows=list(map(json.loads,path(kind).read_text().splitlines()))
    assert len(rows)==(6 if kind=='strict' else 15)
    for a in rows:
        raw=payload(a);p=casefile(a['case']);meta=p.with_suffix('.json')
        if p.exists():assert raw==p.read_bytes()
        else:p.write_bytes(raw)
        assert a['sha256']==sha(p)
        if meta.exists():assert json.loads(meta.read_text())['sha256']==sha(p)
        else:dump(meta,{k:a[k] for k in ('case','sha256','B','seed','k','n')})
        z=bench.parse(p)
        val=bench.inspect(z,' '.join(map(str,a['order'])))
        assert val['status']=='ok' and val['cost']==z.B==a['B']
    print('rebuilt',kind,len(rows),'exhaustive',sum(x['complete'] for x in rows),flush=True)
    return rows
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('kind',choices=['strict','guard']);p.add_argument('--freeze',action='store_true')
    p.add_argument('--run');p.add_argument('--versions');p.add_argument('--until');p.add_argument('--slots',type=int,default=2)
    o=p.parse_args()
    if o.freeze:freeze(o.kind)
    rows=restore(o.kind)
    if o.run:
        trial(rows,o.run,o.versions.split(','),o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None)
        from release import report
        report(o.run)
