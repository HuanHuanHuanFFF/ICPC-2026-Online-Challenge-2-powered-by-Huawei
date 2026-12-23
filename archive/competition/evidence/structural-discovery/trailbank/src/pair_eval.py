import hashlib,json,csv,collections
from pathlib import Path
D=Path(__file__).resolve().parents[1];A=D.parent/'artifact';seal=json.loads((D/'raw/pair_seal.json').read_text())
def arcs(f):w=list(map(int,f.read_bytes().split()));return set(zip(w,w[1:]))
out=[]
for z in seal:
 i=z['id'];p=D/z['path'];assert hashlib.sha256(p.read_bytes()).hexdigest()==z['sha']
 with p.open()as f:raw=list(csv.DictReader(f))
 windows=collections.defaultdict(dict)
 for a in raw:
  e=(int(a['a']),int(a['b']));k=int(a['method']);windows[(e,k)][int(a['rank'])]=(int(a['u']),int(a['v']))
 root=arcs(D/f'prefix/{i}.root')
 for label,p in [('same',A/f'lossdata/{i}.out'),('other_rng',A/f'res/{i:02d}-1.out')]:
  Y=arcs(p)-root
  for m in range(4):
   cnt=collections.Counter()
   for (e,model),vs in windows.items():
    if m!=model:continue
    z=min(len(windows.get((e,k),{})) for k in range(4));ps=[vs[j]for j in range(1,z+1)]
    cnt['n_anchors']+=1;cnt['n_pairs']+=z;cnt['anchor_hits']+=e in Y;cnt['given_anchor_pairs']+=z*(e in Y)
    cnt['partner_hits']+=sum(q in Y for q in ps);cnt['double_hits']+=sum(q in Y for q in ps)*(e in Y)
    cnt['successful_seeds']+=any(q in Y for q in ps)and e in Y
   out.append(dict(id=i,label=label,method=m,**cnt))
with (D/'raw/pair_scores.csv').open('w')as f:w=csv.DictWriter(f,fieldnames=out[0]);w.writeheader();w.writerows(out)
