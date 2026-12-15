"""Summarize families and compare actual public pretests, retaining low totals."""
import csv, statistics
from decimal import Decimal as D
from prepare import a
from ledger import write
from compare import read,rows,q
L={'V'+z['version']:z for z in rows(a/'lineage.csv')}
O=sorted(rows(a/'online.csv'),key=lambda x:int(x['submission']))
P=read()
H={int(z['test']):max(q(z['historical_record']),q(z['current_record'])) for z in rows(a.parent/'r16/coverage.csv')}
families={}
out=[]
for z in O:
    v=z['version']
    k=L[v]['lane']
    l=k[0] if k[0] in 'EG' else k
    xs=[P[v][i]-P['V131'][i] for i in H]
    diff={i:P[v][i]-H[i] for i in H if P[v][i]>H[i]}
    item=dict(lane=l,run=k,version=v,score=z['official'],wins=sum(x>0 for x in xs),ties=xs.count(0),losses=sum(x<0 for x in xs),
              vs_r16_records=' '.join(f'{i}:+{x}' for i,x in diff.items()),memory_mib=round(int(z['memory_bytes'])/1048576,2),local_failures=L[v]['invalid'],submission=z['submission'])
    out.append(item)
    families.setdefault(l,[]).append(item)
write('family-members.csv',out)
roll=[]
for l,g in sorted(families.items()):
    b=max(g,key=lambda t:D(t['score']))
    scores=[D(m['score']) for m in g]
    envelope={i:max(P[m['version']][i] for m in g) for i in H}
    roll.append(dict(lane=l,submissions=len(g),best=b['version'],score=b['score'],median=statistics.median(scores),above910=sum(t>=910 for t in scores),family_envelope=sum(envelope.values()),adds_over_r16=sum(max(0,envelope[i]-H[i]) for i in H),min_mib=min(m['memory_mib'] for m in g),max_mib=max(m['memory_mib'] for m in g)))
    print(roll[-1])
write('families.csv',roll)
for v in dict.fromkeys(['V166',O[-1]['version']]):
    d={i:P[v][i]-P['V131'][i] for i in H}
    print(v,sorted(d.items(),key=lambda x:x[1])[:3], sorted(d.items(),key=lambda x:-x[1])[:3])

