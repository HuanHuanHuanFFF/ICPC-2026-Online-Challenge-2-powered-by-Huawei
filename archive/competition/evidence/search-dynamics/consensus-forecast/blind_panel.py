import sys,subprocess,csv,json,hashlib,gzip,collections,io
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';T=V/'runs/native-gale-dev';sys.path.insert(0,str(V));from checker import Instance
B=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);O=(H/'raw-blind');O.mkdir(exist_ok=True);raw=[];words=0;codehash=hashlib.sha256((H/'blind_target.cpp').read_bytes()).hexdigest()
for g in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=g['id'];p=I/(name+'.in');assert hashlib.sha256(p.read_bytes()).hexdigest()==g['sha256'];q=Instance.read(p)
 for x,y in [('seedA','seedB'),('native','seedA'),('native','seedB')]:
  a=T/name/f'b0-{x}.out';b=T/name/f'b0-{y}.out';pref=O/f'{name}_{x}-{y}';tsv=Path(str(pref)+'.tsv');win=Path(str(pref)+'.words')
  subprocess.run([B,p,a,b,pref],check=True)
  for r in csv.DictReader(tsv.open(),delimiter='\t'):raw.append(dict(graph=name,p1=x,p2=y,**r))
  cont=win.read_text()
  for l in cont.splitlines():
   idx,arm,u,v,score,*jobs=l.split();z=q.judge((' '.join(jobs)+'\n').encode());assert z['legal'] and abs(float(z['score'])-float(score))<1e-10 and jobs.index(v)==jobs.index(u)+1;words+=1
  # Generated transient outputs only; archive losslessly in one compressed file with location info.
  with gzip.open(O/'all-witnesses.tsv.gz','at') as f:
   for line in cont.splitlines():f.write(f'{name}\t{x}\t{y}\t{line}\n')
  win.unlink();tsv.unlink()
with gzip.open(O/'all-queries.tsv.gz','wt') as f:
 w=csv.DictWriter(f,delimiter='\t',fieldnames=list(raw[0]));w.writeheader();w.writerows(raw)
(O/'verification.json').write_text(json.dumps({'verified_affordable_arm_winners':words,'checked_rows':len(raw),'source_sha':codehash,'parents_use':'Only named two roots and raw native instance; third is never passed','input_sha_manifest':'../../validation/paired-continuations/dev-manifest.json'},indent=1)+'\n')
