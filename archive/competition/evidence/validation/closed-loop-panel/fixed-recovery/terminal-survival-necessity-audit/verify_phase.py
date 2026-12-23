#!/usr/bin/env python3
import base64,collections as C,hashlib,io,itertools as I,json,sys,tarfile,zlib
from decimal import Decimal as D,getcontext
from pathlib import Path
getcontext().prec=60
raw=(base64.b64decode(sys.stdin.buffer.read(230280),validate=True) if sys.argv[1]=='--stream' else Path(sys.argv[1]).read_bytes())
hash=lambda b:hashlib.sha256(b).hexdigest()
assert hash(raw)=='881a4a2b322d5bddcf5f668d544bb4d4bd3a79ac5daae15e23ff407f977643ea'
p='evidence/validation/closed-loop-panel/fixed-recovery/'
with tarfile.open(fileobj=io.BytesIO(raw),mode='r:gz') as a:
  old=a.extractfile(p+'old-truncated-exact.jsonl.gz').read()
  new=a.extractfile(p+'new-raw.jsonl').read()
z=zlib.decompressobj(31); old=z.decompress(old)
assert not z.eof and old.endswith(b'\n') and new.endswith(b'\n')
parse=lambda b:[json.loads(s) for s in b.splitlines()]
d={}
for r in parse(old)+parse(new):
  k=(r['case'],int(r['seed']),int(r['arm']))
  w=r['work']; c=r['contact']
  assert w['actual']==w['requested']==c['nativeWork']==15000000
  sc=r.get('score',r.get('check',{}).get('final'))
  assert sc['legal']
  v=D(sc['score']); h=sc['order_sha256']
  if k in d: assert d[k]==(v,h)
  d[k]=(v,h)
assert len(d)==432
def sg(v):return 'W' if v>0 else ('L' if v<0 else 'T')
obs=[]
for g,s,a in d:
  if a!=4: continue
  (x1,h1),(x4,h4),(x6,h6)=[d[g,s,a] for a in (1,4,6)]
  obs.append((g,str(s),x4-x1,x4-x6,x6-x1,h1==h6))
assert len(obs)==144
stats=C.Counter(sg(a)+sg(b) for _,_,a,b,_,_ in obs)
phase=C.Counter(sg(q) for _,_,_,_,q,_ in obs)
worst=max(obs,key=lambda r:abs(r[4]))
out={'n':len(obs),'sign_table_4m1_first_4m6_second':{a+b:stats[a+b] for a,b in I.product('WTL',repeat=2)},
  'phase_control_6m1_WTL':[phase[s] for s in 'WTL'],'phase_exact_same_output':sum(x[5] for x in obs),
  'phase_mean':sum(x[4] for x in obs)/len(obs),
  'phase_changed_4_win_status':sum((x[2]>0)!=(x[3]>0) for x in obs),
  'largest_relative_phase_delta':list(worst),
  'highest_win_then_loss':max((x for x in obs if x[2]>0>x[3]),key=lambda x:x[2]),
  'highest_loss_then_win':max((x for x in obs if x[2]<0<x[3]),key=lambda x:x[3])}
print(json.dumps(out,default=str,indent=2))
