"""Run matched 4.52-second decisions with two preregistered seeds and a same-Flex noise arm."""
import sys,hashlib,os,subprocess,resource,json,time,datetime,statistics
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance
partition,core=map(int,sys.argv[1:3]);assert partition in (0,1)and core in (5,8)
os.sched_setaffinity(0,{core});os.nice(16)
root=Path('inputs/h10-independent/manifest.json')
P=Path('evidence/h10-independent');P.mkdir(exist_ok=True,parents=True)
deadline=datetime.datetime(2026,12,18,5,3,25,tzinfo=datetime.timezone.utc).timestamp()
seeds=(13397344181993987089,7204283141323897647)
arms=(('Flex','Flex'),('Flex-repeat','Flex'),('Companion','Companion'),('Companion-hold','Companion-hold'),
      ('Corridor','Corridor'),('Corridor-hold','Corridor-hold'),('Taxed','Taxed'))
rows=[]
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
p={k:sha(Path('bin/ho-'+v))for k,v in arms}
def bounds():
    resource.setrlimit(resource.RLIMIT_CPU,(5,6));resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
def emit(led):
 for index,f in enumerate(json.loads(root.read_text())['cases']):
    if index%2!=partition:continue
    inp=Path(f['path']);assert sha(inp)==f['sha256'];data=inp.read_bytes();J=Instance(inp)
    for s in seeds:
       if time.time()>=deadline-105:return
       pivot=(index+seeds.index(s))%len(arms);report={}
       for k,a in arms[pivot:]+arms[:pivot]:
          t=time.monotonic();old=resource.getrusage(resource.RUSAGE_CHILDREN)
          try:
             q=subprocess.run(['bin/ho-'+a],input=data,capture_output=True,timeout=35,preexec_fn=bounds,
                              env={**os.environ,'H10_SEED':str(s)})
             rc,out,err=q.returncode,q.stdout,q.stderr.decode(errors='replace')
          except subprocess.TimeoutExpired as e:rc,out,err=124,e.stdout or b'','wall cutoff'
          b=resource.getrusage(resource.RUSAGE_CHILDREN);sec=b.ru_utime-old.ru_utime+b.ru_stime-old.ru_stime
          j=J.judge(out)if rc==0 and sec<5 else dict(valid=False,score=0.0)
          report[k]=dict(**j,cpu=sec,wall=time.monotonic()-t,trace=err,
               hash_output=hashlib.sha256(out).hexdigest(),binary_sha256=p[k],rc=rc)
       d=dict(case=f,random_seed=s,arms=report)
       rows.append(d);print(json.dumps(d),file=led,flush=True)
       print(f['family'],s,[(k,round(a['score'],6),a['valid'])for k,a in report.items()],flush=True)
with (P/f'run-{partition}.jsonl').open('x')as f:emit(f)
