from pathlib import Path
import json,gzip,subprocess as sp,sys,tempfile
from triple_starts import starts,arch,sha
sys.path.insert(0,str(arch));from checker import Instance
ex,inputs,cohort,out=sys.argv[1:];dest=Path(out);res=[];manifest={x['id']:x for x in json.loads((arch/'dev-manifest.json').read_text())['cases']}
with tempfile.TemporaryDirectory(prefix='cf-same-panel-')as td:
 p=Path(td)/'r.out'
 for case,root in sorted(starts(cohort).items()):
  f=Path(inputs)/(case+'.in');ih=sha(f.read_bytes());assert ih==manifest[case]['sha256'];p.write_bytes(root)
  x=json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',ex,f,p]));x.update(case=case,cohort=cohort,input_sha256=ih,root_sha256=sha(root))
  if x.get('winner'):
   I=Instance.read(f);pi=list(map(int,root.split()));start=I.judge(root,True)
   for a,b,w in x['winner']['moves']:pi[a],pi[b]=pi[b],pi[a]
   final=I.judge((' '.join(map(str,pi))+'\n').encode(),True);assert final['legal'] and abs(float(final['score'])-float(start['score'])-x['gain'])<1e-10;x['verified_winner_sha256']=final['order_sha256']
  res.append(x);data=(''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n'for r in res)).encode();q=dest.with_name(dest.name+'.temp');q.write_bytes(gzip.compress(data,compresslevel=9,mtime=0));q.replace(dest);print(case,cohort,x['max_four_port_optimistic_fraction'],x['four_port_bound_positive_pivots'],x['positive'],flush=True)
