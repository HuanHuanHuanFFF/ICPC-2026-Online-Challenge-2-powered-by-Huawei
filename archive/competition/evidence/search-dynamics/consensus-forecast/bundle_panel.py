import sys,subprocess,hashlib,json,csv,gzip,resource,time
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3]if len(sys.argv)>3 else 'native';O=H/'raw-bundle'/mode;O.mkdir(exist_ok=True,parents=True)
for c in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=c['id'];ip=I/(name+'.in');rp=V/'runs/native-gale-dev'/name/'b0-native.out' if mode=='native' else H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name/mode
 patch=O/(name+'.json');pref=O/(name+'.tmp')
 if patch.exists()or not rp.exists():continue
 assert hashlib.sha256(ip.read_bytes()).hexdigest()==c['sha256'];g=Instance.read(ip);base=g.judge(rp);assert base['legal']
 t=time.monotonic();u=resource.getrusage(resource.RUSAGE_CHILDREN);subprocess.run([E,ip,rp,pref],check=True);v=resource.getrusage(resource.RUSAGE_CHILDREN)
 ts=Path(str(pref)+'.tsv');ww=Path(str(pref)+'.words');rr=list(csv.DictReader(ts.open(),delimiter='\t'));results={(r['arm'],r['rank'],r['order']):r for r in rr};win=[]
 for line in ww.read_text().splitlines():
  k,j,rev,*jobs=line.split();z=g.judge((' '.join(jobs)+'\n').encode());r=results[k,j,rev];assert z['legal']and abs(float(z['score'])-float(r['score']))<1e-10 and jobs.index(r['x'])>=jobs.index(r['v'])+1 and jobs.index(r['v'])==jobs.index(r['u'])+1 and jobs.index(r['y'])==jobs.index(r['x'])+1
  if float(z['score'])>float(base['score'])+1e-12:win.append((float(z['score'])-float(base['score']),k,j,rev,z['order_sha256']))
 for f in (ts,ww):Path(str(f).replace('.tmp.','.')+'.gz').write_bytes(gzip.compress(f.read_bytes(),mtime=0));f.unlink()
 res=dict(graph=name,input=c['sha256'],parent=base['order_sha256'],file_sha256=hashlib.sha256((H/'bundle-tail.cpp').read_bytes()).hexdigest(),bin_sha256=hashlib.sha256(E.read_bytes()).hexdigest(),rows=len(rr),small=sum(int(r['min_collateral'])<=2 for r in rr),geometric=sum(int(r['geom']) for r in rr),affordable=sum(int(r['aff']) for r in rr),unc_positive=sum(r['joint_tangent']!='NA' and int(r['joint_tangent'])>0 for r in rr),scored_true_winners=len(win),best=max(win,default=None),cpu=v.ru_utime+v.ru_stime-u.ru_utime-u.ru_stime,wall=time.monotonic()-t)
 patch.write_text(json.dumps(res,indent=1)+'\n');print(name,res['rows'],res['unc_positive'],res['scored_true_winners'],res['best'],round(res['cpu'],3),flush=True)
