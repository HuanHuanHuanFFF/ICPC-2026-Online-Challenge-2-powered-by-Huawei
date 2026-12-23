# Post-freeze evaluator. Cannot regenerate or edit proposals; writes evaluation only.
from pathlib import Path
import json,csv,numpy as np,hashlib,collections
D=Path(__file__).resolve().parents[1];A=D.parent/'artifact';E=D/'raw/prediction_seal.json'
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def edges(s):return set(zip(s,s[1:]))
def read(p):return list(map(int,p.read_text().split()))
frozen=json.loads(E.read_text());M={e['id']:e for e in json.loads((D/'raw/prefix_manifest.json').read_text())};summary=[]
for seal in frozen:
 i=seal['id'];m=M[i];K=seal['K'];n=m['n'];pf=D/seal['path'];assert sha(pf)==seal['out_sha']
 root=edges(read(D/f'prefix/{i}.root'));pre=np.fromfile(D/f'prefix/{i}.pre',dtype=[('t','<f8'),('a','<i4',n),('b','<i4',n)]);old=set();low=set()
 for e in pre:old|=edges(e['a'].tolist());low|=edges(e['b'].tolist())
 rows=collections.defaultdict(dict)
 with pf.open() as f:
  for z in csv.DictReader(f):
   w=(int(z['x']),int(z['y']));k=int(z['rank'])
   assert w not in rows[z['method']]
   rows[z['method']][w]=k
 targets={'same':A/f'lossdata/{i}.out','other_rng':A/f'res/{i:02d}-1.out'}
 for label,path in targets.items():
  Y=edges(read(path))-root;cat=[Y,Y&old,Y&(low-old),Y-(old|low)]
  for h in (1,2,4,8):
   quota=None
   for method,book in rows.items():
    pool={w for w,k in book.items() if k<=h};q=collections.Counter(x for x,y in pool)
    if quota is None:quota=q
    assert quota==q,(i,h,method) # exact same per-tail candidate count, not merely same totals
    p=dict(id=i,family=m['family'],K=K,label=label,method=method,cap=h,pool=len(pool),pool_seen=len(pool&(low|old)),Y=len(Y),Y_old=len(cat[1]),Y_lowonly=len(cat[2]),Y_new=len(cat[3]))
    for name,c in zip(['hit','hit_old','hit_lowonly','hit_new'],cat):p[name]=len(pool&c)
    summary.append(p)
fn=D/'raw/rank_scores.csv'
with fn.open('w') as f:w=csv.DictWriter(f,fieldnames=summary[0].keys());w.writeheader();w.writerows(summary)
for label in ('same','other_rng'):
 for k in (500,12):
  groups=collections.defaultdict(collections.Counter)
  for s in summary:
   if s['K']==k and s['label']==label and s['cap']==4:
    for name in ['Y','pool','Y_old','Y_lowonly','Y_new','hit','hit_old','hit_lowonly','hit_new','pool_seen']:groups[s['method']][name]+=s[name]
  print(label,k,dict(groups))
