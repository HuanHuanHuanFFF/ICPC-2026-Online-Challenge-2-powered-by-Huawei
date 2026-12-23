from pathlib import Path
import gzip,json,subprocess as sp,sys,tempfile
from triple_starts import sha
exh,exc,exp,inputs,bank,out=sys.argv[1:];out=Path(out);res=[]
with tempfile.TemporaryDirectory(prefix='cf-stage-profile-')as t:
 rt=Path(t)/'r.out'
 for row in map(json.loads,gzip.open(bank,'rt')):
  case=row['case'];f=Path(inputs)/(case+'.in');assert sha(f.read_bytes())==row['input_sha256'];cache={}
  for k,z in sorted(row['frames'].items(),key=lambda x:int(x[0])):
   rt.write_text(z['word']+'\n');ri=sha(rt.read_bytes());assert ri==z['order_sha256']
   if ri in cache:x=dict(cache[ri])
   else:
    call=lambda ex,*args:json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',ex,f,rt,*args]))
    h=call(exh);c=call(exc,'4');p=call(exp,'1');x=dict(hinge=h,cycles=c,independent_pairs=p);cache[ri]=x
   res.append(dict(case=case,work=int(k),root_sha256=ri,original_score=z['score'],**x))
  dat=(''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n'for x in res)).encode();tmp=out.with_name(out.name+'.temp');tmp.write_bytes(gzip.compress(dat,compresslevel=9,mtime=0));tmp.replace(out)
  print(case,len(res),flush=True)
