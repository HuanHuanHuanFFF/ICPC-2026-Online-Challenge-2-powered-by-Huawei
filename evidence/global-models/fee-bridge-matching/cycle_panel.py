from pathlib import Path
import json,gzip,subprocess as sp,sys,tempfile
from triple_starts import starts,arch,sha
from cycle_audit import patch
sys.path.insert(0,str(arch));from checker import Instance
ex,raw,cohort,dst=sys.argv[1:];dst=Path(dst);inp=Path(raw);decl={x['id']:x for x in json.loads((arch/'dev-manifest.json').read_text())['cases']}
rows=[]
with tempfile.TemporaryDirectory(prefix='cf-cycle-panel-') as d:
 root=Path(d)/'r.out'
 for k,p in sorted(starts(cohort).items()):
  file=inp/(k+'.in');ih=sha(file.read_bytes());assert ih==decl[k]['sha256'];root.write_bytes(p);instance=Instance.read(file);ref=instance.judge(p,True);assert ref['legal'];pi=list(map(int,p.split()));r=json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',ex,file,root,'4']))
  for z in [r['all'],*r['by_width_orientation']]:
   if not z.get('cycle'):continue
   neo=patch(pi,z['cycle']);q=instance.judge((' '.join(map(str,neo))+'\n').encode(),True);assert q['legal'] and (q['C']-ref['C'],q['G_milli']-ref['G_milli'],q['R_milli']-ref['R_milli'])==(z['C_delta'],z['G_delta'],z['R_delta'])
   z['independent']={'score':q['score'],'sha':q['order_sha256']}
   a,b,c,w,sg=z['cycle'];projections=[]
   for i,j in [(a,b),(b,c),(a,c)]:
    q2=pi[:];q2[i:i+w],q2[j:j+w]=q2[j:j+w],q2[i:i+w];ck=instance.judge((' '.join(map(str,q2))+'\n').encode(),True);projections.append({'feasible':ck['legal'],'why':ck['reason'],'gain':float(ck['score'])-float(ref['score']) if ck['legal'] else None})
   z['pair_swap_projections']=projections
  r.update(case=k,cohort=cohort,input_sha256=ih,parent_sha256=sha(p));rows.append(r);dat=(''.join(json.dumps(x,sort_keys=True,separators=(',',':'))+'\n'for x in rows)).encode();tmp=dst.with_name(dst.name+'.temp');tmp.write_bytes(gzip.compress(dat,compresslevel=9,mtime=0));tmp.replace(dst)
  print(cohort,k,r['all']['geometry'],r['all']['paid'],r['all']['positive'],r['all']['gain'],flush=True)
