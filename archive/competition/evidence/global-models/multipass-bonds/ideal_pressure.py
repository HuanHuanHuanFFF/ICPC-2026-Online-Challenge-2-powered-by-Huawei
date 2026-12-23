from pathlib import Path
import tempfile,json,gzip,sys,math,hashlib
from ideal import codecert
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
n=500;k=166;a=list(range(n));t=[0]+[x for i in range(k)for x in (3*i+2,3*i+1,3*i+3)]+[499];e=set(zip(t,t[1:]));d=[(3*i,3*i+3)for i in range(k)]
raw=f'500 1 500\n'+'1 0 1 1\n'*500+'\n'.join(' '.join('100'if(x,y)in e else '0'for y in a)for x in a)+'\n'+(' '.join('0'for _ in a)+'\n')*500+'166\n'+''.join(f'{x+1} {y+1}\n'for x,y in d)+'1 500\n'*500
(H/'ideal-pressure-500.in.gz').write_bytes(gzip.compress(raw.encode(),mtime=0));c=codecert(a,t,d);assert c['uncon']==8 and c['lower']==c['actual']==166
with tempfile.TemporaryDirectory()as tmp:
 p=Path(tmp)/'in';p.write_text(raw);g=Instance.read(p);rows=[]
 for j,seq in enumerate([a]+c['paths'][0]):
  v=g.judge((' '.join(str(x+1)for x in seq)+'\n').encode());assert v['legal']and v['C']==500
  edges=sum((x,y)in e for x,y in zip(seq,seq[1:]));ub=499-max(0,k-j);assert edges<=ub
  rows.append(dict(step=j,actual_edges=edges,upper_edges=ub,upper_true_score=100*(500+100*ub)/(500+100*499)*math.exp(-1),true_score=v['score'],order_sha=v['order_sha256']))
 (H/'ideal-pressure.json').write_text(json.dumps(dict(input_sha=hashlib.sha256(raw.encode()).hexdigest(),unconstrained=c['uncon'],chain=c['chain'],native_steps=c['actual'],steps=rows),separators=(',',':'))+'\n')
