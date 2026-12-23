"""Read the frozen words. No reevaluation or generation of candidates here."""
from collections import Counter,defaultdict
from decimal import Decimal
import csv
import gzip
import json
from orbits import HERE,PANEL,ROUTES,read,sha,sources


def json_lines(name):
    return [json.loads(q) for q in (HERE/name).read_text(encoding='utf8').splitlines()]


def all_tables():
    observations=read(PANEL/'observed.tsv')
    thresholds=read(PANEL/'valleys.tsv')
    old={r['word_sha']:[r['case'],r['label']] for name in ('dev','probes')
         for r in read(ROUTES/(name+'-routes.tsv'))}
    raw={r['id']:r for r in json_lines('audit.jsonl')}
    projection={r['id']:r for r in json.loads((HERE/'projection.json').read_text(encoding='utf8'))['rows']}
    references={(r['id'],r['word_sha']):r for r in json_lines('witnesses.jsonl')}
    words=defaultdict(list)
    recurred=[]
    with gzip.open(HERE/'high-words.tsv.gz','rt',encoding='ascii') as f:
        for item in csv.DictReader(f,delimiter='\t'):
            i=int(item['id'])
            assert Decimal(item['score'])>Decimal(thresholds[i]['lower'])
            w=tuple(map(int,item['word'].split()))
            assert sha(w)==item['sha']
            words[i].append((w,item['score'],item['sha']))
            if item['sha'] in old:
                recurred.append([i,item['sha'],old[item['sha']]])
    exposed=[]
    for name,cases in sources().items():
        for i,obs,a,b,gs,who,watch,joins in cases:
            assert len(words[i])==raw[i]['statistics'].get('high',0)
            for w,p,digest in words[i]:
                for j in joins:
                    now=w[j:j+2]
                    if now in (a[j:j+2],b[j:j+2]):
                        continue
                    kind='cross' if now in ((a[j],b[j+1]),(b[j],a[j+1])) else 'new'
                    z=references[i,digest]
                    exposed.append(dict(id=i,case=name,arm=obs['arm'],seed=obs['index'],
                                        kind=kind,slot=j+1,A=a[j:j+2],B=b[j:j+2],actual=now,
                                        word_sha=digest,score=p,low=thresholds[i]['lower'],
                                        single=bool(z['badge']&3),script=bool(z['badge']&60)))
    def totals(keys):
        count=sum((Counter(raw[i]['statistics']) for i in keys),Counter())
        features=Counter(label for i in keys for label in raw[i]['types'])
        props=Counter(k for i in keys for k,v in projection[i].items() if k in
                      ('whole','contact','some_join','head','tail') and v)
        high=[i for i in keys if words[i]]
        assert props['whole']==sum(raw[i]['no_local_extension'] for i in keys)
        return dict(pairs=len(keys),distinct_AB=len({(observations[i]['A'],observations[i]['B']) for i in keys}),
                    high_pairs=len(high),word_counts=dict(count),highs_by_type=dict(features),
                    physical_projection=dict(props),either_extreme=sum(projection[i]['head'] or projection[i]['tail'] for i in keys),
                    slot_pairs=sum(projection[i]['slot_total'] for i in keys),
                    slot_refuted=sum(projection[i]['slot_refuted'] for i in keys),
                    with_slot_refuted=sum(projection[i]['slot_refuted']>0 for i in keys),
                    orders=sum(raw[i]['order_tests'] for i in keys),order_refuted=sum(raw[i]['order_refuted'] for i in keys),
                    with_order_refuted=sum(raw[i]['order_refuted']>0 for i in keys),
                    all_order_refuted=sum(raw[i]['order_refuted']==raw[i]['order_tests'] for i in keys),
                    literal_pairs=sum(bool(raw[i]['types'].get('literal')) for i in keys))
    summary={'all':totals(list(raw))}
    summary.update({arm:totals([i for i in raw if raw[i]['arm']==arm]) for arm in ['record','4','6']})
    for min_k in (4,6):
        summary[f'at_least_{min_k}']=totals([i for i in raw if int(observations[i]['k'])>=min_k])
    for kind in ('cross','new'):
        rows=[r for r in exposed if r['kind']==kind]
        summary[kind]=dict(word_joins=len(rows),ids=sorted({r['id'] for r in rows}),
                           different_AB=len({(observations[r['id']]['A'],observations[r['id']]['B']) for r in rows}),
                           task_edges=sorted({(r['case'],*r['actual']) for r in rows}),
                           graph_count=len({r['case'] for r in rows}))
    for tag,mask in [('single',3),('script',60)]:
        selected=[r for r in references.values() if r['badge']&mask]
        summary[tag]=dict(all_high=len(selected),pairs=len({r['id'] for r in selected}),
                          direct_cross=len({r['id'] for r in selected if 'physical' in r['types']}))
    return dict(summary=summary,other_record=recurred,seam_readings=exposed)


if __name__=='__main__':
    data=all_tables()
    print(json.dumps(data['summary'],indent=2))
    assert (HERE/'summary.json').read_text(encoding='utf8')==json.dumps(data,indent=2)+'\n'
