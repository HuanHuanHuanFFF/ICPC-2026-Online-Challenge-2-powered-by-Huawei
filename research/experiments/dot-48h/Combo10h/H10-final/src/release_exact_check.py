"""Recheck exact frozen submission bytes on eight complete private cases with true budgets."""
from pathlib import Path
import sys,hashlib,subprocess,json,os,resource,time
sys.path.insert(0,'bench_evidence')
from judge import Instance
source,executable,tag=sys.argv[1:4]
assert tag.replace('-','').isalnum()
p=Path('evidence')/tag
resume='--resume' in sys.argv[4:]
p.mkdir(exist_ok=resume,parents=True)
os.sched_setaffinity(0,{4});os.nice(16)
def bound():
  resource.setrlimit(resource.RLIMIT_CPU,(5,6))
  resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
def hashfile(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
src=hashfile(source);bh=hashfile(executable)
pool=['inputs/frozen4/hinged-2.in','inputs/frozen4/multishell-1.in','inputs/frozen4/tiltedfee-4.in',
      'bench_evidence/frozen/windowtrade-2.in','paired_cuts/sp-pressure.204.in',
      *[f'bench_evidence/frozen/exactbudget-{i}.in' for i in range(1,4)]]
if '--in-spec' in sys.argv[4:] or '--combined' in sys.argv[4:]:
 extras=[row['case']for row in json.loads(Path('inputs/in-spec-exact/manifest.json').read_text())]
 pool=extras if '--in-spec' in sys.argv[4:] else pool+extras
checks=[]
raw=p/'records.jsonl'
if resume and raw.exists():
 checks=[json.loads(x)for x in raw.read_text().splitlines()if x.strip()]
 seen=set()
 for v in checks:
  f=Path(v['case'])
  assert v['case'] in pool and v['case'] not in seen and v.get('valid')
  assert v['source_sha256']==src and v['binary_sha256']==bh and v['in_sha256']==hashfile(f)
  assert Instance(f).judge((p/(f.name+'.out')).read_bytes())['valid']
  seen.add(v['case'])
else:seen=set()
with raw.open('a' if resume else 'x')as ledger:
 for path in pool:
  if path in seen:continue
  f=Path(path);G=Instance(f);a=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic()
  try:
   r=subprocess.run([str(Path(executable).resolve())],input=f.read_bytes(),stdout=subprocess.PIPE,stderr=subprocess.PIPE,
                    timeout=40,preexec_fn=bound)
   rc=r.returncode;stdout=r.stdout;stderr=r.stderr.decode(errors='replace')
  except subprocess.TimeoutExpired as e:
   rc=124;stdout=e.stdout or b'';stderr='wall tool cutoff'
  z=resource.getrusage(resource.RUSAGE_CHILDREN);sec=z.ru_utime-a.ru_utime+z.ru_stime-a.ru_stime
  j=G.judge(stdout)if rc==0 and sec<4.9 else dict(valid=False,score=0.0,reason=str(rc))
  (p/(f.name+'.out')).write_bytes(stdout)
  row=dict(case=path,in_sha256=hashfile(f),binary=executable,binary_sha256=bh,source=source,source_sha256=src,
           rc=rc,cpu=sec,wall=time.monotonic()-t,stderr=stderr,**j)
  ledger.write(json.dumps(row)+'\n');ledger.flush();checks.append(row)
  print(path,rc,round(sec,5),j.get('valid'),j.get('score'),flush=True)
summary=dict(n=len(checks),legal=sum(x['valid']for x in checks),exact=sum(x['valid']and x['cost']==x['budget']for x in checks),
             max_cpu=max(x['cpu']for x in checks),min_cpu=min(x['cpu']for x in checks),source=source,source_sha256=src,
             source_bytes=Path(source).stat().st_size,source_bytes_crlf=Path(source).stat().st_size+Path(source).read_bytes().count(b'\n'))
(p/'summary.json').write_text(json.dumps(summary,indent=2)+'\n')
print(summary,flush=True)
assert all(x['valid']for x in checks)and hashfile(source)==src and hashfile(executable)==bh
