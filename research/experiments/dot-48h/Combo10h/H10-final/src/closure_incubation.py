"""Paired equal-budget paid continuation of a weaker but distinct legal root."""
from pathlib import Path
from datetime import datetime,timezone
import json,subprocess,resource,hashlib,os,sys,statistics
sys.path.insert(0,'bench_evidence')
from judge import Instance
repeat='--repeat' in sys.argv
D=Path('evidence/closure-incubation'+('-repeat'if repeat else''));D.mkdir(exist_ok=True,parents=True)
cases=[v for v in json.loads(Path('inputs/freeze4.json').read_text())if v['file'].endswith(('-2.in','-3.in'))]
deadline=datetime(2026,12,18,5,4,18,tzinfo=timezone.utc)
os.sched_setaffinity(0,{6});os.nice(16)
def cpu():
 c=resource.getrusage(resource.RUSAGE_CHILDREN);return c.ru_utime+c.ru_stime
def h(b):return hashlib.sha256(b).hexdigest()
def tostring(a):return (' '.join(map(str,a))+'\n').encode()
def task(name,raw,tail,I):
 z=cpu()
 p=subprocess.run(['bin/'+name],input=raw+tail,capture_output=True,check=True,timeout=8)
 sec=cpu()-z
 v=I.judge(p.stdout);assert v['valid'],(name,sec,v)
 return dict(**v,time=sec,hash=h(p.stdout),trace=p.stderr.decode()),list(map(int,p.stdout.split()))
def differ(x,y):
 a=b=0;m=0
 for u,v in zip(x,y):
  a|=1<<u;b|=1<<v;m+=a!=b
 return m,sum(u!=v for u,v in zip(x,y))
rows=[]
for seed in cases:
 f=Path('inputs/frozen4')/seed['file'];raw=f.read_bytes();assert h(raw)==seed['sha256'];I=Instance(f)
 for limit in (240,675):
  if (deadline-datetime.now(timezone.utc)).total_seconds()<110:break
  first,a=task('ClosureShortRoot',raw,tostring([limit]),I)
  second,b=task('ClosureWeakProbe',raw,tostring(a)+b'0 0 0 0 0\n',I)
  root_changes,moved=differ(a,b)
  row=dict(case=seed['file'],input_sha256=seed['sha256'],initial_ms=limit,
    root=first,alternate=second,changed_prefix_sets=root_changes,moved_tasks=moved)
  if moved:
   # Charge the same probe work to both sides. One keeps its original seed; the
   # other spends the identical next 420ms on the newly closed legal seed.
   both=[('no_adopt',a),('seed_adopt',b)]
   if repeat:
    both.append(('repeat_no',a));offset=len(rows)%len(both)
    both=both[offset:]+both[:offset]
   elif len(rows)%2:both.reverse()
   for label,word in both:
    row[label],_=task('ClosureCapsule',raw,tostring(word)+b'420\n',I)
  rows.append(row);print(seed['file'],limit,moved,
    round(second['score']-first['score'],8),
    round(row.get('seed_adopt',{}).get('score',0)-row.get('no_adopt',{}).get('score',0),8),flush=True)
trials=[x for x in rows if x['moved_tasks']]
def q(x):return x['seed_adopt']['score']-x['no_adopt']['score']
out=dict(total=len(rows),distinct=len(trials),
         initially_weaker=sum(x['alternate']['score']<x['root']['score']-1.e-9 for x in trials),
         gains=sum(q(x)>1.e-9 for x in trials),ties=sum(abs(q(x))<=1.e-9 for x in trials),
         losses=sum(q(x)<-1.e-9 for x in trials),
         mean=statistics.mean(map(q,trials))if trials else None,cout=420,
         source_binaries={n:h(Path('bin/'+n).read_bytes())for n in ('ClosureShortRoot','ClosureWeakProbe','ClosureCapsule')},
         rows=rows)
if repeat and trials:
 d=[u['repeat_no']['score']-u['no_adopt']['score']for u in trials]
 ds=[u['seed_adopt']['score']-max(u['no_adopt']['score'],u['repeat_no']['score'])for u in trials]
 out['same_seed_repeats']=dict(n=len(d),range=[min(d),max(d)],abs_mean=statistics.mean(map(abs,d)),
    beyond_both=sum(x>1.e-9 for x in ds),equal_either=sum(abs(x)<=1.e-9 for x in ds),below_best=sum(x< -1.e-9 for x in ds),
    beyond_both_of_lower=sum(x>1.e-9 and u['alternate']['score']<u['root']['score']-1.e-9 for u,x in zip(trials,ds)),
    equal_hash=sum(u['repeat_no']['hash']==u['no_adopt']['hash']for u in trials))
(D/'summary.json').write_text(json.dumps(out,indent=2)+'\n');print({k:v for k,v in out.items()if k!='rows'},flush=True)
