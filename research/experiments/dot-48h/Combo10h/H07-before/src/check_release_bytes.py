from pathlib import Path
import os, json, sys, resource, hashlib, subprocess, time
sys.path.insert(0,'bench_evidence')
from judge import Instance
def H(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
exe,src,core,ledger,*files=sys.argv[1:]
root=Path(ledger).parent;root.mkdir(parents=True,exist_ok=True)
os.sched_setaffinity(0,{int(core)});os.nice(14)
def limit():
 resource.setrlimit(resource.RLIMIT_CPU,(5,6))
 resource.setrlimit(resource.RLIMIT_AS,(256*1024**2,256*1024**2))
manifest={'binary':str(Path(exe).resolve()),'binary_sha256':H(exe),'source':str(Path(src).resolve()),'source_sha256':H(src)}
with Path(ledger).open('x')as f:
 for name in files:
  z=Path(name);before=resource.getrusage(resource.RUSAGE_CHILDREN);start=time.monotonic()
  try:
   a=subprocess.run([manifest['binary']],input=z.read_bytes(),capture_output=True,timeout=31,preexec_fn=limit)
   out=a.stdout;status=a.returncode;stderr=a.stderr.decode(errors='replace')
  except subprocess.TimeoutExpired as e:
   out=e.stdout or b'';status=124;stderr='wall limit 31s'
  cpu=resource.getrusage(resource.RUSAGE_CHILDREN)
  elapsed=cpu.ru_utime+cpu.ru_stime-before.ru_utime-before.ru_stime
  j=Instance(z).judge(out)if status==0 and elapsed<5 else dict(valid=False,reason='subprocess' if status else 'CPU')
  (root/(z.name+'.out')).write_bytes(out)
  record=dict(case=name,in_sha256=H(z),**manifest,rc=status,cpu=elapsed,wall=time.monotonic()-start,stderr=stderr,**j)
  f.write(json.dumps(record)+'\n');f.flush()
  print(z.name,status,elapsed,j,flush=True)
