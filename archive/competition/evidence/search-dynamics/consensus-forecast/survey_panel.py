import sys,subprocess,hashlib,time,csv,json,gzip,resource
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
E=Path(sys.argv[1]).resolve();I=Path(sys.argv[2]);mode=sys.argv[3]if len(sys.argv)>3 else 'native';O=H/'raw-survey'/mode;O.mkdir(exist_ok=True,parents=True)
M=json.loads((V/'dev-manifest.json').read_text())['cases']
for g in M:
 name=g['id'];patch=O/(name+'.json')
 if patch.exists():continue
 inp=I/(name+'.in');assert hashlib.sha256(inp.read_bytes()).hexdigest()==g['sha256']
 pr=(V/'runs/native-gale-dev'/name/'b0-native.out') if mode=='native' else H.parents[1]/'global-models/diverse-parent-corridors/early-roots'/name/mode
 if not pr.exists():continue
 G=Instance.read(inp);parent=G.judge(pr);assert parent['legal'];pref=O/(name+'.tmp')
 start=time.monotonic();r0=resource.getrusage(resource.RUSAGE_CHILDREN);subprocess.run([E,inp,pr,pref],check=True)
 r1=resource.getrusage(resource.RUSAGE_CHILDREN);elapsed=time.monotonic()-start
 t,d,w=[Path(str(pref)+s) for s in ('.tsv','.wins','.words')];rows=list(csv.DictReader(t.open(), delimiter='\t'));assert len(rows)==G.n
 rr={v:sum(int(x[v]) for x in rows) for v in ['r0','r1','sets','geom','uncpos','affpos','truewins','feequeries']}
 winners=[]
 for line in w.read_text().splitlines():
  u,v,z,delta,*jobs=line.split();q=G.judge((' '.join(jobs)+'\n').encode());assert q['legal'] and jobs.index(v)==jobs.index(u)+1 and abs(float(q['score'])-float(parent['score'])-float(delta))<1e-10;winners.append((float(delta),q['order_sha256'],u,v,z))
 for f in [t,d,w]: 
  raw=f.read_bytes();Path(str(f).replace('.tmp.','.')+'.gz').write_bytes(gzip.compress(raw,mtime=0));f.unlink()
 assert len(winners)==rr['truewins']
 out=dict(graph=name,root_sha=parent['order_sha256'],root_score=parent['score'],input_sha256=g['sha256'],source_sha=hashlib.sha256((H/'all_arcs.cpp').read_bytes()).hexdigest(),binary_sha=hashlib.sha256(E.read_bytes()).hexdigest(),CPU_seconds=(r1.ru_utime+r1.ru_stime-r0.ru_utime-r0.ru_stime),wall_seconds=elapsed,rows=rr,best_true_gain=max(winners,default=None),note='Offline single-core survey, allowing every absent contact with zero/one minimum outside recruitment; counts domains not base-solver time. A positive tangent is not a true gain. Complete by head, recompute via all_arcs.cpp.')
 tmp=patch.with_suffix('.wip');tmp.write_text(json.dumps(out,indent=1)+'\n');tmp.rename(patch);print(name,rr,'best',out['best_true_gain'],round(elapsed,2),flush=True)
