import gzip,sys,json,math
from pathlib import Path
from riffle import words,arrange,apply_passes
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
n=500;k=250;a=list(range(n));Q=1
G='\n'.join(' '.join('100' if x<k and y==x+k else '0' for y in a)for x in a);R=(' '.join('0'for _ in a)+'\n')*n
raw=f'{n} 1 {n}\n'+f'{Q} 0 1 1\n'*n+G+'\n'+R+'0\n'+f'1 {n}\n'*n
(H/'pressure-500.in.gz').write_bytes(gzip.compress(raw.encode(),mtime=0));import tempfile
with tempfile.TemporaryDirectory()as td:
 p=Path(td)/'g';p.write_text(raw);g=Instance.read(p)
 vals=[]
 for b in range(9):
  if not b:q=a
  else:
   R=min(1<<b,k);S=list(range(R-1))+[k-1];U=[i for i in range(k)if i not in S];q=[0,k]+[k+i for i in U]+[x for i in S[1:-1]for x in (i,i+k)]+U+[k-1,2*k-1]
  assert len(set(q))==n and apply_passes(a,q)<=b;d=g.judge((' '.join(str(x+1)for x in q)+'\n').encode());ct=sum(x<k and x+k==y for x,y in zip(q,q[1:]));assert d['legal']and d['C']==500 and ct==(min(1<<b,k)if b else 0)
  vals.append(dict(rounds=b,edges=ct,C=d['C'],score=d['score'],order_sha=d['order_sha256'],order=[x+1 for x in q]))
 peak=arrange(a,words(a,[(i,i+k)for i in range(k)]));assert peak['desc']==249 and peak['passes']==8 and peak['internal']==0
 (H/'pressure.json').write_text(json.dumps(dict(certificate=dict(I=peak['internal'],wraps=peak['wraps'],desc=peak['desc'],passes=peak['passes']),curve=vals),separators=(',',':'))+'\n')
