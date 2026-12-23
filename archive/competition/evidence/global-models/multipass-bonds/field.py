from pathlib import Path
import itertools,random,sys,json,gzip,csv,hashlib,statistics,time
import numpy as np
from riffle import words,arrange,apply_passes
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def minimum(a,W):
 ix={x:i for i,x in enumerate(a)};n=len(a);cs=[(ix[w[0]],ix[w[-1]])for w in W];b=[0]*n
 for s,e in cs:b[s]+=1;b[e]-=1
 p=list(itertools.accumulate(b));z=max(p);uf=list(range(n))
 def f(x):
  while x!=uf[x]:uf[x]=uf[uf[x]];x=uf[x]
  return x
 for s,e in cs:uf[f(s)]=f(e)
 for i,y in enumerate(p):
  if y<z:uf[f(i)]=f((i+1)%n)
 plus=len({f(s)for s,e in cs})>1;inn=sum(ix[x]>ix[y]for w in W for x,y in itertools.pairwise(w));return inn+max(0,z+plus-1)
def info(g,W):
 owner={x:i for i,w in enumerate(W)for x in w};offset={x:j for w in W for j,x in enumerate(w)};pred=[set()for w in W];out=[set()for w in W];l=[];h=[]
 for w in W:
  lo=max(g.W[x][0]-1-j for j,x in enumerate(w));hi=min(g.W[x][1]-1-j for j,x in enumerate(w));l.append(lo);h.append(hi)
  if max(lo,0)>min(g.n-len(w),hi):return
 for x,y in g.D:
  i,j=owner[x],owner[y]
  if i==j:
   if offset[x]>=offset[y]:return
  else:pred[j].add(i);out[i].add(j)
 deg=list(map(len,pred));stack=[i for i,d in enumerate(deg)if not d];t=0
 while stack:
  x=stack.pop();t+=1
  for j in out[x]:
   l[j]=max(l[j],l[x]+len(W[x]));deg[j]-=1
   if not deg[j]:stack.append(j)
  if l[x]>h[x]:return
 return (pred,out,l,h)if t==len(W)else None
def decode(g,a,W,mode,topo,price):
 pr,su,l,h=topo;deg=list(map(len,pr));ready={i for i,d in enumerate(deg)if not d};ix={x:i for i,x in enumerate(a)};word=[];t=0;folds=0;last=-1
 # EDF of blocks is heuristic; this is not a decision procedure for arbitrary nonunit blocks.
 while ready:
  valid=[i for i in ready if l[i]<=t<=h[i]]
  if not valid or any(t>h[i]for i in ready):return
  spare=min(h[i]-t for i in valid);safe=[i for i in valid if len(W[i])<=spare or h[i]-t==spare];valid=safe or valid
  def key(i):
   x=W[i][0];old=ix[x];rev=last!=-1 and ix[last]>old
   if mode==0:return(h[i],old,i)
   if mode==1:return(max(0,12-(h[i]-t))*(-1),rev,old,i)
   if mode==2:return(max(0,15-(h[i]-t))*(-1),abs(ix[x]-t),i)
   score=0 if last<0 else price[last*g.n+x]
   return(max(0,15-(h[i]-t))*(-1),-score,abs(ix[x]-t),i)
  i=min(valid,key=key);ready.remove(i);word.extend(W[i]);t+=len(W[i]);last=W[i][-1]
  for j in su[i]:
   deg[j]-=1
   if not deg[j]:ready.add(j)
 return word if t==g.n else None
