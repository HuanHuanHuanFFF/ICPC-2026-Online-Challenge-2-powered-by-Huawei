"""Select & fully score each negative control without any post-intervention endpoint."""
from pathlib import Path
import json,gzip,sys,hashlib,subprocess as sp
from bands_audit import patch
here=Path(__file__).resolve().parent;arch=here.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(arch));from checker import Instance
rows=[];rootdir=arch/'runs/native-gale-dev';sha=lambda b:hashlib.sha256(b).hexdigest()
for w in json.loads((here/'price-audit.json').read_text())['native_prices']:
 name=w['case'];src=Path(sys.argv[2])/(name+'.in');orig=rootdir/name/'b0-native.out';parent=list(map(int,orig.read_bytes().split()));f=Instance.read(src);ref=f.judge(orig,True);target=w['upper_witness']['moves']
 c=json.loads(sp.check_output(['nice','-n','16','taskset','-c','5',sys.argv[1],src,orig,*[str(v) for op in target for v in op]]));at={}
 oldedges=set(zip([-1]+parent,parent+[0]));ranks={x:i for i,x in enumerate(parent)}
 for name2,ops in [('native',[]),('facet',target)]+([('control',c['control'])] if 'control' in c else []):
  pi=patch(parent,ops);raw=(' '.join(map(str,pi))+'\n').encode();z=f.judge(raw,True);assert z['legal']
  K=sum(ranks[x]>ranks[y] for i,x in enumerate(pi) for y in pi[i+1:]);edges=set(zip([-1]+pi,pi+[0]));novel=sorted(edges-oldedges)
  at[name2]=dict(word=raw.decode().strip(),ops=ops,judge=z,new_edges=novel,K=K,moved=sum(a!=b for a,b in zip(pi,parent)))
  if name2!='native':
   pre='target' if name2=='facet' else name2;assert K==c[pre+'_K'] and len(novel)==c[pre+'_arcs'] and z['C']-ref['C']==c[pre+'_C_delta']
   assert abs(float(z['score'])-float(ref['score'])-c[pre+'_gain'])<1e-10
 assert at['facet']['judge']['order_sha256']==w['upper_witness']['verified_sha256']
 if 'control'in at:
  assert at['facet']['moved']==at['control']['moved'];assert not ({tuple(x) for x in at['facet']['new_edges']}&{tuple(x) for x in at['control']['new_edges']})
 rows.append(dict(case=name,source_sha256=sha(src.read_bytes()),root_sha256=sha(orig.read_bytes()),fit=c,lanes=at))
 print(name,c['matched'],c.get('within_all_calipers'),c['target_gain'],c.get('control_gain'),flush=True)
dst=Path(sys.argv[3]);dst.write_bytes(gzip.compress((''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n' for r in rows)).encode(),compresslevel=9,mtime=0))
