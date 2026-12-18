"""Match actual CPU and physical outcome using previously frozen independent phase-2 cases."""
import hashlib,itertools,json,os,re,resource,statistics,subprocess,sys,time
from datetime import datetime,timezone
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance
mode=sys.argv[1];assert mode in ('switch','collinear','axispivot','raypack','laminarpack','dependentswap','implicationclosure','quotientclosure')
cfg=dict(switch=('WholeSwitch-Compare',('cycleweirflex-live','bandswitch-hold','bandswitch-live','twofrontseed-v2-hold','twofrontseed-v2-live')),
  collinear=('CollinearSwitch-Compare',('cycleweirflex-live','collinearswitch-hold','collinearswitch-live')),
  axispivot=('AxisPivot-Compare',('cycleweirflex-live','axispivot-hold','axispivot-live')),
  raypack=('RayPack-Compare',('cycleweirflex-live','raypack-hold','raypack-live')),
  laminarpack=('LaminarPack-Compare',('cycleweirflex-live','laminarpack-hold','laminarpack-live')),
  dependentswap=('DependentSwap-Compare',('cycleweirflex-live','dependentswap-hold','dependentswap-live')),
  implicationclosure=('ImplicationClosure-Compare',('cycleweirflex-live','implicationclosure-hold','implicationclosure-live')),
  quotientclosure=('QuotientClosure-Compare',('cycleweirflex-live','quotientclosure-hold','quotientclosure-live','implicationclosure-live')))
folder,bins=cfg[mode]
D=Path('batches')/folder;D.mkdir(exist_ok=True)
bins=tuple('bin/'+x for x in bins)
hashf=lambda f:hashlib.sha256(Path(f).read_bytes()).hexdigest()
h={x:hashf(x)for x in bins}
data=[v for v in json.loads(Path('inputs/freeze4.json').read_text())if v['file'].endswith('-2.in')]
p=D/'runs.jsonl';old=[json.loads(l)for l in p.read_text().splitlines()if l.strip()]if p.exists()else[]
for r in old:
 assert r['frozen']in data and set(r['arms'])==set(bins)
 graph=Path('inputs/frozen4')/r['frozen']['file']
 assert hashf(graph)==r['frozen']['sha256']
 I=Instance(graph)
 for q in r['arms'].values():
  t=D/Path(q['output']).name
  J=I.judge(t.read_bytes())
  if 'output_sha256'in q:assert hashf(t)==q['output_sha256']
  assert J['valid'] and q['valid'] and q['cpu']<4.9 and abs(J['score']-q['score'])<1.e-11
seen={r['frozen']['file']for r in old};assert len(old)==len(seen)
os.sched_setaffinity(0,{5});os.nice(15)
def limit():
 resource.setrlimit(resource.RLIMIT_CPU,(5,6))
 resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
stop=datetime(2026,12,18,5,4,18,tzinfo=timezone.utc)
def enough():return (stop-datetime.now(timezone.utc)).total_seconds()>90
with p.open('a')as z:
 for i,x in enumerate(data):
  if x['file']in seen:continue
  if not enough():break
  f=Path('inputs/frozen4')/x['file'];assert hashf(f)==x['sha256'];g=Instance(f);arms={}
  for b in bins[i%len(bins):]+bins[:i%len(bins)]:
   t0=time.monotonic();r0=resource.getrusage(resource.RUSAGE_CHILDREN)
   a=subprocess.run([str(Path(b).resolve())],input=f.read_bytes(),capture_output=True,timeout=21,preexec_fn=limit)
   r1=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=r1.ru_utime-r0.ru_utime+r1.ru_stime-r0.ru_stime
   q=g.judge(a.stdout)
   assert a.returncode==0 and cpu<4.9 and q['valid'],(q,cpu,a.stderr)
   out=D/(f.stem+'-'+Path(b).name+'.order')
   if out.exists():
    prior=out.read_bytes()
    if prior!=a.stdout:
     saved=out.with_suffix('.partial.order')
     assert not saved.exists()
     out.rename(saved)
   out.write_bytes(a.stdout)
   arms[b]=dict(cpu=cpu,wall=time.monotonic()-t0,trace=a.stderr.decode(),output=out.as_posix(),
               output_sha256=hashf(out),binary=b,**q)
  row=dict(frozen=x,arms=arms)
  z.write(json.dumps(row)+'\n');z.flush();old.append(row)
  print(x['file'],*[f'{Path(b).name}={q["score"]:.9f}'for b,q in arms.items()],flush=True)
rows=[]
for u,v in itertools.combinations(bins,2):
  ds=[x['arms'][v]['score']-x['arms'][u]['score']for x in old]
  rows.append([v,u,len(ds),sum(a>1e-10 for a in ds),sum(a<-1e-10 for a in ds),statistics.mean(ds),statistics.median(ds),min(ds),max(ds)])
s=dict(input_count=len(old),phase=2,manifest=h,summary=rows,legal=sum(q['valid']for x in old for q in x['arms'].values()),
       max_cpu=max(q['cpu']for x in old for q in x['arms'].values()),
       trace={Path(b).name:[q['arms'][b]['trace'].strip()for q in old]for b in bins})
(D/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
assert all(hashf(b)==d for b,d in h.items())
print(s,flush=True)
