import csv,gzip,itertools,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';L=V/'runs/native-gale-dev';B=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);R=H/'raw'
qs=list(csv.DictReader(gzip.open(R/'star-mask.tsv.gz','rt'),delimiter='\t'))
qs=[r for r in qs if r['novel']=='1' and int(r['min_released'])>int(r['k'])]
fields=['graph','p1','p2','test','k','start','word','native_impossible','obstructions','min_matching','nearest_clock','tested_clocks','canonical_cover']
with gzip.open(R/'cover-clock.tsv.gz','wt') as f:
 out=csv.DictWriter(f,fieldnames=fields,delimiter='\t');out.writeheader()
 for key,group in itertools.groupby(qs,lambda r:(r['graph'],r['p1'],r['p2'],r['test'])):
  graph,p1,p2,test=key;group=list(group)
  x=subprocess.run([str(B),I/(graph+'.in'),L/graph/('b0-'+p1+'.out'),L/graph/('b0-'+p2+'.out')],input='\n'.join(f"{r['start']} {r['k']} {r['word'].replace(',',' ')}" for r in group),text=True,capture_output=True,check=True)
  for r,s in zip(group,x.stdout.splitlines(),strict=True):
   im,no,nu,near,ct,*c=map(int,s.split());assert not im and len(c)==nu and near!=int(r['start'])
   rr={k:r[k] for k in fields[:7]};out.writerow(dict(rr,native_impossible=im,obstructions=no,min_matching=nu,nearest_clock=near,tested_clocks=ct,canonical_cover=','.join(map(str,c))))
