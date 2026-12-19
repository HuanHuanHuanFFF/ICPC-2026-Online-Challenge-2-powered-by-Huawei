from pathlib import Path
import tempfile,subprocess,sys,json,gzip,csv,resource,time,hashlib
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest();E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3]
out=H/'raw'/mode;out.mkdir(exist_ok=True,parents=True)
for x in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=x['id'];ip=I/(name+'.in');pp=V/'runs/native-gale-dev'/name/'b0-native.out'if mode=='native'else H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name/mode
 res=out/(name+'.json')
 if not pp.exists()or res.exists():continue
 assert sha(ip)==x['sha256'];G=Instance.read(ip);base=G.judge(pp);assert base['legal']
 with tempfile.TemporaryDirectory()as td:
  pref=Path(td)/'row';u=resource.getrusage(resource.RUSAGE_CHILDREN);subprocess.run([E,ip,pp,pref],check=True);v=resource.getrusage(resource.RUSAGE_CHILDREN);rows=list(csv.DictReader(pref.with_suffix('.tsv').open(),delimiter='\t'));d={tuple(z[key]for key in ('absent','u','v','h','suffix')):z for z in rows};n=0
  for s in pref.with_suffix('.words').read_text().splitlines():
   ab,u0,v0,h0,sf,word=s.split(maxsplit=5);rr=d[ab,u0,v0,h0,sf];w=G.judge((word+'\n').encode());n+=1;assert w['legal']and w['C']==int(rr['C'])and w['G_milli']==int(rr['G'])and w['R_milli']==int(rr['R'])and abs(float(rr['score'])-float(w['score']))<1e-10;ll=word.split();assert ll[int(h0):int(h0)+2]==[u0,v0]
  for suf in ['.tsv','.words']:(out/(name+suf+'.gz')).write_bytes(gzip.compress(pref.with_suffix(suf).read_bytes(),mtime=0))
  best=max((float(r['score'])for r in rows),default=-1);res.write_text(json.dumps(dict(graph=name,parent=base['order_sha256'],input=x['sha256'],source=sha(H/'shores.cpp'),binary=sha(E),rows=len(rows),literal_good_winners=n,gain=best-float(base['score']),cpu=v.ru_stime+v.ru_utime-u.ru_stime-u.ru_utime),indent=1)+'\n');print(name,mode,n,best-float(base['score']),flush=True)
