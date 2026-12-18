import json,gzip,statistics as s
from pathlib import Path
here=Path(__file__).resolve().parent
for phase in ('F24','early','late'):
 p=here/(phase+'-results.json.gz')
 if not p.exists():continue
 rs=[r for r in json.load(gzip.open(p))['rows']if r['N']];print(phase,'n',len(rs),'known',*map(s.median,zip(*(r['known_counts']for r in rs))))
 for ih,h in enumerate(rs[0]['thresholds']):
  vv=[r for r in rs if r['layers']['6']['lo'][ih][0]!=None];es=[r for r in rs if r['layers']['6']['up'][ih][0]!=None];print('threshold',h,'certified vs low on every observed route',len(vv),len(es))
  if not vv:continue
  for k in ([0,1,2,3,4,5,6,7,8,9,10,11]if ih in(0,3)else[2,6,7,11]):
   ret=lambda r,z:r['layers']['6'][z][ih][k]/(1 if k<8 else r['unit_denominator_D'])
   L=[ret(r,'lo')for r in vv];U=[ret(r,'up')for r in vv];print('  ',rs[0]['metrics'][k],tuple(round(x,5)for x in[min(L),s.median(L),s.median(U),max(L)]))
