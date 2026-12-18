from pathlib import Path
import hashlib,itertools,json,os,resource,subprocess,sys,time
p=Path(__file__).resolve().parent
root=p.parents[1]; H=p.parent/'post-H07'
sys.path.insert(0,str(p.parent))
from judge import Instance
def sha(x):return hashlib.sha256(x).hexdigest()
def load(f):return [json.loads(x) for x in f.read_text().splitlines()]
logs=[load(H/k/'runs.jsonl')for k in ('initial','region')]
cases=[x for x in json.loads((H/'manifest.json').read_text()) if x['group']=='holdout']
def edges(w):
 x=list(map(int,w.split()));return set(zip(x,x[1:]))
with (p/'roots.jsonl').open('x') as roots,(p/'pairs.jsonl').open('x')as pairs:
 for c in cases:
  filename=c['file']; f=H/'inputs'/filename; data=f.read_bytes(); J=Instance(f);assert sha(data)==c['sha256']
  P={}
  for i,L in enumerate(logs):
   q=next(x for x in L if x['frozen']['file']==filename and x['program'].endswith('/CycleWeirFlex'))
   w=(H/q['output']).read_bytes();assert sha(w)==q['sha256']
   P['F'+str(i)]=(w,J.judge(w),q['cpu_s'])
  for i in range(2):
   R=resource.getrusage(resource.RUSAGE_CHILDREN)
   z=subprocess.run([p/'basin'],input=data,capture_output=True,timeout=15);S=resource.getrusage(resource.RUSAGE_CHILDREN)
   cpu=S.ru_utime+S.ru_stime-R.ru_utime-R.ru_stime
   P['B'+str(i)]=(z.stdout,J.judge(z.stdout) if z.returncode==0 else dict(valid=False,score=0,reason='exit'),cpu)
  print(json.dumps(dict(case=c,orders={k:dict(order=w.decode(),cpu=cpu,**v)for k,(w,v,cpu)in P.items()})),file=roots,flush=True)
  for ka,kb in itertools.combinations(P,2):
   A,va,_=P[ka];B,vb,_=P[kb]
   if not va['valid'] or not vb['valid']:
    print(json.dumps(dict(case=filename,parents=[ka,kb],status='missing valid parent')),file=pairs,flush=True);continue
   if va['score']<vb['score']:A,B,va,vb,ka,kb=B,A,vb,va,kb,ka
   a,b=edges(A),edges(B)
   for exe,mode in [('cyclequotient-replay',b'850'),('cyclefrontier-v2-replay',b'0')]:
    wire=b'\n'.join([data,A,B,mode,b''])
    try:z=subprocess.run([root/'bin'/exe],input=wire,capture_output=True,timeout=5)
    except subprocess.TimeoutExpired:
     print(json.dumps(dict(case=filename,parents=[ka,kb],decoder=exe,status='timeout')),file=pairs,flush=True);continue
    score=J.judge(z.stdout) if z.returncode==0 else dict(valid=False,score=0,reason='exit')
    w=edges(z.stdout)
    print(json.dumps(dict(case=filename,parents=[ka,kb],decoder=exe,relation='same' if ka[0]==kb[0] else 'cross',stronger=va,weaker=vb,own_A=len(a-b),own_B=len(b-a),slotdiff=sum(x!=y for x,y in zip(A.split(),B.split())),kept_A=len(w&(a-b)),kept_B=len(w&(b-a)),new_seams=len(w-(a|b)),delta=score['score']-va['score'],output=score,result_order=z.stdout.decode(),trace=z.stderr.decode())),file=pairs,flush=True)
