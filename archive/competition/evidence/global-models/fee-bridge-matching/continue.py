"""Core-5 fixed native tickets per lane; no attempt at real-time performance measurement."""
from pathlib import Path
import gzip,json,hashlib,os,subprocess as sp,sys,tempfile
from decimal import Decimal as D
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(arch));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest();starts=here/'continuation-starts.jsonl.gz';S=sha(starts.read_bytes());seeds=[185991001,594116193,851675505918163];W=[3000000,15000000];binary=Path(sys.argv[1]);BS=sha(binary.read_bytes());dst=Path(sys.argv[3]);saved=[]
historical=here.parents[2]/'solvers/search-dynamics/protected-continuation/data/development-fixed-v1.jsonl.gz'
with gzip.open(historical,'rt') as r:assert BS==json.loads(r.readline())['binary_sha256'],'replay is not the owned documented build'
if dst.exists():
 saved=[json.loads(s) for s in gzip.open(dst,'rt')]
 assert all(r['frozen_start_set_sha256']==S and r['binary_sha256']==BS for r in saved)
done={(r['case'],r['seed'],r['tickets'],r['arm']) for r in saved}
with tempfile.TemporaryDirectory(prefix='cf-fee-facet-fixed-') as d:
 d=Path(d);past=d/'past';data=[json.loads(s) for s in gzip.open(starts,'rt')]
 for item in data:
  case=item['case'];src=Path(sys.argv[2])/(case+'.in');raw=src.read_bytes();assert sha(raw)==item['source_sha256'];inst=Instance.read(src);opts=item['lanes'];native=opts['native']['judge']
  for tickets in W:
   for seed in seeds:
    for arm in sorted(opts,key=lambda x:sha(f'{case}|{seed}|{tickets}|{x}'.encode())):
     if (case,seed,tickets,arm)in done:continue
     st=opts[arm];b=st['word'];past.write_text('root '+b+'\ndonor '+b+'\n')
     # Every arm always has custom current route as base, arm 0; no donor used.
     run=sp.run(['nice','-n','16','taskset','-c','5',str(binary),str(past),'0',str(tickets),str(seed)],input=raw,capture_output=True,timeout=120)
     if run.returncode!=0:raise RuntimeError((case,arm,run.returncode,run.stderr[-512:]))
     l=[l for l in run.stderr.decode().splitlines() if l.startswith('FIXED ')];assert len(l)==1
     work=dict(x.split('=') for x in l[0].split()[1:]);assert int(work['arm'])==0 and int(work['requested'])==int(work['actual'])==tickets
     final=inst.judge(run.stdout,True);assert final['legal'];pi=list(map(int,run.stdout.split()));edges=set(zip([-1]+pi,pi+[0]))
     arts={tuple(e) for e in st['new_edges']};safe=max(D(native['score']),D(final['score']))
     r=dict(case=case,tickets=tickets,seed=seed,arm=arm,input_sha256=item['source_sha256'],frozen_start_set_sha256=S,binary_sha256=BS,
      start=st['judge'],final=final,final_order=run.stdout.decode().strip(),deployable_score=str(safe),
      fallback=D(final['score'])<D(native['score']),matched_control=item['fit']['matched'],added_arc_count=len(arts),added_arc_survival=len(arts&edges),
      fixed_work={k:v for k,v in work.items() if k!='elapsedCPU'})
     saved.append(r)
   tmp=dst.with_name(dst.name+'.tmp');tmp.write_bytes(gzip.compress((''.join(json.dumps(a,sort_keys=True,separators=(',',':'))+'\n' for a in saved)).encode(),compresslevel=9,mtime=0));tmp.replace(dst)
  print(case,len(saved),flush=True)
