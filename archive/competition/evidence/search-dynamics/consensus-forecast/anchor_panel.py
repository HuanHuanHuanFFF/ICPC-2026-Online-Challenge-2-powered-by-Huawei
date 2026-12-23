import sys,subprocess,io,gzip,csv,json,hashlib
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
B=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3] if len(sys.argv)>3 else 'native';T=V/'runs/native-gale-dev';O=H/'raw-anchor';O.mkdir(exist_ok=True);raw=[];total=0;cases=0;sources={}
with gzip.open(O/f'{mode}-witnesses.tsv.gz','wt') as out:
 for g in json.loads((V/'dev-manifest.json').read_text())['cases']:
  name=g['id'];ip=I/(name+'.in');assert hashlib.sha256(ip.read_bytes()).hexdigest()==g['sha256']
  if mode=='native':f=T/name/'b0-native.out'
  else:
   rootdir=H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name
   f=rootdir/mode
   if not f.exists():continue
  G=Instance.read(ip);base=G.judge(f);assert base['legal'];sources[name]=base['order_sha256'];prefix=O/(name+'-'+mode);cases+=1
  subprocess.run([B,ip,f,prefix],check=True);tsv=Path(str(prefix)+'.tsv');win=Path(str(prefix)+'.words');rr={}
  for x in csv.DictReader(tsv.open(),delimiter='\t'):
   assert abs(float(x['root'])-float(base['score']))<1e-9;rr[(x['rank'],x['arm'],x['fee'])]=x;raw.append(dict(graph=name,**x))
  for line in win.read_text().splitlines():
   idx,arm,fee,*jobs=line.split();s=G.judge((' '.join(jobs)+'\n').encode());x=rr[idx,arm,fee];assert s['legal']and s['C']==int(x['C']) and s['G_milli']==int(x['G']) and s['R_milli']==int(x['R']) and abs(float(s['score'])-float(x['true_score']))<1e-10 and jobs.index(x['v'])==jobs.index(x['u'])+1;total+=1;out.write(name+' '+line+'\n')
  tsv.unlink();win.unlink()
if raw:
 with gzip.open(O/f'{mode}-rows.tsv.gz','wt')as f:
  w=csv.DictWriter(f,delimiter='\t',fieldnames=list(raw[0]));w.writeheader();w.writerows(raw)
(O/f'{mode}-receipt.json').write_text(json.dumps(dict(checked_true_outputs=total,queries=len(raw),graphs=cases,root_shas=sources,source_sha=hashlib.sha256((H/'anchor.cpp').read_bytes()).hexdigest()),indent=1)+'\n')
