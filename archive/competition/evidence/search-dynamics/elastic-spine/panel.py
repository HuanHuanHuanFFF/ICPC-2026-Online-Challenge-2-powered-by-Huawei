from pathlib import Path
import subprocess,tempfile,csv,sys,gzip,json,resource,hashlib
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sh=lambda p:hashlib.sha256(p.read_bytes()).hexdigest();E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3];out=H/'raw'/mode;out.mkdir(exist_ok=True,parents=True)
for d in json.loads((V/'dev-manifest.json').read_text())['cases']:
 name=d['id'];ip=I/(name+'.in');pp=V/'runs/native-gale-dev'/name/'b0-native.out' if mode=='native'else H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name/mode
 jf=out/(name+'.json')
 if jf.exists()or not pp.exists():continue
 assert sh(ip)==d['sha256'];g=Instance.read(ip);base=g.judge(pp,True);a=list(map(int,pp.read_bytes().split()));assert base['legal']
 with tempfile.TemporaryDirectory()as tmp:
  p=Path(tmp)/'o';u=resource.getrusage(resource.RUSAGE_CHILDREN);subprocess.run([E,ip,pp,p],check=True);v=resource.getrusage(resource.RUSAGE_CHILDREN);rows=list(csv.DictReader(p.with_suffix('.tsv').open(),delimiter='\t'));rr={(r['qid'],r['price_num']):r for r in rows}
  for text in p.with_suffix('.words').read_text().splitlines():
   q,lp,z=text.split(maxsplit=2);r=rr[q,lp];j=g.judge((z+'\n').encode(),True);wv=list(map(int,z.split()));mob={int(r['x']),int(r['y'])}-{0};old=[x for x in a if x not in mob];ix={x:i for i,x in enumerate(old)};assert all(abs(i-ix[x])<=int(r['w'])for i,x in enumerate(vv for vv in wv if vv not in mob))
   assert j['legal']==(int(r['C'])<=int(r['B'])) and j.get('C',int(r['C']))==int(r['C'])
   # Always verify W,DAG, C,G,R directly, including unaffordable winners.
   seq=[x-1 for x in wv];pos={t:i+1 for i,t in enumerate(seq)};assert all(pos[x]<pos[y]for x,y in g.D)and all(l<=pos[x]<=h for x,(l,h)in enumerate(g.W));t=g.L;C=S=R=0;prev=-1
   for x in seq:
    _,o,pw,k=g.jobs[x];C+=t*pw+o*k;t+=o
    if prev>=0:S+=g.S[prev*g.n+x];R+=g.R[prev*g.n+x]
    prev=x
   assert (C,S,R)==tuple(int(r[x])for x in ['C','G','R'])and abs(float(j['score'])-float(r['score']))<1e-10
  for ext in ['.tsv','.words']:(out/(name+ext+'.gz')).write_bytes(gzip.compress(p.with_suffix(ext).read_bytes(),mtime=0))
  best=max(float(r['score'])for r in rows);jf.write_text(json.dumps(dict(graph=name,parent=base['order_sha256'],source=sh(H/'elastic.cpp'),bin=sh(E),graph_sha=d['sha256'],rows=len(rows),domains=len({r['qid']for r in rows}),true_winning_rows=sum(float(r['score'])>float(base['score'])+1e-12 for r in rows),gain=best-float(base['score']),cpu=v.ru_utime+v.ru_stime-u.ru_utime-u.ru_stime),indent=1)+'\n');print(name,mode,best-float(base['score']),flush=True)
