"""Descriptive only. Same four independent screens for all R17 parent/child pairs with CF data."""
import csv,json,statistics
from prepare import a
from ledger import write
def load(name):return list(csv.DictReader((a/name).open(encoding='utf8')))
names=[x['name'] for x in json.loads((a/'recheck.json').read_bytes()) if x['name'].split('-')[0] in ('riskgrid','chainmix','wide','gates')]
assert len(names)==4
versions={x['version']:x for x in load('lineage.csv') if x['points']}
def subset(v):
    cases={t['case']:t for t in load('check'+v.replace('.','_')+'.csv')}
    assert all(cases[k]['status']=='valid' for k in names)
    return [float(cases[k]['points']) for k in names]
out=[]
for v,x in versions.items():
    p=x['parent']
    if p not in versions:continue
    diff=[a-b for a,b in zip(subset(v),subset(p))]
    out.append(dict(version=v,lane=x['lane'],parent=p,local4=round(sum(diff),7),official=round(float(x['points'])-float(versions[p]['points']),3),**dict(zip(names,diff))))
write('transfer.csv',out)
for family in ['all','strong']:
    z=[x for x in out if family=='all' or x['lane']!='B']
    for flag in (1,-1):
        t=[x for x in z if flag*x['local4']>0]
        print(family,'local sign',flag,'n',len(t),'CF down',sum(x['official']<0 for x in t),'CF up',sum(x['official']>0 for x in t))
    print('paired n',len(z),'r',round(statistics.correlation([x['local4'] for x in z],[x['official'] for x in z]),4))

