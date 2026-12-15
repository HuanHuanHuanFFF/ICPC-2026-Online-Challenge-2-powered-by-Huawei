"""Only measured native children with an identified parent. Repeated seeded evaluations use E3."""
from decimal import Decimal
from collections import Counter
from coverage16 import HERE,read
from archive import write
rows=read(HERE/'lineage.csv')
known={x['version']:x for x in rows if x['version'] and x['official'] and x['lane']!='E2'}
pairs=[]
for child in rows:
    if not child['version'] or not child['official'] or not child['parent']:continue
    parent=known[child['parent']]
    assert child['parent_sha']==parent['sha256']
    changes={k:Decimal(child[k])-Decimal(parent[k]) for k in ('dev','official')}
    pairs.append(dict(lane=child['lane'][0],parent=child['parent'],child=child['version'],
                     base_run=parent['lane'],child_run=child['lane'],dev_change=changes['dev'],
                     official_change=changes['official'],direction=''.join('+' if v>0 else '-' if v<0 else '=' for v in changes.values())))
write('native_pairs.csv',pairs)
print('transition counts',Counter(('E' if x['lane']=='E' else 'BCF',x['direction'])for x in pairs))
