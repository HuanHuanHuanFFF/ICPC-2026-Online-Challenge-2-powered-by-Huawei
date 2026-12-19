from random import Random
import gzip,hashlib
from pathlib import Path
def make():
 r=Random(12190604);n=500;H=list(range(1,6));sz=[62,1,32,1,43,1,71,1,34,1,51,1,48,1]+[1]*145;assert sum(sz)==493
 V=[None]*n;V[0]=(5,3);V[499]=(7,5)
 for u,v in zip(H,[(42000,3000),(100,8700),(35000,4000),(1000,9200),(17000,6500)]):V[u]=v
 a=6;bands=[];order=[]
 for g,s in enumerate(sz):
  block=list(range(a,a+s));v=(r.randrange(80,48001),r.randrange(120,9900))
  for u in block:V[u]=v
  a+=s;bands.append(block);x=block[:];r.shuffle(x);order.extend(x)
 E=[(a,b)for X,Y in zip(bands,bands[1:])for a in X for b in Y]+list(zip([0]+H,H+[499]))+[(0,u)for u in bands[0]]+[(u,499)for u in bands[-1]]
 W=[(0,n-1)]*n;W[0]=(0,0);W[499]=(499,499);pos={u:j+1 for j,u in enumerate(order)}
 hm=[113,130,218,310,389];pi=[0];j=0
 for cnt in range(494):
  if j<5 and cnt==hm[j]:pi.append(H[j]);j+=1
  if cnt<493:pi.append(order[cnt])
 pi.append(499);real={u:t for t,u in enumerate(pi)}
 for u in H:W[u]=(real[u]-(40 if u<3 else 27),real[u]+(38 if u<3 else 31))
 for X in bands:
  l0=r0=-1
  for u in sorted(X,key=lambda i:pos[i]):
   t=real[u];l0=max(1,l0,t-r.randrange(7,24));r0=max(r0,min(498,t+r.randrange(8,26)));W[u]=(l0,r0)
 X=sorted(bands[4],key=lambda i:pos[i]);z=X[len(X)//2];w=X[len(X)//2+6]
 return V,E,W,H,bands,pi,[H[0],z,H[1]],[z,w]
def save_native(V,E,W,B):
 n=len(V);L=41;lines=[f'{n} {L} {B}']+[f'{5+i%47} {o} {p} {1+(i*29)%73}'for i,(o,p)in enumerate(V)]
 for i in range(n):lines.append(' '.join(str((i*23+j*17+i*j)%101)if i!=j else '0'for j in range(n)))
 for i in range(n):lines.append(' '.join(f'0.{(67*i+973*j)%1000:03}'if i!=j else '0'for j in range(n)))
 lines += [str(len(E))]+[f'{u+1} {v+1}'for u,v in E]+[f'{a+1} {b+1}'for a,b in W]
 raw=('\n'.join(lines)+'\n').encode();Path('five-clock-native-500.in.gz').write_bytes(gzip.compress(raw,mtime=0));return hashlib.sha256(raw).hexdigest()
