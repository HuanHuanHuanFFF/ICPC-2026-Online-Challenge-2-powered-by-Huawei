from pathlib import Path
import argparse,json,sys,hashlib,subprocess as sp,gzip
from bands_audit import patch
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(arch))
from checker import Instance
ap=argparse.ArgumentParser();ap.add_argument('binary');ap.add_argument('inputs');ap.add_argument('output');ap.add_argument('--width',type=int,default=4);ap.add_argument('--lambda-n',type=int,default=1);ap.add_argument('--lambda-d',type=int,default=1);ap.add_argument('--arm',default='native',choices=['native','repeat','seedA','seedB']);a=ap.parse_args()
parents=arch/'runs/native-gale-dev';rs={(x['case'],x['arm']):x for x in (json.loads(l) for l in (parents/'records.jsonl').read_text().splitlines())};manifest={x['id']:x for x in json.loads((arch/'dev-manifest.json').read_text())['cases']}
rows=[]
for src in sorted(Path(a.inputs).glob('dev-*.in')):
 name=src.stem;par=parents/name/('b0-'+a.arm+'.out');m=rs[name,a.arm];ih=hashlib.sha256(src.read_bytes()).hexdigest();oh=hashlib.sha256(par.read_bytes()).hexdigest();assert ih==manifest[name]['sha256'] and oh==m['output_sha256']
 r=json.loads(sp.check_output([a.binary,src,par,str(a.width),str(a.lambda_n),str(a.lambda_d)]));instance=Instance.read(src);orig=instance.judge(par,True);assert orig['legal'] and int(orig['C'])==r['C'];p=list(map(int,par.read_bytes().split()))
 for kind,ops in [('single',[r['single_move']] if r.get('single_move') else []),('paired',r.get('moves',[]))]:
  if not ops:continue
  nextp=patch(p,ops);z=instance.judge((' '.join(map(str,nextp))+'\n').encode(),True)
  assert z['legal'] and abs(float(z['score'])-float(orig['score'])-r['single_gain' if kind=='single' else 'gain'])<1e-10
  r[kind+'_verified']={'sha256':z['order_sha256'],'score':z['score']}
 for k in ['lower_violated_ratio','upper_violated_ratio']:
  at=r[k]
  if at is None:continue
  z=instance.judge((' '.join(map(str,patch(p,at['moves'])))+'\n').encode(),True)
  assert z['legal'];c=z['C']-orig['C'];g=z['G_milli']-orig['G_milli'];rr=z['R_milli']-orig['R_milli'];h=500000*g-r['X']*rr
  assert (abs(c),h if c>0 else -h)==(at['abs_dC'],at['h'])
  at.update(original_score=z['score'],true_original_gain=float(z['score'])-float(orig['score']),verified_sha256=z['order_sha256'],dC=c,dG_milli=g,dR_milli=rr)
 r.update(case=name,arm=a.arm,input_sha256=ih,root_sha256=oh);rows.append(r)
 data=''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n' for x in rows).encode();dst=Path(a.output);tmp=dst.with_name(dst.name+'.temp');tmp.write_bytes(gzip.compress(data,compresslevel=9,mtime=0));tmp.replace(dst)
 print(name,r['pool'],r['disjoint_evaluated'],r['positive_tangent'],r['single_gain'],r['gain'],flush=True)
