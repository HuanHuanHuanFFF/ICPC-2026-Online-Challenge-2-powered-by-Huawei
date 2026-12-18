import sys,json,csv,hashlib,numpy as np
from pathlib import Path
D=Path(__file__).resolve().parents[1];M=json.loads((D/'raw/prefix_manifest.json').read_text());sys.path.insert(0,str(D.parent/'scripts'));from judge import Instance
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def arcs(w):return set(zip(w,w[1:]))
results=[];cand=[]
for e in M:
 i=e['id'];n=e['n'];f=D.parent/'inputs/h10-independent'/Path(e['graph']).name;ins=Instance(f);old=list(map(int,(D/f'prefix/{i}.root').read_bytes().split()));base=ins.judge(' '.join(map(str,old)));assert base['valid']
 a=np.fromfile(D/f'prefix/{i}.pre',dtype=[('t','<f8'),('a','<i4',n),('b','<i4',n)]);bank=set()
 for r in a:bank|=arcs(r['a'].tolist())|arcs(r['b'].tolist())
 for mode in '0123':
  path=D/f'out/fib-{i}-{mode}.words';zs=D/f'out/fib-{i}-{mode}.csv';seal=json.loads((D/f'raw/fib_{i}_{mode}.json').read_text());assert sha(zs)==seal['csv_sha']and sha(path)==seal['words_sha']
  words={}
  for line in path.read_bytes().splitlines():
   v=list(map(int,line.split()));words[v[0]]=v[1:]
  seen=set();gains=[];best=(0,None);winstates=set()
  for r in csv.DictReader(zs.open()):
   k=int(r['step']);valid=int(r['legal']);g=None;novel=None;sig=None
   if valid:
    q=words[k];w=' '.join(map(str,q));zz=ins.judge(w);assert zz['valid']or(_ for _ in()).throw(AssertionError(zz));g=zz['score']-base['score'];assert abs(g-float(r['delta']))<1e-8
    A=arcs(q);assert (int(r['u']),int(r['v']))in A;novel=len(A-bank);sig=hashlib.sha256(w.encode()).hexdigest();seen.add(sig);gains.append(g)
    if g>1e-10:winstates.add(sig)
    if g>best[0]:best=(g,k)
   cand.append(dict(id=i,arm=mode,step=k,u=r['u'],v=r['v'],seed_seen_exact=(int(r['u']),int(r['v']))in bank,known_sketch=r['known'],context=r['context'],legal=valid,delta=g,denovo_arcs=novel,hash=sig,status=r['status']))
  results.append(dict(id=i,family=e['family'],arm=mode,legal=len(words),unique=len(seen),wins=len(winstates),best_gain=best[0],best_idx=best[1],best_if_forced=max(gains,default=None),mean_if_forced=(sum(gains)/len(gains) if gains else None)))
for f,rows in [('raw/fiber_scores.csv',results),('raw/fiber_candidates.csv',cand)]:
 with (D/f).open('w')as f:w=csv.DictWriter(f,fieldnames=rows[0]);w.writeheader();w.writerows(rows)
