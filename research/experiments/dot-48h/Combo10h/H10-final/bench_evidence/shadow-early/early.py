import hashlib,json,os,resource,subprocess,sys,time
from pathlib import Path
P=Path(__file__).resolve().parent; E=P.parent; R=E.parent; H=E/'post-H07'
sys.path.insert(0,str(E))
from judge import Instance
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
f=R/'src/CycleWeirFlex-live.cpp'
exes={'local':'shadowfrontier-local','independent':'shadowfrontier-replay','pair':'shadowpairs-replay'}
if 'build' in sys.argv:
 s=f.read_text();a='int main(){read();';assert s.count(a)==1
 s=s.replace(a,'''int main(){LIMIT=atof(getenv("EARLY_SECONDS"));seed=strtoull(getenv("EARLY_SEED"),nullptr,10);read();''')
 (P/'Early.cpp').write_text(s);sys.exit(0)
C=[c for c in json.loads((H/'manifest.json').read_text()) if c['group']=='holdout']
(P/'fingerprints.json').write_text(json.dumps(dict(original=sha(f),extractor=sha(P/'Early.cpp'),binary=sha(P/'early'),decoders={k:sha(R/'bin'/v)for k,v in exes.items()},manifest=sha(H/'manifest.json')),indent=2)+'\n')
with (P/'roots.jsonl').open('x')as roots,(P/'replays.jsonl').open('x')as replays:
 for c in C:
  inp=H/'inputs'/c['file'];assert sha(inp)==c['sha256'];wire=inp.read_bytes();J=Instance(inp)
  for sl,time_budget in enumerate((.57,1.04)):
   two=[]
   for seed0 in (2788933691214284101,8047296032516401071):
    z=subprocess.run([P/'early'],input=wire,capture_output=True,timeout=8,env={**os.environ,'EARLY_SECONDS':str(time_budget),'EARLY_SEED':str(seed0)})
    a=J.judge(z.stdout) if z.returncode==0 else dict(valid=False,score=0,reason='exit')
    two.append((z.stdout,a))
   print(json.dumps(dict(case=c,seconds=time_budget,roots=[dict(order=w.decode(),**a)for w,a in two])),file=roots,flush=True)
   if not all(a['valid']for w,a in two):continue
   A,a=two[0];B,b=two[1]
   for k,v in exes.items():
    exe=R/'bin'/v
    z=subprocess.run([exe],input=b'\n'.join((wire,A,B,b'')),capture_output=True,timeout=5)
    q=J.judge(z.stdout) if z.returncode==0 else dict(valid=False,score=0,reason='exit')
    print(json.dumps(dict(case=c['file'],seconds=time_budget,arm=k,root=a['score'],scout=b['score'],slotdiff=sum(x!=y for x,y in zip(A.split(),B.split())),delta=q['score']-a['score'],result=q,result_order=z.stdout.decode(),trace=z.stderr.decode())),file=replays,flush=True)
