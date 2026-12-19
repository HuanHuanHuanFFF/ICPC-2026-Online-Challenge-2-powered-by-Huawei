"""Private recovery check, no network, no sealed split. Run from repository root after unpacking kit."""
from pathlib import Path
import hashlib,json,gzip,sys,tempfile,subprocess,collections
R=Path.cwd();P=R/'evidence/validation/paired-continuations';sys.path.insert(0,str(P));from checker import Instance
def main():
 routes=collections.defaultdict(list);fixed=R/'solvers/search-dynamics/living-quay/fixed-60m';bench=R/'evidence/validation/closed-loop-panel';print('recovery reads only public development split files inside this bundle')
 for f in sorted(fixed.glob('*.json.gz')):
  d=json.loads(gzip.decompress(f.read_bytes()));routes[d['case']].extend((v['word'].encode(),v['judged'])for v in d['words'].values());es=[u for u in d['events']if u[0]=='finish'];assert len(es)==4 and es[0][2:5]==es[1][2:5]and es[0][-1]==es[1][-1]and d['meta'][0][-1]==d['meta'][1][-1]
 n=0;cts=collections.Counter()
 with tempfile.TemporaryDirectory()as td:
  t=Path(td)
  for d in json.loads((P/'dev-manifest.json').read_text())['cases']:
   c=d['id'];p=t/(c+'.in');q=subprocess.run([sys.executable,P/'generator.py','one','--family',d['family'],'--n',str(d['n']),'--seed',d['seed'],'--out',p],capture_output=True);assert not q.returncode and hashlib.sha256(p.read_bytes()).hexdigest()==d['sha256'];g=Instance.read(p);cts['regenerated_inputs']+=1
   for rec,j in routes[c]:
    r=g.judge(rec,False);assert r==j;cts['fixed_stored_words']+=1
   for base in ['living-main','living-second-physical']:
    folder=bench/base
    for out in folder.glob(c+'.*.out'):r=g.judge(out,True);assert r['legal'];cts[base+'_formal_fullwords']+=1
 for x in ['solvers/search-dynamics/living-quay/LivingQuay.cpp','evidence/controlled-reconnection/separator-splice/offer-bridge-engine/OfferBridgeGale.cpp','solvers/search-dynamics/shoulder-credit/RibbonWake.cpp']:
  print(hashlib.sha256((R/x).read_bytes()).hexdigest(),x)
 print(json.dumps(cts,sort_keys=True))
if __name__=='__main__':main()
