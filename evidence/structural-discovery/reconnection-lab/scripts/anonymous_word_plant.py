"""Original-only labeled words, true ext Hall, independently proven minimal starts."""
import json
from paths import BUILD
from bench import sha
from judge import Instance
for n in (8,500):
 m=1 if n==8 else 70
 W=[];S=set();date={};kind={};proven=[]
 for j in range(m):
  i=j*7;A=(i+1,i+2);D=(i+3,i+4);W.extend([A,D]);S.update([A,D])
  for u in (0,1):
   date[A[u]]=(i+1+u,i+(5 if n==8 else 6)+u);kind[A[u]]=1
   date[D[u]]=(i+(3 if n==8 else 2)+u,i+(6 if n==8 else 2)+u);kind[D[u]]=1
  for x in (i+5,i+6):date[x]=(i+(1 if n==8 else 4),i+(4 if n==8 else 6))
  if n==8:proven.extend([*A,i+5,i+6,*D,i+7,i+8])
  else:proven.extend([i+7,*D,i+5,i+6,*A])
 if n==500:proven.extend(range(491,501))
 assert len(proven)==n and len(set(proven))==n
 L0=200000
 def cf(w):
  z=L0;c=0
  for x in w:
   o=0 if x in kind else 3
   c+=z+o;z+=o
  return c
 B=cf(proven)
 path=BUILD/'inputs'/f'anonymous-word-hall-{n}.in'
 def line(A):return ' '.join(map(str,A))+'\n'
 with path.open('w')as f:
  f.write(line((n,L0,B)))
  for x in range(1,n+1):f.write(line((1,0 if x in kind else 3,1,1)))
  for x in range(1,n+1):f.write(line(100 if(x,y)in S else 0 for y in range(1,n+1)))
  for x in range(n):f.write(line([0]*n))
  f.write(line([len(S)]))
  for a,b in sorted(S):f.write(line((a,b)))
  for x in range(1,n+1):f.write(line(date.get(x,(1,n))))
 J=Instance(path);v=J.judge(line(proven).encode());assert v['valid']and v['cost']==B
 notes=('Min starts A=1 B=5; lower sum 5 impossible since [1,4] needs two holes.'
  if n==8 else
  'In each length-seven region, B fixed at l+1, W_A cannot meet its early original release without overlap; '
  'A=l+3 or l+4 leaves only one of two required exterior seats in [l+3,l+5]. Thus A=l+5 is necessary and attained, placing B before A in all 70 regions despite listed word names.')
 path.with_suffix('.json').write_text(json.dumps(dict(n=n,words=len(W),trueBudget=B,proof=notes,true=v,inputSHA=sha(path),
    only_input_graph_given=True),indent=2)+'\n')
 print(n,v)
