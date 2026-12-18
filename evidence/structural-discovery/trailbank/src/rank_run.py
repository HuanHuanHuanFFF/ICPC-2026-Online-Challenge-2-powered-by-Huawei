# Only frozen inputs, frozen chronological prefixes, and our predictor are read by this generator.
from pathlib import Path
import time,sys,subprocess,json,hashlib,os
D=Path(__file__).resolve().parents[1]
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
M=json.loads((D/'raw/prefix_manifest.json').read_text());bin=D/'bench/predict';assert bin.is_file()
ids={int(x)for x in sys.argv[1:]} if sys.argv[1:] and sys.argv[1]!='seal' else set(range(10))
if sys.argv[1:]==['seal']:
 o=[]
 for e in M:
  i=e['id'];vv=json.loads((D/f'raw/pred_{i}.json').read_text())
  for row in vv:assert sha(D/row['path'])==row['out_sha'] and e['prefix_sha']==row['prefix_sha']
  o.extend(vv)
 assert len(o)==20
 file=D/'raw/prediction_seal.json';file.write_text(json.dumps(o,indent=2)+'\n');print('sealed',len(o),sha(file));sys.exit()
for e in M:
 if e['id'] not in ids:continue
 out=[]
 i=e['id']; f=D.parent/'inputs/h10-independent'/Path(e['graph']).name;pre=D/f'prefix/{i}.pre'; assert sha(f)==e['graph_sha'] and sha(pre)==e['prefix_sha']
 for K in [500,12]:
  o=D/f'out/{i}-k{K}.csv';z=D/f'raw/{i}-k{K}.timing.json'
  with o.open('wb') as fp,z.open('wb') as zp:subprocess.run([str(bin),str(f),str(pre),'8',str(K)],stdout=fp,stderr=zp,check=True,timeout=30)
  out.append(dict(id=i,K=K,graph_sha=e['graph_sha'],prefix_sha=e['prefix_sha'],source_sha=sha(bin),out_sha=sha(o),path=str(o.relative_to(D))))
 (D/f'raw/pred_{i}.json').write_text(json.dumps(out,indent=2)+'\n');print('predicted',i,flush=True)