def digest(q):return hashlib.sha256(q.encode()).hexdigest()
def panel(g,a,base,name,source,held,label):
 ix={x:i for i,x in enumerate(a)};n=g.n;X=g.Q+base['G_milli'];price=np.frombuffer(g.S,dtype=np.uint32).astype(np.int64)*500000-X*np.frombuffer(g.R,dtype=np.uint16).astype(np.int64);p0=np.zeros(n+1,dtype='int64');pt=np.zeros(n+1,dtype='int64')
 for x,y in itertools.pairwise(a):p0[x]=pt[y]=price[x*n+y]
 gains=2*price.reshape(n,n)-p0[:n,None]-pt[None,:n];order=np.argsort(-gains.ravel(),kind='stable').tolist();raw=[];solutions=[]
 def met(target,E,tag,cap,dct):
  W=words(a,E);m=arrange(a,W);assert m['desc']==minimum(a,W);uncon=m['order'];dc=dict(graph=name,source=source,selection=tag,cap=cap,wanted=target,accepted=len(E),**{k:v for k,v in m.items()if k not in ('word_order','order')},**dct)
  if tag=='held-absent':
   dc.update(held=label,phase='AFTER finding source-only design');return dc
  # Real checker calls on construction independent of later-reference edges, even for failed cases.
  top=info(g,W);assert top is not None
  candidates=[('minwrap',uncon),('minwrap-alt',arrange(a,W,True)['order'])]+[('topo'+str(i),decode(g,a,W,i,top,price))for i in range(4)]
  for key,q in candidates:
   if q is None:r=dict(legal=False,reason='greedy-no-ready',score='0')
   else:
    assert set(E)<=set(itertools.pairwise(q));s=' '.join(str(x+1)for x in q)+'\n';r=g.judge(s.encode());r['order_sha256']=digest(s);r['actual_desc']=sum(ix[x]>ix[y]for x,y in itertools.pairwise(q))
    if r['legal']:solutions.append(dict(selection=tag,cap=cap,wanted=target,method=key,word=s.strip(),base=base['score'],score=r['score']))
   for k in ['legal','reason','score','C','actual_desc','order_sha256']:
    if k in r:dc[key+'_'+k]=r[k]
  return dc
 # Each cap is a heuristic precondition, not a proof no equally sized attainable market exists.
 for cap in [-1,1,3,7]:
  E=[];prev={};succ={};reject=dict(cycle_or_port=0,bad_contract=0,excess_desc=0,scanned=0)
  for k in order[:4000]:
   x,y=divmod(k,n);reject['scanned']+=1
   if x==y or x in succ or y in prev or ix[y]==ix[x]+1:reject['cycle_or_port']+=1;continue
   C=E+[(x,y)];W=words(a,C)
   if not W:reject['cycle_or_port']+=1;continue
   if cap>=0 and minimum(a,W)>cap:reject['excess_desc']+=1;continue
   if not info(g,W):reject['bad_contract']+=1;continue
   succ[x]=y;prev[y]=x;E=C
   if len(E)in [2,4,8,16,32,64]:raw.append(met(len(E),E,'blind',cap,dict(reject)))
   if len(E)==64:break
  if len(E)not in [2,4,8,16,32,64]:raw.append(met(64,E,'blind-partial',cap,dict(reject)))
 # Read held only for post-hoc representation arm; make this separation explicit and never use it to re-rank blind menus.
 if held is not None:
  arr=set(itertools.pairwise(a));ee=[(u,v)for u,v in itertools.pairwise(held)if(u,v)not in arr];rng=random.Random(int(digest(name+source+label+'v1')[:12],16));rng.shuffle(ee)
  for q in [2,4,8,16,32,64,128,len(ee)]:raw.append(met(q,ee[:q],'held-absent',-1,{}))
 return raw,solutions
def main():
 I=Path(sys.argv[1]);root=H/'field';root.mkdir(exist_ok=True)
 for c in json.loads((V/'dev-manifest.json').read_text())['cases']:
  name=c['id'];out=root/(name+'.json.gz')
  if out.exists():continue
  ip=I/(name+'.in');g=Instance.read(ip);s=V/'runs/native-gale-dev'/name
  old=s/'b0-native.out';a=[int(z)-1 for z in old.read_bytes().split()];nextp=s/'b0-seedA.out';h=[int(z)-1 for z in nextp.read_bytes().split()];base=g.judge(old,True);assert base['legal']and g.judge(nextp)['legal'];rows,solutions=panel(g,a,base,name,'b0-native',h,'b0-seedA')
  out.write_bytes(gzip.compress(json.dumps(dict(input=c['sha256'],parent=base['order_sha256'],held=g.judge(nextp)['order_sha256'],source=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),rows=rows,legal=solutions),separators=(',',':')).encode(),mtime=0));print(name,len(rows),len(solutions),flush=True)
if __name__=='__main__':main()
