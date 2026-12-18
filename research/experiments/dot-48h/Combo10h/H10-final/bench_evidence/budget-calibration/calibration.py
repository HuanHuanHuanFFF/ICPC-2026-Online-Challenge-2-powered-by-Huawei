import hashlib,json,os,resource,subprocess,sys,time
from pathlib import Path
P=Path(__file__).resolve().parent; E=P.parent; R=E.parent
sys.path.insert(0,str(E))
from judge import Instance
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
src=R/'src/CycleWeirFlex-submit.cpp'
if 'build' in sys.argv:
 x=src.read_text(); k='I main(){'; assert x.count(k)==1
 x=x.replace(k,k+'LIMIT=atof(getenv("CAL_SECONDS"));seed=strtoull(getenv("CAL_SEED"),nullptr,10);')
 (P/'Calibration.cpp').write_text(x);sys.exit(0)
m=R/'inputs/h10-independent/manifest.json'
allc=json.loads(m.read_text())['cases']; C=[]
for r in allc:
 if r['budget']>r['known_feasible_cost'] and 'narrow-zip'!=r['family'] and not any(x['family']==r['family']for x in C): C.append(r)
 if len(C)==4:break
s0,s1=14536031621304249141,8516557902728936393
exe=P/'calibration'
(P/'plan.json').write_text(json.dumps(dict(manifest_sha=sha(m),source_sha=sha(src),instrumented_sha=sha(P/'Calibration.cpp'),binary_sha=sha(exe),cases=C,seeds=[s0,s1],limit_per_input_upper=40),indent=2)+'\n')
def prefix(w):
 q=0;S=set()
 for x in w.split():
  q|=1<<int(x);S.add(q)
 return S
with (P/'runs.jsonl').open('x')as fp,(P/'scores.jsonl').open('x')as led:
 for i,r in enumerate(C):
  f=R/r['path']; assert sha(f)==r['sha256']; D=f.read_bytes(); J=Instance(f)
  base=[('long',9.04,s0),('short0',4.52,s0),('short1',4.52,s1),('scale',18.08,s0)]
  if i%2:base=[base[2],base[1],base[0],base[3]]
  A={}
  for key,sec,sd in base:
   R0=resource.getrusage(resource.RUSAGE_CHILDREN);t=time.monotonic()
   z=subprocess.run([exe],input=D,capture_output=True,timeout=35,env={**os.environ,'CAL_SECONDS':str(sec),'CAL_SEED':str(sd)})
   R1=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=R1.ru_utime+R1.ru_stime-R0.ru_utime-R0.ru_stime
   j=J.judge(z.stdout) if z.returncode==0 else dict(valid=False,score=0,reason='exit')
   (P/f'{i}-{key}.out').write_bytes(z.stdout)
   (P/f'{i}-{key}.trace').write_bytes(z.stderr)
   print(json.dumps(dict(case=r,fork=key,seed=sd,seconds=sec,cpu=cpu,wall=time.monotonic()-t,valid_rc=z.returncode,**j)),file=led,flush=True)
   A[key]=(j,z.stdout,cpu)
  l,q=A['long'],max((A['short0'],A['short1']),key=lambda z:z[0]['score'])
  ps=prefix(l[1]);p0=prefix(A['short0'][1]);p1=prefix(A['short1'][1]); pp=p0|p1
  print(json.dumps(dict(case=r,long=l[0],short=q[0],scale=A['scale'][0],delta_long_minus_short=l[0]['score']-q[0]['score'],cpu_long=l[2],cpu_two=A['short0'][2]+A['short1'][2],cpu_scale=A['scale'][2],long_only=len(ps-pp),two_only=len(pp-ps),both=len(ps&pp),short_exclusive=[len(p0-p1),len(p1-p0)])),file=fp,flush=True)
