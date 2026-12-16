"""Verify all post-H2 ordinary references independently of local traces. Build one front per development input."""
from trial import *
from horizon import arcs
HOLD=HERE/'findings/reference'
def gather():
    info=lambda name:list(map(json.loads,(HOLD/name).read_text().splitlines()))
    primary=info('best_plus.jsonl')
    repeated=info('long-orders.jsonl')
    extra=[]
    for tag in ['far900','retry']:
        seq={}
        for line in (HOLD/(tag+'.txt')).read_text().splitlines():
            g,v,*p=line.split();seq[g,v]=list(map(int,p))
        for r in csv.DictReader((HOLD/(tag+'.csv')).open()):
            extra.append(dict(case=r['case'],version=r['version'],seconds=900,seed=int(r['seed']),order=seq[r['case'],r['version']],
                input_sha=r['input_sha'],source_sha=r['source_sha'],score=float(r['score']),cost=int(r['cost']),tag=tag))
    assert len(primary)==64 and len(repeated)==96 and len(extra)==22
    for q in primary:q['tag']='H2'
    for q in repeated:q['tag']='repeat100'
    return primary+repeated+extra
def publish(save):
    out=[]
    data=sorted(gather(),key=lambda r:r['case'])
    groups=collections.defaultdict(list)
    for r in data:
        name=r['case'];z,signature=readcase(name)
        assert r['input_sha']==signature
        a=r['order'];sc=bench.inspect(z,' '.join(map(str,a)))
        assert sc['status']=='ok' and sc['cost']==r['cost'] and abs(sc['score']-r['score'])<1e-8
        r.update({k:sc[k]for k in ['quality','E','score']});groups[name].append(r)
    for name,g in sorted(groups.items()):
        a=max(g,key=lambda t:t['score']);q=g[0]
        assert q['tag']=='H2'
        out.append({k:a[k]for k in 'case version seconds seed input_sha source_sha score cost quality E order tag'.split()}|dict(delta_H2=a['score']-q['score']))
    print('independently checked',len(data),'including all post-H2 orders',len(data)-64)
    print('highest',len(out),collections.Counter(q['tag'] for q in out),collections.Counter(q['version'] for q in out),collections.Counter(q['seconds'] for q in out))
    print('total gain over archived H2 peaks',sum(x['delta_H2']for x in out))
    dst=HOLD/'frontier.jsonl';raw=''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n'for r in out).encode()
    if not dst.exists() and save:dst.write_bytes(raw)
    else:
        old=list(map(json.loads,dst.read_text().splitlines()))
        assert len(old)==len(out)
        for g,h in zip(out,old):
            assert g['order']==h['order'] and g['case']==h['case'] and abs(g['score']-h['score'])<1e-8
if __name__=='__main__':publish('--save' in sys.argv)
