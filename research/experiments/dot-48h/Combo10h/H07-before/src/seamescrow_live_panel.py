from pathlib import Path
import os, resource, sys, json, time, subprocess, hashlib, statistics
p=Path(__file__).resolve().parent.parent
sys.path.insert(0,str(p/'bench_evidence'))
from judge import Instance
os.sched_setaffinity(0,{6});os.nice(16)
jobs=json.loads((p/'inputs'/'freeze4.json').read_text());frozen=p/'inputs'/'frozen4'
names=('bin/seamescrow-control','bin/seamescrow-single','bin/seamescrow-live')
manifest={m:hashlib.sha256((p/m).read_bytes()).hexdigest() for m in names}
out=p/'batches'/'SeamEscrow-fresh';out.mkdir()
def bounds():
 resource.setrlimit(resource.RLIMIT_CPU,(5,6));resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
d=[]
with (out/'runs.jsonl').open('x')as lg:
 for i,f in enumerate([v for k,v in enumerate(jobs)if k%5 in (0,3)]):
   z=frozen/f['file'];assert hashlib.sha256(z.read_bytes()).hexdigest()==f['sha256']
   raw=z.read_bytes();I=Instance(z)
   detail={}
   for name in (names if i%2 else reversed(names)):
     r=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic()
     try:
       x=subprocess.run([p/name],input=raw,capture_output=True,timeout=28,preexec_fn=bounds)
       code=x.returncode;body=x.stdout;err=x.stderr.decode()
     except subprocess.TimeoutExpired as x:
       code=124;body=x.stdout or b'';err='wall tool cutoff'
     a=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=a.ru_utime-r.ru_utime+a.ru_stime-r.ru_stime
     q=I.judge(body)if code==0 and cpu<5 else dict(valid=False,score=0.0,reason=str(code))
     detail[name]=dict(cpu=cpu,wall=time.monotonic()-t,trace=err,output=(out/f'{z.stem}-{Path(name).name}.order').name,binary=manifest[name],**q)
     (out/detail[name]['output']).write_bytes(body)
   row=dict(frozen=f,arms=detail);lg.write(json.dumps(row)+'\n');lg.flush();d.append(row)
   print(z.name,[(k,round(v['score'],7),v['trace'].strip())for k,v in detail.items()],flush=True)
for i,j in ((1,0),(2,0),(2,1)):
 a=[x['arms'][names[i]]['score']-x['arms'][names[j]]['score']for x in d if all(z['valid']for z in x['arms'].values())]
 if a:print(i,j,len(a),sum(x>1e-10 for x in a),sum(x<-1e-10 for x in a),statistics.mean(a),statistics.median(a))
