"""Frozen paired CPU panel. print inventory, verify input hash, rotated arms, JSONL."""
from pathlib import Path
import argparse, os, resource, sys, json, time, subprocess, hashlib, statistics
p=Path(__file__).resolve().parent.parent
sys.path.insert(0,str(p/'bench_evidence'))
from judge import Instance
ap=argparse.ArgumentParser();ap.add_argument('name');ap.add_argument('core',type=int);ap.add_argument('arms',nargs='+')
ap.add_argument('--phase',type=int,choices=(0,1,2),default=0);ap.add_argument('--resume',action='store_true')
o=ap.parse_args();os.sched_setaffinity(0,{o.core});os.nice(16)
jobs=json.loads((p/'inputs'/'freeze4.json').read_text());frozen=p/'inputs'/'frozen4'
names=o.arms; manifest={m:hashlib.sha256((p/m).read_bytes()).hexdigest() for m in names}
out=p/'batches'/o.name;out.mkdir(exist_ok=o.resume)
slots=((1,4),(0,3),(2,))[o.phase]
def bounds():
 resource.setrlimit(resource.RLIMIT_CPU,(5,6));resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
selected=[v for k,v in enumerate(jobs) if k%5 in slots]
ledger=out/'runs.jsonl';d=[]
if o.resume and ledger.exists():
 d=[json.loads(ln)for ln in ledger.read_text().splitlines()]
 assert len(d)<=len(selected)
 for f,z in zip(selected,d):
   assert z['frozen']==f and {k:a['binary']for k,a in z['arms'].items()}==manifest
   assert hashlib.sha256((frozen/f['file']).read_bytes()).hexdigest()==f['sha256']
with ledger.open('a' if o.resume else 'x')as lg:
 for i,f in enumerate(selected):
   if i<len(d):continue
   z=frozen/f['file'];assert hashlib.sha256(z.read_bytes()).hexdigest()==f['sha256']
   raw=z.read_bytes();I=Instance(z);detail={};k=i%len(names)
   for name in (names[k:]+names[:k]):
     r=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic()
     try:
       x=subprocess.run([p/name],input=raw,capture_output=True,timeout=28,preexec_fn=bounds)
       code=x.returncode;body=x.stdout;err=x.stderr.decode(errors='replace')
     except subprocess.TimeoutExpired as x:
       code=124;body=x.stdout or b'';err='wall tool cutoff'
     a=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=a.ru_utime-r.ru_utime+a.ru_stime-r.ru_stime
     q=I.judge(body)if code==0 and cpu<5 else dict(valid=False,score=0.0,reason=str(code))
     detail[name]=dict(cpu=cpu,wall=time.monotonic()-t,trace=err,output=f'{z.stem}-{Path(name).name}.order',binary=manifest[name],**q)
     (out/detail[name]['output']).write_bytes(body)
   row=dict(frozen=f,arms=detail);lg.write(json.dumps(row)+'\n');lg.flush();d.append(row)
   print(z.name,[(k,round(v['score'],7),v['trace'].strip())for k,v in detail.items()],flush=True)
results={}
for i,l in enumerate(names[1:],start=1):
 for r in names[:i]:
  a=[x['arms'][l]['score']-x['arms'][r]['score']for x in d if all(x['arms'][s]['valid']for s in (l,r))]
  if a:results[l,r]=[len(a),sum(x>1e-10 for x in a),sum(x<-1e-10 for x in a),statistics.mean(a),statistics.median(a),min(a),max(a)]
summary={'input_count':len(d),'phase':o.phase,'manifest':manifest,'summary':[[l,r,*v]for(l,r),v in results.items()]}
(out/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(summary,flush=True)
