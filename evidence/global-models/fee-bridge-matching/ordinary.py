"""Profile archived physical Gale developer endpoints; never reads holdout."""
from pathlib import Path
import argparse,json,hashlib,subprocess as sp,sys
here=Path(__file__).resolve().parent
archive=here.parents[1]/'validation/paired-continuations'
sys.path.insert(0,str(archive))
from checker import Instance
ap=argparse.ArgumentParser();ap.add_argument('binary');ap.add_argument('dev_inputs');ap.add_argument('out');ap.add_argument('--arm',choices=['native','repeat','seedA','seedB'],default='native');ap.add_argument('--case',default='*');ap.add_argument('--word',type=int,default=1);ap.add_argument('--phase',type=int,default=0);args=ap.parse_args()
def h(b):return hashlib.sha256(b).hexdigest()
dest=Path(args.out);dest.mkdir(parents=True,exist_ok=True)
parents=archive/'runs/native-gale-dev'
records={(r['arm'],r['case']):r for r in [json.loads(l) for l in (parents/'records.jsonl').read_text().splitlines()]}
inputs={r['id']:r for r in json.loads((archive/'dev-manifest.json').read_text())['cases']}
for file in sorted(Path(args.dev_inputs).glob(args.case+'.in')):
 name=file.stem;root=parents/name/('b0-'+args.arm+'.out');official=records[(args.arm,name)];ins=h(file.read_bytes());outs=h(root.read_bytes());assert ins==inputs[name]['sha256'] and outs==official['output_sha256'];r=json.loads(sp.check_output([args.binary,file,root,'all','64',str(args.word),str(args.phase)]))
 instance=Instance.read(file);old=root.read_bytes();nums=list(map(int,old.split()));ind=instance.judge(old,True);assert ind['legal'] and int(ind['C'])==r['C']
 checked={}
 for arm,row in r['modes'].items():
  if 'moves' not in row:continue
  p=nums[:]
  for a,b,w in row['physical_blocks']:
   for k in range(w):p[a+k],p[b+k]=p[b+k],p[a+k]
  new=instance.judge((' '.join(map(str,p))+'\n').encode(),True)
  assert new['legal'] and new['C']-ind['C']==row['delta_C'] and new['R_milli']-ind['R_milli']==row['delta_R'] and new['G_milli']-ind['G_milli']==row['delta_G']
  assert abs(float(new['score'])-float(ind['score'])-row['gain'])<1e-10
  checked[arm]={'score':new['score'],'order_sha256':new['order_sha256']}
 r.update(case=name,source='archived GaleBarge dev full endpoint; posthoc extra-work diagnostic only',root_arm=args.arm,input_sha256=ins,root_sha256=outs,independent=checked)
 (dest/(name+'.json')).write_text(json.dumps(r,indent=2,sort_keys=True)+'\n');print(name,r['pool'],r['modes']['all']['gain'],r['modes']['long']['gain'],r['modes']['seedopen1']['gain'],r['modes']['budget_unlocked']['gain'],flush=True)
