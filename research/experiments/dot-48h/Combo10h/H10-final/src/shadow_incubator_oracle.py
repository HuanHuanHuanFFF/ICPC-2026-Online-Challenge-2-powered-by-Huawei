"""Use frozen common early roots to distinguish forced low-region continuation from optional immediate gains."""
from pathlib import Path
from statistics import mean
import json,sys,subprocess,hashlib
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/shadow-incubator-proof');D.mkdir(exist_ok=True,parents=True)
word=lambda a:' '.join(map(str,a))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def trial(f,a,b):
 j=Instance(f)
 payload=f.read_bytes()+(a+'\n'+b+'\n').encode()
 r=subprocess.run(['bin/shadowincubator-replay'],input=payload,capture_output=True,check=True,timeout=4)
 x,y,z=r.stdout.decode().strip().splitlines()
 found,s=x.split(' ',1);w=[s,y,z];vals=[j.judge(v.encode())for v in [a,*w]]
 assert all(q['valid']for q in vals),(f,r.stderr,vals)
 old,start,ctl,trial=vals
 m=r.stderr.decode().split()[1:]
 assert int(m[0])==int(found)
 if int(found):
   assert int(m[1])==2 and int(m[4])>=8 and w[0]!=a
 return dict(built=int(found),raw=old,forced=start,standard=ctl,incubator=trial,
      start_delta=start['score']-old['score'],net=trial['score']-ctl['score'],
      member_cut_supported=int(m[3]),trace=m)
P=Path('bench_evidence/shadow-early/roots.jsonl')
ordinary=[]
for row in map(json.loads,P.read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
 a,b=[v['order'].strip()for v in row['roots']]
 q=trial(f,a,b);q.update(case=row['case'],time=row['seconds']);ordinary.append(q)
special=[]
for f in sorted(Path('evidence/shadow-frontier-proof').glob('*.in')):
 n=int(f.read_text().split(maxsplit=1)[0]);a=word(range(1,n+1))
 q=trial(f,a,a);special.append(dict(case=f.name,sha256=sha(f),**q))
def summary(data):
 b=[r for r in data if r['built']]
 return dict(n=len(data),built=len(b),from_lower=sum(r['start_delta']<-1e-12 for r in b),
    win=sum(r['net']>1e-12 for r in b),tie=sum(abs(r['net'])<=1e-12 for r in b),
    loss=sum(r['net']<-1e-12 for r in b),retained_cut=sum(r['member_cut_supported']>0 for r in b),
    win_with_cut=sum(r['member_cut_supported']>0 and r['net']>1e-12 for r in b),
    min_seed=min([r['start_delta']for r in b],default=0),mean=mean(r['net']for r in b) if b else 0)
j=dict(ordinary=summary(ordinary),special=summary(special),ordinary_rows=ordinary,synthetic_rows=special,
       frozen_root_set_sha256=sha(P),binary_sha256=sha(Path('bin/shadowincubator-replay')))
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps({k:j[k] for k in ('ordinary','special')},indent=2),flush=True)
