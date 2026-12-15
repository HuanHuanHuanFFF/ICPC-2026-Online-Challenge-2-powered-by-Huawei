"""Compact per-case evidence, endpoint accounting and matched-family checks."""
import csv
from math import log, isclose
from statistics import mean
from pathlib import Path
from analyze import read


def table(tag):
    return {(x['case'],int(x['rep']),int(x['arm'])):x for x in read(tag)}


fixed,wall,replay = map(table, ('fixed32','wall42','replay32'))
for i,x in wall.items():
    assert all(x[k]==fixed[i][k] for k in ('bh','beam','fw','fbound','rbound','f','r'))
for i,x in fixed.items():
    assert int(x['props'])==32*12288 and int(x['updates'])==31
    assert int(x['beamOver'])==int(x['hardOver'])==int(x['overSteps'])==0
    assert all(x[k+'Fit']==x[k+'Legal'] for k in ('pivot','reloc','single'))


def row(d,c,reps):
    def get(a,k='points'):
        return mean(float(d[c,q,a][k]) for q in reps)
    def effect(mask,k='points'):
        return mean(get(a|mask,k)-get(a,k) for a in range(8) if not a&mask)
    r={'case':c, 'beamDiff':effect(4,'beam')}
    a,b=(d[c,0,i] for i in (0,4))
    assert int(a['fbound']) <= int(b['fbound']) and int(a['rbound'])<=int(b['rbound'])
    # Exact endpoint log-mean decomposition, independent of decomposition order.
    w = r['beamDiff'] / log(float(b['beam'])/float(a['beam'])) if r['beamDiff'] else float(a['beam'])
    r['quality']=w*log(int(b['bq'])/int(a['bq']))
    r['risk']=-2e-6*w*(int(b['br'])-int(a['br']))
    r['cost']=-w*(int(b['bc'])-int(a['bc']))/int(a['B'])
    assert isclose(r['beamDiff'],r['quality']+r['risk']+r['cost'],abs_tol=1e-9)
    for k in ('sa','points'):
        for m,s in ((4,'chain'),(2,'base'),(1,'feedback')):
            r[f'{k}_{s}']=effect(m,k)
    for a,b in ((4,0),(6,4),(7,6),(7,0),(7,3),(7,5),(5,4),(3,2),(1,0)):
        r[f'D{a}{b}']=get(a)-get(b)
    if d is fixed:
        for a in (5,7):
            r[f'live_minus_replay{a}']=mean(float(replay[c,q,a]['diff']) for q in reps)
    return r


for tag,d,cases in (
        ('fixed',fixed,sorted({x[0] for x in fixed})),
        ('matched',fixed,sorted({x[0] for x in wall})),
        ('wall',wall,sorted({x[0] for x in wall}))):
    for reps in ((0,1),(0,),(1,)):
        rows=[row(d,c,reps) for c in cases]
        sums={k:sum(x[k] for x in rows) for k in rows[0] if k!='case'}
        if len(reps)>1:
            print(tag, {k:round(v,5) for k,v in sums.items()})
            print('chain beam cheaper on',sum(x['cost']>0 for x in rows),'of',len(rows))
            print('count 7-6',sum(x['D76']>1e-8 for x in rows),sum(x['D76']<-1e-8 for x in rows))
            if tag!='matched':
                with (Path(__file__).parent/(tag+'_effects.csv')).open('w',newline='') as f:
                    writer=csv.DictWriter(f,fieldnames=rows[0])
                    writer.writeheader()
                    for x in rows+[dict(case='TOTAL',**sums)]:
                        writer.writerow({k:(f'{v:.7f}' if k!='case' else v) for k,v in x.items()})
        else:
            print(tag,reps[0],{k:round(sums[k],5) for k in ('D76','D73','D70','D75')})
for a in range(8):
    xs=[x for (c,q,i),x in wall.items() if i==a]
    print('arm',a,'mean CPU',round(mean(float(x['cpu_s']) for x in xs),4),
          'SA seconds', round(mean(float(x['sa_s']) for x in xs),4))
