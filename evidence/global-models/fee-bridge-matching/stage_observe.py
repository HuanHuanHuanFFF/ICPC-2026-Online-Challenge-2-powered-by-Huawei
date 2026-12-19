from pathlib import Path
import gzip,json,os,subprocess as sp,sys,tempfile
from decimal import Decimal as D
from triple_starts import starts,arch,here,sha
sys.path.insert(0,str(arch));from checker import Instance
seed=185991001;W=3000000;initial=starts('blind');native=here.parents[1]/'search-dynamics/independent-calendar-continuation/development.jsonl.gz';records={r['case']:r for r in map(json.loads,gzip.open(native,'rt')) if r['arm']=='blind' and r['seed']==seed and r['budget']==W};assert len(records)==12
ex=Path(sys.argv[1]);indir=Path(sys.argv[2]);dst=Path(sys.argv[3]);rows=[]
with tempfile.TemporaryDirectory(prefix='cf-stage-observe-')as td:
 d=Path(td);past=d/'past';cap=d/'cap'
 for case,pi in sorted(initial.items()):
  ct=records[case];src=indir/(case+'.in');raw=src.read_bytes();I=Instance.read(src);assert sha(raw)==ct['input_sha256'] and sha(pi)==ct['start']['order_sha256'];safe=I.judge(pi,True);assert safe['legal'];past.write_bytes(b'root '+pi+b'donor '+pi);cap.write_bytes(b'')
  run=sp.run(['nice','-n','16','taskset','-c','5',str(ex),str(past),'0',str(W),str(seed)],input=raw,capture_output=True,env={**os.environ,'CONTACT_CAPTURE':str(cap)},timeout=120);assert run.returncode==0,(case,run.stderr[-300:])
  work=dict(x.split('=')for l in run.stderr.decode().splitlines() if l.startswith('FIXED ')for x in l.split()[1:]);assert int(work['actual'])==W
  assert all(work[k]==str(ct['work'][k]) for k in ['actual','nativePackets','nativeApplied']), (case,work,ct['work'])
  final=I.judge(run.stdout,True);assert final['legal'] and final['order_sha256']==ct['end']['order_sha256'],(case,final,ct)
  words={x.split(' ',1)[0]:x.split(' ',1)[1]+'\n' for x in cap.read_text().splitlines()};frames={};checked=dict(score=safe['score'],order_sha256=safe['order_sha256'],word=pi.decode().strip(),selected='initial')
  frames['0']=checked
  for at in [25000,100000,500000,1500000]:
   choices=[checked];checks={}
   for typ in ['a','s']:
    q=words['k'+str(at)+typ];z=I.judge(q.encode(),True);checks[typ]=dict(legal=z['legal'],sha=z.get('order_sha256'),score=z['score'])
    if z['legal']:choices.append(dict(score=z['score'],order_sha256=z['order_sha256'],word=q.strip(),selected=typ))
   best=max(choices,key=lambda x:D(x['score']));frames[str(at)]={**best,'alternatives':checks}
  frames[str(W)]=dict(score=final['score'],order_sha256=final['order_sha256'],word=run.stdout.decode().strip(),selected='verified_original_output')
  rows.append(dict(case=case,seed=seed,W=W,input_sha256=sha(raw),binary_sha256=sha(ex.read_bytes()),historical_archive_sha256=sha(native.read_bytes()),final_hash_matched=True,counters_matched=True,work={k:v for k,v in work.items() if k!='elapsedCPU'},frames=frames))
  dat=(''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n'for x in rows)).encode();tmp=dst.with_name(dst.name+'.temp');tmp.write_bytes(gzip.compress(dat,compresslevel=9,mtime=0));tmp.replace(dst)
