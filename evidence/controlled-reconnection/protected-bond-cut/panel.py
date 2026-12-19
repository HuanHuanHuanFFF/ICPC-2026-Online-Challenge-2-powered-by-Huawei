from pathlib import Path
from io import StringIO
import sys,time,csv,json,gzip,subprocess,hashlib,resource
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3]if len(sys.argv)>3 else 'native';O=H/'raw'/mode;O.mkdir(exist_ok=True,parents=True)
for c in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=c['id'];ip=I/(name+'.in');rp=V/'runs/native-gale-dev'/name/'b0-native.out' if mode=='native' else H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name/mode
 patch=O/(name+'.json');pref=O/(name+'.tmp')
 if patch.exists()or not rp.exists():continue
 assert hashlib.sha256(ip.read_bytes()).hexdigest()==c['sha256'];g=Instance.read(ip);base=g.judge(rp);assert base['legal']
 t=time.monotonic();u=resource.getrusage(resource.RUSAGE_CHILDREN);subprocess.run([E,ip,rp,pref],check=True);v=resource.getrusage(resource.RUSAGE_CHILDREN)
 ts=Path(str(pref)+'.tsv');ww=Path(str(pref)+'.words');rr=list(csv.DictReader(ts.open(),delimiter='\t'));results={(r['idx'],r['weight'],r['left'],r['right'],r['hint'],r['datepin']):r for r in rr};uniq={};wins=[]
 for line in ww.read_text().splitlines():
  keys=line.split(maxsplit=6);key=tuple(keys[:6]);jobs=keys[6];r=results[key]
  if jobs not in uniq:
   s=g.judge((jobs+'\n').encode());assert s['legal'];uniq[jobs]=s
  s=uniq[jobs];assert s['C']==int(r['C'])and s['G_milli']==int(r['G'])and s['R_milli']==int(r['R'])and abs(float(r['score'])-float(s['score']))<1e-10
  if float(s['score'])>float(base['score'])+1e-12:wins.append((float(s['score'])-float(base['score']),key,s['order_sha256']))
 alloc=(O/(name+'.witnesses.tsv.gz'));alloc.write_bytes(gzip.compress((''.join(s['order_sha256']+' '+j+'\n'for j,s in uniq.items())).encode(),mtime=0))
 (O/(name+'.tsv.gz')).write_bytes(gzip.compress(ts.read_bytes(),mtime=0))
 res=dict(graph=name,input=c['sha256'],parent_sha=base['order_sha256'],source_sha=hashlib.sha256((H/'bond.cpp').read_bytes()).hexdigest(),binary_sha=hashlib.sha256(E.read_bytes()).hexdigest(),rows=len(rr),geometric_cut_available=sum(int(r['available'])for r in rr),native_windows=sum(int(r['available'])and int(r['date_failures'])==0 for r in rr),affordable_real_scores=sum(float(r['score'])>=0 for r in rr),distinct_legal_scored_orders=len(uniq),wins=len(wins),best=max(wins,default=None),cpu=v.ru_utime+v.ru_stime-u.ru_utime-u.ru_stime,wall=time.monotonic()-t)
 patch.write_text(json.dumps(res,indent=1)+'\n');ts.unlink();ww.unlink();print(name,res['rows'],res['native_windows'],res['distinct_legal_scored_orders'],res['wins'],flush=True)
