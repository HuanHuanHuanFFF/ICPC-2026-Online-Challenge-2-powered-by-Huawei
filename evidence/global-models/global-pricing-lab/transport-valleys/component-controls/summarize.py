from pathlib import Path
import json,gzip,statistics as st
base=Path(__file__).resolve().parent;masks=('G','R','C','GR','GC','CR','GCR')
for g in ('early','late','F24'):
 x=[r for r in json.load(gzip.open(base/(g+'-results.json.gz')))['rows']if r['N']];print(g,'pairs',len(x))
 for m in masks:
  d=[r['mask'][m]['proof_log']for r in x];print(m,*(sum(v>t for v in d)for t in(0,.001,.01,.05)),*map(lambda z:round(z,7),(st.median(d),max(d))), 'width1%',st.median(r['mask'][m]['width'][2]for r in x))
 for cutoff in (0,.001,.01,.05):
  gfull=[r for r in x if r['mask']['GCR']['proof_log']>cutoff];dist={}
  for r in gfull:
   types=''.join(c for c in 'GRC'if r['mask'][c]['proof_log']>cutoff)or'-';dist[types]=dist.get(types,0)+1
  print('full',cutoff,len(gfull),'single contributors',dist)
