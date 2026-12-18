"""Independent RNG sensitivity in frozen ordinary graphs, no judge submissions."""
from pathlib import Path
import sys,os,resource,time,json,subprocess,hashlib,statistics
p=Path(__file__).resolve().parent.parent
sys.path.insert(0,str(p/'bench_evidence'))
from judge import Instance
os.sched_setaffinity(0,{7});os.nice(17)
arms=['GalleryQuay','DimerIndex','CycleWeirFlex','GraphTrellis']
seeds=(14536031621304249141, 18246810709387215911, 22913997668761)
data=json.loads((p/'inputs/freeze4.json').read_text())
jobs=[(f,seed)for i,f in enumerate(data)if i%5 in (0,3)for seed in seeds]
out=p/'batches/IndependentSeeds';out.mkdir(exist_ok=True)
paths={a:p/'bin'/('seed-'+a)for a in arms};sha={a:hashlib.sha256(w.read_bytes()).hexdigest()for a,w in paths.items()}
f=out/'records.jsonl';old=[json.loads(x)for x in f.read_text().splitlines()]if f.exists()else []
for i,d in enumerate(old):
 assert d['input']==jobs[i][0] and d['seed']==jobs[i][1] and {a:d['arms'][a]['binary']for a in arms}==sha
def limit():
 resource.setrlimit(resource.RLIMIT_CPU,(5,6));resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
with f.open('a')as log:
 for i,(j,seed) in enumerate(jobs[len(old):],len(old)):
   f0=p/'inputs/frozen4'/j['file'];raw=f0.read_bytes();assert hashlib.sha256(raw).hexdigest()==j['sha256']
   q=Instance(f0);ans={};env=dict(os.environ,CF2291_OWN_BENCH_SEED=str(seed))
   k=i%len(arms)
   for a in arms[k:]+arms[:k]:
      start=resource.getrusage(resource.RUSAGE_CHILDREN);w=time.monotonic()
      try:
         z=subprocess.run([paths[a]],input=raw,capture_output=True,timeout=35,env=env,preexec_fn=limit);c=z.returncode;body=z.stdout;trace=z.stderr.decode()
      except subprocess.TimeoutExpired as e:c=124;body=e.stdout or b'';trace='wall cutoff'
      end=resource.getrusage(resource.RUSAGE_CHILDREN)
      cpu=(end.ru_utime-start.ru_utime)+(end.ru_stime-start.ru_stime)
      tested=q.judge(body)if c==0 and cpu<5 else {'valid':False,'score':0.,'reason':'timeout or return code'}
      ans[a]=dict(cpu=cpu,wall=time.monotonic()-w,status=c,trace=trace,binary=sha[a],word=hashlib.sha256(body).hexdigest(),**tested)
   z={'input':j,'seed':seed,'arms':ans};old.append(z);log.write(json.dumps(z)+'\n');log.flush()
   print(i+1,len(jobs),j['file'],seed,[(a,round(v['score'],9),v['valid'])for a,v in ans.items()],flush=True)
summ={}
for a in arms[1:]:
  vals=[(z['input']['family'],z['seed'],z['arms'][a]['score']-z['arms'][arms[0]]['score']) for z in old if all(z['arms'][b]['valid'] for b in (a,arms[0]))]
  summ[a]=dict(count=len(vals),mean=statistics.mean(x[2]for x in vals),wins=sum(x[2]>1e-10 for x in vals),losses=sum(x[2]<-1e-10 for x in vals),
              by_seed={k:statistics.mean(z for _,s,z in vals if s==k)for k in seeds if any(s==k for _,s,z in vals)},
              by_family={h:statistics.mean(z for v,s,z in vals if v==h)for h in sorted({v for v,_,_ in vals})})
(out/'summary.json').write_text(json.dumps(summ,indent=2)+'\n');print(summ)
