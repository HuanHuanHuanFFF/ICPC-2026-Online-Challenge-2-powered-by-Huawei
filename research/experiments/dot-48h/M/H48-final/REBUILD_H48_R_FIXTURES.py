"""Rebuild ONLY two pre-existing, self-generated R fixtures from their already preserved H42 source: dev3-cluster470 and dev3-mix500.
Usage (after H42-before exact-source extraction): python3 -B REBUILD_H48_R_FIXTURES.py --helpers H42_EXTRACTED [--output NEW_DIR] [--compare CLUSTER.IN MIX.IN]
Default checks original byte fingerprints without writing. This neither runs a solver nor downloads any data."""
from pathlib import Path
import argparse,hashlib,sys
FIX={'dev3-cluster470':'2c2b80cd1d4e89159b979748d17d9a4215e2dee4edf0a67f1e77323b4b010a93','dev3-mix500':'436b27b0323a506b5252631a7b810b1e34d32e6767540791e3cb62e248c659a1'}
HELPERS={'verify_T532_free400.py':'b2bf187670e31235a1add32f72a775131ccc7251827375bac743f2e67db2f683','verify_T537_sibling_components.py':'cbc6af20754ab53b1cb2e4a72b1b2d82cc723752bf6b2b673d467ba02454baca','verify_T541_true_scores.py':'9432521f69faa6f75cd40acf77b09b423cd45be15a1cf233d5e34562a8d78673'}
sha=lambda x:hashlib.sha256(x).hexdigest()
def serialize(g):
 orient,L,B,o,p,q,Q,S,R,W,dag,want=g;idx=list(map(int,orient));n=len(idx);label=[0]*n
 for i,v in enumerate(idx,1):label[v]=i
 def num(a):
  h,r=divmod(int(a),1000);return f'{h}.{r:03}'.rstrip('0').rstrip('.')
 def stream():
  yield f'{n} {L} {B}'
  for v in idx:yield f'{num(Q[v])} {o[v]} {p[v]} {q[v]}'
  for M in (S,R):
   for v in idx:yield ' '.join(num(x)for x in M[v,orient].tolist())
  yield str(len(dag))
  for a,b in sorted(dag):yield f'{label[a]} {label[b]}'
  for v in idx:yield f'{W[v,0]+1} {W[v,1]+1}'
 data=('\n'.join(stream())+'\n').encode('ascii');assert sha(data)==want;return data
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--helpers',required=True);p.add_argument('--output');p.add_argument('--compare',nargs=2);a=p.parse_args()
 root=Path(a.helpers).resolve();assert all(sha((root/k).read_bytes())==h for k,h in HELPERS.items());sys.path.insert(0,str(root))
 from verify_T537_sibling_components import mix_fixture
 from verify_T541_true_scores import other
 out={}
 for name,g in [('dev3-cluster470',other('cluster',470)),('dev3-mix500',mix_fixture())]:
  data=serialize(g);assert sha(data)==FIX[name];out[name]=data;print(name,len(data),sha(data))
 if a.compare:
  for (name,data),f in zip(out.items(),a.compare):
   assert Path(f).read_bytes()==data;print('exact original bytes independently supplied:',name)
 if a.output:
  dest=Path(a.output);dest.mkdir(exist_ok=False)
  for name,data in out.items():(dest/(name+'.in')).write_bytes(data)
  print('Wrote the two exact original fixtures to the new directory; no labels, targets, scores or solutions written.')
if __name__=='__main__':main()
