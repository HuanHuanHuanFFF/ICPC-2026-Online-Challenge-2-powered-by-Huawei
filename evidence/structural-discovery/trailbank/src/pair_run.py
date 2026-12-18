import sys,subprocess,json,hashlib
from pathlib import Path
D=Path(__file__).resolve().parents[1];M=json.loads((D/'raw/prefix_manifest.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
if len(sys.argv)==2 and sys.argv[1]=='seal':
 z=[json.loads((D/f'raw/pair_{i}.json').read_text())for i in range(10)]
 for row,m in zip(z,M):assert sha(D/row['path'])==row['sha'] and row['prefix']==m['prefix_sha']
 (D/'raw/pair_seal.json').write_text(json.dumps(z,indent=2)+'\n');print('sealed',sha(D/'raw/pair_seal.json'));sys.exit()
ids=set(map(int,sys.argv[1:])) if len(sys.argv)>1 else set(range(10))
for e in M:
 i=e['id']
 if i not in ids:continue
 b=D/'bench/pairpredict';out=D/f'out/pair_{i}.csv';f=D.parent/'inputs/h10-independent'/Path(e['graph']).name;pre=D/f'prefix/{i}.pre';assert sha(f)==e['graph_sha'] and sha(pre)==e['prefix_sha']
 with out.open('wb')as fo:subprocess.run([str(b),str(f),str(pre)],stdout=fo,check=True,timeout=30)
 z=dict(id=i,path=str(out.relative_to(D)),sha=sha(out),prefix=sha(pre),graph=sha(f),bin=sha(b));(D/f'raw/pair_{i}.json').write_text(json.dumps(z)+'\n')
