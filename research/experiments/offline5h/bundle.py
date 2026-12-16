"""Terminal-only reference archive and independent recalculation. No solver is called."""
from analyze import *
import build
DIR=HERE/'findings'/'reference'
def save(include_focus):
    main=load('ref')
    assert {r['path'].stem for r in main}=={key(j) for j in reference(list(spec('dev')))}
    batch=main+(load('focus') if include_focus else [])
    if include_focus:assert len(batch)==1554
    orders=DIR/'orders.txt'
    with orders.open('w',encoding='ascii',newline='\n') as f:
        for r in batch:print(r['path'].stem,*r['order'],file=f)
    details={v:json.loads((BIN/(v+'.json')).read_text()) for v in BASE}
    for r in batch:
        x=details[r['version']]
        assert x['source_sha']==r['source_sha'] and x['exe_sha']==r['exe_sha']
    cases=[json.loads(casefile(n).with_suffix('.json').read_text()) for n,*_ in spec('dev')]
    data=dict(compiler=details,cases=cases,order_sha=sha(orders),rows=len(batch),first=min(x['start'] for x in batch),last=max(x['stop'] for x in batch))
    (DIR/'manifest.json').write_text(json.dumps(data,indent=2,ensure_ascii=True)+'\n',encoding='ascii',newline='\n')
def rows(name):
    with (DIR/name).open('r',encoding='utf8') as f:return list(csv.DictReader(f))
def verify(regenerate=False):
    if regenerate:
        from cases import generate
        for case in spec('dev'):generate(*case)
    ms=json.loads((DIR/'manifest.json').read_text())
    assert ms['order_sha']==sha(DIR/'orders.txt')
    inputs={c['name']:c['sha256'] for c in ms['cases']}
    assert len(inputs)==64
    m=rows('runs.csv')
    if ms['rows']>1536:m+=rows('long300.csv')
    assert len(m)==ms['rows']
    results={key((r['version'],r['case'],float(r['seconds']),int(r['seed']))):r for r in m}
    required={key(j) for j in reference(list(spec('dev')))}
    assert len(results)==len(m) and required=={k for k in results if int(results[k]['seconds'])!=300}
    scored=collections.defaultdict(dict)
    orderkeys=set()
    for line in (DIR/'orders.txt').read_text().splitlines():
        k,*s=line.split();assert k not in orderkeys;orderkeys.add(k)
        r=results[k];case=r['case'];version=r['version'];seed=int(r['seed'])
        z,h=readcase(case);a=list(map(int,s));info=bench.score(z,[x-1 for x in a])
        assert h==inputs[case]==r['input_sha'] and info['status']==r['status']=='ok'
        assert ms['compiler'][version]['source_sha']==r['source_sha']
        for field in ['score','cost','B','quality','E']:
            assert abs(float(r[field])-info[field])<1.e-8
        assert seed not in scored[case,version]
        scored[case,version][seed]=dict(order=a,**info)
    assert orderkeys==set(results)
    e=rows('effects.csv');h=rows('frequency.csv')
    assert len(e)==192 and len(h)==1152
    hits={(r['case'],r['version'],int(r['support'])):r for r in h}
    for r in e:
        tag=(r['case'],r['version']);d=scored[tag]
        five=[d[SEED[i]] for i in [0,1,3,4,5]]
        a=five[0];b=d[SEED[7]];top=max(x['score'] for x in five)
        metric=dict(d25=d[SEED[2]]['score']-top,d100=b['score']-a['score'],d100best=b['score']-top,
                    **pieces(a,b),**shape(a['order'],b['order']))
        for x,val in metric.items():assert abs(val-float(r[x]))<1.e-8
        lookup=collections.Counter((i,j) for x in five for i,j in zip(x['order'],x['order'][1:]))
        support=collections.Counter(lookup.values())
        kept=collections.Counter(lookup[i,j] for i,j in zip(b['order'],b['order'][1:]))
        for p in range(6):
            rec=hits[(*tag,p)]
            assert int(rec['hit'])==kept[p] and int(rec['offered'])==support[p]
    for file in ['best.jsonl']+(['best_plus.jsonl'] if ms['rows']>1536 else []):
        best=[json.loads(x) for x in (DIR/file).read_text().splitlines()]
        assert len(best)==len(set(r['case'] for r in best))==64
        for r in best:
            v=scored[r['case'],r['version']][r['seed']]
            target=max(y['score'] for s in BASE for seed,y in scored[r['case'],s].items() if file!='best.jsonl' or seed!=SEED[8])
            assert v['order']==r['order'] and abs(v['score']-r['score'])<1.e-9 and abs(v['score']-target)<1.e-9
    print(len(inputs),'graphs;',len(m),'outputs;',len(e),'comparisons;',len(h),'support bins; all verified',flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');p.add_argument('--focus',action='store_true')
    p.add_argument('--regenerate',action='store_true')
    o=p.parse_args()
    if o.save:save(o.focus)
    verify(o.regenerate)
