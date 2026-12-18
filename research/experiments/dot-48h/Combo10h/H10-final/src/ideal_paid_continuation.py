"""Matched physical phase roots and equal continuation budgets, without requiring first-shot gains."""
from pathlib import Path
from statistics import mean
import json,os,subprocess,sys,hashlib
sys.path.insert(0,'bench_evidence')
from judge import Instance
kind=sys.argv[1]
assert kind in ('companion','shadow')
D=Path('evidence')/(kind+'-paid-continuation');D.mkdir(exist_ok=True,parents=True)
exe='bin/companionincubate-replay' if kind=='companion' else 'bin/shadowincubator-long'
durations=[.137,.47,1.03] if kind=='companion'else [.093,.42,.96]
param='COMPANION_TEST_SECONDS'if kind=='companion'else 'SHADOW_TEST_SECONDS'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
P=Path('bench_evidence/shadow-early/roots.jsonl')
data=list(map(json.loads,P.read_text().splitlines()));summary=[]
with (D/'runs.jsonl').open('x')as w:
 for seconds in durations:
    rows=[]
    for row in data:
       f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
       a,b=[r['order'].strip()for r in row['roots']];I=Instance(f)
       result=subprocess.run([exe],input=f.read_bytes()+(a+'\n'+b+'\n').encode(),capture_output=True,timeout=6,check=True,
                           env={**os.environ,param:str(seconds)})
       s,v,u=result.stdout.decode().strip().splitlines();t,root=s.split(' ',1)
       raw,seed,ctl,lab=[I.judge(z.encode())for z in [a,root,v,u]]
       assert all(q['valid']for q in (raw,seed,ctl,lab)),(f,result.stderr)
       info=result.stderr.decode().split();m=list(map(int,info[1:6]))
       assert m[0]==int(t)
       retr=m[4]if kind=='companion'else m[3]
       o=dict(case=f.name,fingerprint=row['case']['sha256'],root_seconds=row['seconds'],paid_budget=seconds,
             enabled=int(t),kept=retr,base=raw,seed=seed,standard=ctl,trial=lab,delta=lab['score']-ctl['score'],
             seed_delta=seed['score']-raw['score'],trace=info)
       print(json.dumps(o),file=w,flush=True);rows.append(o)
    scope=[r for r in rows if r['enabled']]
    summary.append(dict(spent=seconds,eligible=len(scope),retained=sum(r['kept']>0 for r in scope),
       initial_below=sum(r['seed_delta']<-1e-12 for r in scope),better=sum(r['delta']>1e-12 for r in scope),
       equal=sum(abs(r['delta'])<=1e-12 for r in scope),inferior=sum(r['delta']<-1e-12 for r in scope),
       positive_with_structure=sum(r['delta']>1e-12 and r['kept']>0 for r in scope),
       mean=mean(r['delta']for r in scope)if scope else None,
       largest=max((r['delta']for r in scope),default=None),min=min((r['delta']for r in scope),default=None)))
j=dict(kind=kind,results=summary,input_frozen_sha256=sha(P),executable_sha256=sha(Path(exe)))
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n')
print(json.dumps(j),flush=True)
