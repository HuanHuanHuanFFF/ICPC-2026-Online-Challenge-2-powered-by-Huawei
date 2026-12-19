from pathlib import Path
import os,json,gzip,subprocess as sp,sys,tempfile
from decimal import Decimal as D
from triple_starts import arch,sha
sys.path.insert(0,str(arch));from checker import Instance
plain,obs,indir,bank,dest=sys.argv[1:];bn=Path(bank);records=list(map(json.loads,gzip.open(bn,'rt')));assert len(records)==24 and len({(r['case'],r['seed'])for r in records})==24
assert sha(Path(plain).read_bytes())=='d74140cb226ba92721339ba4f759ceda0657f779519f1fc58cad6f8ef7da635d'
finger=sha(bn.read_bytes());dest=Path(dest);out=[]
with tempfile.TemporaryDirectory(prefix='cf-window-resume-')as td:
 d=Path(td);past=d/'past';cap=d/'cap'
 for rec in records:
  case=rec['case'];raw=Path(indir)/(case+'.in');inp=raw.read_bytes();assert sha(inp)==rec['input_sha256'];I=Instance.read(raw);trials={};unique={}
  for arm in sorted(rec['lanes'],key=lambda a:sha(f'{case}|{rec["seed"]}|{a}'.encode())):
   l=rec['lanes'][arm];hh=l['judge']['order_sha256'];w=(l['word']+'\n').encode();assert sha(w)==hh
   if hh not in unique:
    past.write_bytes(b'root '+w+b'donor '+w);runs=[]
    for ex,need in [(obs,True),(plain,False)]:
     cap.write_bytes(b'');env={**os.environ}
     if need:env['CONTACT_CAPTURE']=str(cap)
     p=sp.run(['nice','-n','16','taskset','-c','5',ex,str(past),'0','2900000',str(rec['resume_seed'])],input=inp,capture_output=True,env=env,timeout=120);assert p.returncode==0,(case,arm,p.stderr[-250:])
     counts=dict(x.split('=')for s in p.stderr.decode().splitlines() if s.startswith('FIXED ') for x in s.split()[1:]);assert int(counts['actual'])==2900000
     runs.append((p.stdout,counts))
     if need:
      snaps={s.split(' ',1)[0]:s.split(' ',1)[1]+'\n' for s in cap.read_text().splitlines()};options=[(D(l['judge']['score']),l['word'],'safe start')]
      for k in ('a','s'):
       b=snaps['k500000'+k].encode();q=I.judge(b,True)
       if q['legal']:options.append((D(q['score']),b.decode().strip(),k))
      top=max(options,key=lambda x:x[0]);checkpoint=dict(score=str(top[0]),word=top[1],source=top[2],sha256=sha((top[1]+'\n').encode()))
    assert runs[0][0]==runs[1][0] and all(runs[0][1][k]==runs[1][1][k] for k in ('actual','nativePackets','nativeApplied'))
    z=I.judge(runs[1][0],True);assert z['legal'];unique[hh]=dict(end=z,word=runs[1][0].decode().strip(),checkpoint=checkpoint,work={k:v for k,v in runs[1][1].items()if k!='elapsedCPU'},both_runs_identical=True)
   result=dict(unique[hh]);pi=list(map(int,result['word'].split()));edges=set(zip([-1]+pi,pi+[0]));ar={tuple(e) for e in l['new_arcs']};result.update(arm=arm,start_sha256=hh,start_score=l['judge']['score'],adopted=l['adopted'],added_arcs=len(ar),surviving_arcs=len(ar&edges))
   trials[arm]=result
  out.append(dict(case=case,seed=rec['seed'],resume_seed=rec['resume_seed'],frozen_starts_sha256=finger,input_sha256=rec['input_sha256'],uninterrupted_3M=rec['uninterrupted_3m'],unique_runs=len(unique),arms=trials))
  tmp=dest.with_name(dest.name+'.temp');tmp.write_bytes(gzip.compress((''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n'for x in out)).encode(),compresslevel=9,mtime=0));tmp.replace(dest);print(case,rec['seed'],len(out),flush=True)
