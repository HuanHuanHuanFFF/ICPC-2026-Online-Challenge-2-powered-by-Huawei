import sys,subprocess,math,hashlib,json,heapq
from pathlib import Path
from collections import defaultdict
from fractions import Fraction as F
here=Path(__file__).resolve().parent;sys.path[:0]=[str(here.parent),str(here.parent/'switches'),str(here.parent/'component-controls')]
from switch import MP,TP,make,flips,DSU,rsort,realizer,topo,word,sha
from controls import prices,model,terms,endpoint_order
from valley import DEL,reconstruct
from coder import predict
from episodes import Episodes
from audit import collect
NAMES=('canonical_U','canonical_T','widest_U','near4_U','widest_T','near4_T')
class Chart:
 def __init__(self,d,orig,T,name):
  self.name=name;self.rev=name.endswith('_T');self.U,self.T=(T,orig)if self.rev else(orig,T);U,V=self.U,self.T;N=d.n;cap=d.B
  if name.startswith('canonical'):
   self.tab=make(d,U,V);self.scan_count=None
  else:
   mode=0 if name.startswith('widest')else 4;words=f'{N} {mode}\n'+' '.join(map(str,U))+'\n'+' '.join(map(str,V))+'\n'+' '.join(f'{v[1]} {v[2]}'for v in d.items)+'\n';res=subprocess.run(['/tmp/cfpr-atlas-routes'],capture_output=True,input=words.encode(),check=True);raw=[tuple(map(int,l.split()))for l in res.stdout.splitlines()];steps,self.scan_count=map(int,res.stderr.split());assert steps==len(raw);ep0=Episodes(U,raw);left=topo(ep0.parents,[e[0]for e in raw]);right=topo(ep0.parents,[-e[0]for e in raw]);E=[raw[v]for v in left];ep=Episodes(U,E);ix={v:j for j,v in enumerate(left)};rd=[ix[i]for i in right];rt=[0]*len(E)
   for j,i in enumerate(rd):rt[i]=j
   j0=d.judge(word(U));st=terms(j0);self.bu=st[0]+sum(max(0,e[4])for e in E);self.trusted=self.bu<=cap
   if not self.trusted:self.tab=(ep,rt,None,None,st);return
   A=collect(d,U,ep,list(range(len(E))));B=collect(d,U,ep,rd);self.tab=ep,rt,A,B,st
  ep,rt,A,B,st=self.tab;self.bu=st[0]+sum(max(0,e[4])for e in ep.e);self.trusted=self.bu<=cap;assert self.trusted;self.ep=ep;self.rt=rt;self.mod=model(d.n,self.tab);self.labels=flips(U,V,ep)
  # Corpus fidelity: reconstruct several interior full physical schedules from just the two trace prices.
  xs=list(range(ep.N));ys=sorted(xs,key=rt.__getitem__);mks={(0,0),(1,3),(2,2),(3,1),(4,4)}
  self.auditN=0
  for a,b in mks:
   ia=sum(1<<i for i in xs[:a*ep.N//4]);ib=sum(1<<i for i in ys[:b*ep.N//4])
   for I in {ia&ib,ia|ib}:
    J=d.judge(word(ep.lift(I)));assert J['valid']and terms(J)==predict(I,ep.e,self.mod,st);self.auditN+=1
  src=d.judge(word(orig));tar=d.judge(word(T));s0,s1=terms(src),terms(tar);order,_=endpoint_order(s0,s1,cap,'GCR');w=src if order<=0 else tar;self.weak=w['score'];self.g=w['quality_milli'];self.den=500000*cap*self.g
  self.rows=prices(d.n,rt,self.mod,ep.e,cap,self.g,'GCR');h=lambda s:cap*(500000*s[1]-self.g*s[2])-500000*self.g*s[0];self.h0=h(terms(w))-h(st)
  self.margins=[self.h0-r[2]for r in self.rows];self.extrema=[]
  for seq,re in ((xs,A),(ys,B)):
   c,s,r=st;low=d.judge(word(U))['score']
   for e in seq:
    c+=ep.e[e][4];s+=re[e][0];r+=re[e][1];low=min(low,100*s/(d.Q+100000*(d.n-1))*math.exp(-c/cap-r/500000))
   self.extrema.append(low);assert(c,s,r)==terms(d.judge(word(V)))
 def oriented_edges(self):
  for b,pa in enumerate(self.ep.parents):
   for a in pa:yield(b,a)if self.rev else(a,b)
def pair(a,b,keys):
 n=a.ep.N;assert n==b.ep.N;u=DSU(2*n)
 for k in keys:u.join(a.labels[k],n+b.labels[k])
 roots=sorted({u.find(i)for i in range(2*n)});ids={x:i for i,x in enumerate(roots)};z=[ids[u.find(i)]for i in range(2*n)];es=set()
 for j,c in enumerate((a,b)):
  for v,w in c.oriented_edges():
   i=z[n*j+v];h=z[n*j+w]
   if i!=h:es.add((i,h))
 sc,K=rsort(len(roots),es);gr=[sc[x]for x in z];aa=[[]for _ in range(K)];bb=[[]for _ in range(K)];ps=[set()for _ in range(K)]
 for i in range(n):aa[gr[i]].append(i);bb[gr[n+i]].append(i)
 for i,h in es:
  if sc[i]!=sc[h]:ps[sc[h]].add(sc[i])
 D=realizer(ps,aa);assert all(len(s)==len(t)for s,t in zip(aa,bb));return [gr[a.labels[k]]for k in keys],dict(components=K,common_words=str(D['total']),largest=max(map(len,aa),default=0))
def info(cat,keys,tags,domain,delta=DEL):
 z=len(cat);K=max(tags,default=-1)+1;G=[set()for _ in range(K)];N=cat[0].ep.N;weak=cat[0].weak;den=cat[0].den;assert all(c.den==den for c in cat)
 for u,c in zip(keys,tags):G[c].add(u)
 if N==0:return dict(charts=z,exact_inseparable_groups=0,weak=weak,guaranteed_drop=0)
 pools=[];degree=[]
 for c in cat:
  ll=[{c.labels[p]for p in g}for g in G];dd=[0]*N
  for s in ll:
   for e in s:dd[e]+=1
  assert min(dd)>=1 and max(dd)<=2*domain-1;pools.append(ll);degree.append(dd)
 per=[];measured=[];width=[[0]*4 for _ in delta]
 for i,gp in enumerate(G):
  eps=[];ca=[];numbers=[];by=[]
  for j,c in enumerate(cat):
   es=pools[j][i];e=max(es,key=lambda e:(c.margins[e],-e));eps.append(e);ca.append(c.margins[e]);numbers.append(len(es));ai=[]
   for h in delta:
    did=lambda x:(c.h0-x)*h.denominator>h.numerator*den;u=[0]*4
    for e0 in es:
     row=c.rows[e0];mi,p,q=row[2:5];mult=4096//degree[j][e0]
     if c.rev:p,q=q,p
     u[0]+=mult*did(p);u[1]+=mult*did(q);u[2]+=mult*did(mi);u[3]+=mult*did(max(p,q))
    ai.append(u)
   by.append(ai)
  for f in range(len(delta)):
   for k in range(4):width[f][k]+=min(a[f][k]for a in by)
  per.append((min(ca),min(numbers),len(gp),i,eps,ca,numbers));measured.append(min(numbers))
 h=max(per,key=lambda v:(v[0],v[1],v[2],-v[3]));gm=max(per,key=lambda v:(v[1],v[2],v[0],-v[3]));key0=max(keys,key=lambda p:min(c.margins[c.labels[p]]for c in cat));one=min(c.margins[c.labels[key0]]for c in cat);assert h[0]>=one
 def piece(a):
  marg,st,inv,i,ev,sc,nn=a;p=sorted(G[i]);jobs=lambda u:list(divmod(u,domain+1));return dict(group=i,native_step_counts=nn,least_steps=st,physical_pairs=inv,example_pairs=[jobs(v)for v in p[:5]],fingerprint=hashlib.sha256(','.join(map(str,p)).encode()).hexdigest(),gate_event_ids=ev,gate_margins=list(map(str,sc)),margin=str(marg))
 def ceil(n,d):return(n+d-1)//d
 v=[]
 for f,(a,b,l,k)in enumerate(width):v.append(dict(log_tolerance=str(delta[f]),necessary_low_states=max(ceil(a,4096),ceil(b,4096),ceil(l+k,8192)),integer_charges=[a,b,l,k]))
 return dict(charts=z,weak=weak,denom=str(den),exact_inseparable_groups=K,most_uncuttable=piece(gm),strongest_barrier=piece(h),guaranteed_drop=weak*-math.expm1(-max(0,h[0])/den),single_inversion_pair_guaranteed_drop=weak*-math.expm1(-max(0,one)/den),single_best_job_pair=list(divmod(key0,domain+1)),widths=v,source_route_achievable_worst=max(max(c.extrema)for c in cat),max_groups_in_single_event_by_chart=[max(a)for a in degree],negative_entire_atlas_wide=all(c.trusted for c in cat))
def evaluate(d,U,T):
 cs=[Chart(d,U,T,n)for n in NAMES];trust=all(c.trusted for c in cs)
 if not trust:return dict(N=cs[0].ep.N,all_fee_trusted=False,unproved=[c.name for c in cs if not c.trusted],Cmax=[c.bu for c in cs])
 keys=sorted(cs[0].labels);assert all(c.labels.keys()==cs[0].labels.keys()for c in cs);tags=[0]*len(keys);pairs=[];out=[];seen=[]
 for j in range(1,len(cs)):
  for i in range(j):
   f,S=pair(cs[i],cs[j],keys);pairs.append(dict(a=i,b=j,**S));memo={};tags=[memo.setdefault((a,b),len(memo))for a,b in zip(tags,f)]
  out.append(info(cs[:j+1],keys,tags,d.n))
 for a,b in zip(out,out[1:]):
  if keys:assert int(a['strongest_barrier']['margin'])>=int(b['strongest_barrier']['margin'])and a['guaranteed_drop']+1e-8>=b['guaranteed_drop'] and a['most_uncuttable']['least_steps']>=b['most_uncuttable']['least_steps']
 return dict(N=cs[0].ep.N,all_fee_trusted=True,keys=len(keys),charts=[dict(name=c.name,standalone_bound_C=c.bu,extreme_path_minima=c.extrema,true_receipt_audits=c.auditN,choices_scanned=c.scan_count)for c in cs],interfaces=pairs,layers=out)
