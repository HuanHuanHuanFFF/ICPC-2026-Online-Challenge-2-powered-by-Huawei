# CHECKS 08 | source-preserving private CF2291A research record


## verify_T628_all_real_adjacent_reach.py

<!-- EXACT_SOURCE {"name":"verify_T628_all_real_adjacent_reach.py","bytes":5129,"sha256":"6148050f0324759f5aff6039e432493610275ab82328b573f171f2d288aaf79b"} -->
~~~~python
"""Only certificates between the fixed prescribed existing R endpoints. Standard adjacent sorting records; no global optimization or solver runs.
Use the same four R archives as T619 (order T59,T43-final,T100-wins,T61-out), or --cache old byte-checked R56 panel.
--receipts prints a minimal sealed TSV of the 244 endpoint pairs after the summary. Nothing is written automatically."""
import sys,itertools,collections,math,hashlib,struct
from verify_T591_protected_consensus import cached
from verify_T596_fixed_exchange_debt import original
from verify_T565_long_endpoints import graph
from verify_T537_sibling_components import evaluate
class Fixed:
 def __init__(self,g):
  self.g=g; ix,_,self.B,o,p,_,Q,s,r,w,E,_=g;self.n=len(o);ids={int(a):i+1 for i,a in enumerate(ix)};self.dag={(ids[a],ids[b])for a,b in E}
  self.lo=[0]+[int(w[a,0])for a in ix];self.hi=[0]+[int(w[a,1])for a in ix]
  self.o=[0]+[int(o[a])for a in ix];self.p=[0]+[int(p[a])for a in ix];self.Q=int(Q.sum());self.base=self.Q+100000*(self.n-1)
  self.S=[[0]*(self.n+1)]+[[0]+list(map(int,s[a,ix]))for a in ix];self.R=[[0]*(self.n+1)]+[[0]+list(map(int,r[a,ix]))for a in ix]
 def path(self,P,H,rule):
  n=self.n;cur=list(P);rank=[0]*(n+1)
  for i,x in enumerate(H):rank[x]=i
  rnd=stale=0;ans=[]
  while stale<2:
   if rule<2:seq=range((rnd+rule)%2,n-1,2)
   elif rule==2 or(rule==4 and rnd%2==0):seq=range(n-1)
   else:seq=range(n-2,-1,-1)
   used=0
   for i in seq:
    a,b=cur[i],cur[i+1]
    if rank[a]>rank[b]and self.hi[a]>i and self.lo[b]<=i:
     cur[i],cur[i+1]=b,a;ans.append(i);used+=1
   stale=0 if used else stale+1;rnd+=1
  return ans if tuple(cur)==tuple(H)else None
 def certify(self,P,H,ops):
  # Replay from a fresh copy, applying actual true constraints at every state.
  g=self.g;pe,he=evaluate(g,P),evaluate(g,H);assert pe[3:6]==he[3:6]==(0,0,0)
  C,T,E=pe[:3];n=self.n;B=self.B;cur=[0]+list(P)+[0];hiC=C;minraw=maxraw=pe[-1];index={v:i for i,v in enumerate(H)}
  inv=sum(index[x]>index[y]for j,x in enumerate(P)for y in P[j+1:]);assert len(ops)==inv
  for i in ops:
   left,a,b,right=cur[i:i+4];assert index[a]>index[b]and(a,b)not in self.dag
   assert self.lo[b]<=i<=self.hi[b]and self.lo[a]<=i+1<=self.hi[a]
   C+=self.o[b]*self.p[a]-self.o[a]*self.p[b];assert C<=B;hiC=max(hiC,C)
   S,R=self.S,self.R
   T+=S[left][b]+S[b][a]+S[a][right]-S[left][a]-S[a][b]-S[b][right]
   E+=R[left][b]+R[b][a]+R[a][right]-R[left][a]-R[a][b]-R[b][right]
   cur[i+1],cur[i+2]=b,a
   raw=100*T/self.base*math.exp(-C/B-E/500000);minraw=min(minraw,raw);maxraw=max(maxraw,raw)
  assert (C,T,E)==he[:3]and tuple(cur[1:-1])==tuple(H)
  return len(ops),hiC,minraw,maxraw,hashlib.sha256(struct.pack('<'+'H'*len(ops),*ops)).hexdigest()
def find(f,a,b):
 for rule in range(5):
  for k,(p,q)in enumerate(((a,b),(b,a))):
   ops=f.path(p,q,rule)
   if ops is not None:return rule,k,f.certify(p,q,ops)
 return None
def run(T,D,receipts=False):
 stats={};lines=[];nr=nsum=0;mx=0;bounds=[];klass=collections.Counter();two_extra=[]
 for key,old in sorted(D.items()):
  a0=next(t for t in T if t['case']==key);n=len(a0['root']);g=graph(key[5:-len(str(n))],n);assert g[-1]==a0['input']
  f=Fixed(g);W=sorted(set(map(tuple,old)));c=collections.Counter()
  for (i,a),(j,b)in itertools.combinations(enumerate(W,1),2):
   c['all']+=1;pid=(key,i,j)
   if key=='dev3-mix500'and set(a[:361])!=set(b[:361]):
    assert a[361]==b[361]==60 and f.lo[60]==f.hi[60]==361;c['wall']+=1
    ii=','.join(map(str,sorted(set(a[:361])-set(b[:361]))));jj=','.join(map(str,sorted(set(b[:361])-set(a[:361]))));lines.append('\t'.join(map(str,(*pid,'W',ii,jj))));continue
   z=find(f,a,b);assert z is not None
   rule,rev,(nn,hiC,mn,ma,md)=z
   c['yes']+=1;nr+=1;nsum+=nn;mx=max(mx,nn);klass[rule]+=1;bounds.append((g[2]-hiC)/g[2]);lines.append('\t'.join(map(str,(*pid,'Y',rule,rev,nn,hiC,('%.8f'%mn),md))))
   if rule:two_extra.append((pid,rule,rev,nn))
  stats[key]=dict(c)
  if key=='dev3-mix500':
   P=tuple(a0['root']);H=next(w for w in W if abs(evaluate(g,w)[-1]-34.65714191216592)<1e-10);U=tuple(363 if x==287 else 287 if x==363 else x for x in H)
   assert set(P[:361])==set(U[:361]);ops=f.path(P,U,0);assert ops is not None;ex=f.certify(P,U,ops);assert ex[0]==623;print('true 623-adjacent setup P→U, then 287/363 can cross profitably',ex, evaluate(g,U)[-1],evaluate(g,H)[-1])
 assert sum(c['all']for c in stats.values())==244 and nr==173 and stats['dev3-mix500']['wall']==71 and klass[0]==171
 print('graph-specific inventories',stats);print('173 explicit shortest paths / 71 absolute pinned walls; total logged swaps, max per path, smallest true budget fractional margin',nsum,mx,min(bounds))
 print('which cases needed another standard swap-scan after both first parity sweeps',two_extra,'witness rule counts',dict(klass))
 print('digest of 244 reproduction rows, UTF-8 and final LF',hashlib.sha256(('\n'.join(lines)+'\n').encode()).hexdigest())
 if receipts:print('BEGIN RECEIPTS\n'+'\n'.join(lines)+'\nEND RECEIPTS')
 return lines
if __name__=='__main__':
 a=[s for s in sys.argv[1:]if s!='--receipts'];run(*(cached(a[1])if a[0]=='--cache'else original(a)),'--receipts'in sys.argv)

~~~~
<!-- END_EXACT_SOURCE -->
