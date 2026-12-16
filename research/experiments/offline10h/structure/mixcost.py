"""Whole-input paired comparison of work, effects by family, and leave-one-family-out sensitivity."""
from common import *
from collections import defaultdict
import re
def table(label,a,b):
    data=readcsv(HERE/(label+'.csv'))
    grouped=defaultdict(dict)
    for q in data:grouped[q['case'],q['seed']][int(q['mode'])]=q
    rows=[]
    for (case,seed),g in sorted(grouped.items()):
        x,y=g[a],g[b]
        assert x['input_sha']==y['input_sha'] and x['source']==y['source']
        assert x['seconds']==y['seconds']
        row=dict(panel=label,test=a,control=b,case=case,seed=seed,family=re.sub('[0-9]{3}$','',case.split('-')[-1]),
                 delta=float(x['score'])-float(y['score']),chains=None,steps=None,scans=None,overhead=None,rate=None)
        if x['status']==y['status']=='ok':
            p,q=(list(map(float,r['err'].split())) for r in [x,y])
            if min(q[-3:])>0 and min(p[-3:])>0:
                row.update(chains=p[-3]/q[-3],steps=p[-2]/q[-2],scans=p[-1]/q[-1],overhead=p[-4]/p[-1],rate=p[2]/p[-3])
        rows.append(row)
    v=defaultdict(list)
    for q in rows:v[q['family']].append(q['delta'])
    m=[statistics.mean(t) for t in v.values()];n=len(m)
    print(label,a,b,'family wins',sum(x>0 for x in m),'of',n,'loo',round((sum(m)-max(m))/(n-1),6),round((sum(m)-min(m))/(n-1),6))
    print('work',*(round(statistics.mean(q[k] for q in rows if q[k]!=None),6) for k in ['chains','steps','scans','overhead','rate']))
    print('top',sorted(zip(np.round(m,6),v))[-3:],'bottom',sorted(zip(np.round(m,6),v))[:3])
    return rows
if __name__=='__main__':
    panels={'second4':[(3,0),(3,6),(7,0),(7,6)],'confirm4':[(1,0),(1,2)]}
    for label,arms in panels.items():
        if not (HERE/(label+'.csv')).exists():continue
        writecsv(HERE/(label+'-scope.csv'),[q for a,b in arms for q in table(label,a,b)])
