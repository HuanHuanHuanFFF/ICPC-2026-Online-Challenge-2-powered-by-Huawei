import re,json
from pathlib import Path
p=Path('batches/TieredFence-Compare')
rows=[json.loads(v)for v in(p/'runs.jsonl').read_text().splitlines()]
out={}
for name in ('bin/fencedincubator-control','bin/tieredfence-plain','bin/tieredfence-live'):
    reports=[x['arms'][name]for x in rows];_=[]
    for a in reports:
       assert a['valid']
       st=a['trace']
       f=re.search(r'set (\d+) cleared (\d+) heldExactly (\d+)',st)
       g=re.search(r'anchorOnly (\d+) anchorAtRelease (\d+)',st)
       h=re.search(r'anchorStill (\d+) equalNew (\d+) equalParked (\d+)',st)
       i=re.search(r'beganLower (\d+) finish (\d+) passed (\d+)',st)
       _.append(dict(fence=list(map(int,f.groups())) if f else [0,0,0],
          tier=list(map(int,g.groups())) if g else [0,0],final=list(map(int,h.groups())) if h else [0,0,0],
          search=list(map(int,i.groups())) if i else [0,0,0]))
    out[name]=dict(n=len(_),same_ideal_at_release=sum(b['fence'][2]for b in _),
           tiered=sum(b['tier'][0]for b in _),anchor_at_release=sum(b['tier'][1]for b in _),
           anchor_end=sum(b['final'][0]for b in _),same_ideal_end=sum(b['final'][1]for b in _),
           same_parked_end=sum(b['final'][2]for b in _),wins_isolated_end=sum(b['search'][2]for b in _))
(p/'shape-summary.json').write_text(json.dumps(out,indent=2)+'\n')
print(out)
