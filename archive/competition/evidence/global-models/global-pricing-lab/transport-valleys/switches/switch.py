"""Trace intersection on the same already-known permutation endpoints; original words, not score equality."""
from pathlib import Path
import sys,heapq,hashlib,math
from fractions import Fraction as F
here=Path(__file__).resolve().parent;sys.path.insert(0,str(here.parent));from valley import TP,MP,P,DEL,run as oneval
sys.path[:0]=[str(TP),str(MP),str(MP/'branch-payoff')];from audit import collect
from transport import run
from episodes import Episodes
from driver import word,sha
class DSU:
 def __init__(self,n):self.p=list(range(n));self.sz=[1]*n
 def find(self,a):
  while self.p[a]!=a:self.p[a]=self.p[self.p[a]];a=self.p[a]
  return a
 def join(self,a,b):
  a=self.find(a);b=self.find(b)
  if a!=b:
   if self.sz[a]<self.sz[b]:a,b=b,a
   self.p[b]=a;self.sz[a]+=self.sz[b]
def rsort(n,edges):
 """Iterative exact SCC using two DFS sweeps, even if a natural endpoint gives a long chain."""
 adj=[[]for _ in range(n)];rev=[[]for _ in range(n)]
 for a,b in edges:adj[a].append(b);rev[b].append(a)
 seen=[False]*n;out=[]
 for root in range(n):
  if seen[root]:continue
  q=[(root,0)];seen[root]=True
  while q:
   x,i=q[-1]
   if i==len(adj[x]):out.append(x);q.pop();continue
   y=adj[x][i];q[-1]=(x,i+1)
   if not seen[y]:seen[y]=True;q.append((y,0))
 scc=[-1]*n;sz=0
 for r in reversed(out):
  if scc[r]>=0:continue
  scc[r]=sz;q=[r]
  for a in q:
   for b in rev[a]:
    if scc[b]<0:scc[b]=sz;q.append(b)
  sz+=1
 return scc,sz
def flips(U,T,ep):
 W=list(U);n=len(W);mp={}
 def code(x,y):return min(x,y)*(n+1)+max(x,y)
 for e,(i,j,x,y,dc)in enumerate(ep.e):
  assert(W[i],W[j])==(x,y);pairs=[code(x,y)]
  for z in W[i+1:j]:pairs.extend((code(x,z),code(y,z)))
  for lab in pairs:assert lab not in mp;mp[lab]=e
  W[i],W[j]=W[j],W[i]
 assert tuple(W)==tuple(T);return mp
def topo(ps,key):
 n=len(ps);ss=[[]for _ in range(n)];df=list(map(len,ps))
 for b,pp in enumerate(ps):
  for a in pp:ss[a].append(b)
 heap=[(key[a],a)for a in range(n)if not df[a]];heapq.heapify(heap);out=[]
 while heap:
  _,a=heapq.heappop(heap);out.append(a)
  for b in ss[a]:
   df[b]-=1
   if not df[b]:heapq.heappush(heap,(key[b],b))
 assert len(out)==n;return out
def realizer(ps,AA):
 k=[min(c)for c in AA];L=topo(ps,k);R=topo(ps,[-v for v in k]);idx={e:i for i,e in enumerate(R)};anc=[0]*len(ps);tr=0;ft=[0]*(len(ps)+1)
 def get(x):
  v=0
  while x:v+=ft[x];x-=x&-x
  return v
 levels=[];h=[0]*len(ps)
 for a in L:
  p=1<<a
  for b in ps[a]:p|=anc[b]
  anc[a]=p;h[a]=1+max([h[b]for b in ps[a]]or[0]);tr+=p.bit_count()-1
  t=len(ps)-idx[a];z=1+get(t-1)
  while t<=len(ps):ft[t]+=z;t+=t&-t
 # Independent bitset comparison for all component pairs to validate realizer, not just a count.
 earlier=0;Rpref=[0]
 for b in R:Rpref.append(Rpref[-1]|1<<b)
 for a in L:
  earlier|=1<<a;assert anc[a]==earlier&Rpref[idx[a]+1]
 return dict(L=L,R=R,a=anc,total=1+get(len(ps)),comparables=tr,height=max(h,default=0))
def meet(U,T,ep,fp):
 N=ep.N;assert fp.N==N;A=flips(U,T,ep);B=flips(T,U,fp);assert A.keys()==B.keys();D=DSU(2*N)
 for j,a in A.items():D.join(a,N+B[j])
 ids=sorted({D.find(a)for a in range(2*N)});ci={c:i for i,c in enumerate(ids)};base=[ci[D.find(a)]for a in range(2*N)]
 arcs={(base[a],base[b])for b,ps in enumerate(ep.parents)for a in ps if base[a]!=base[b]};arcs.update((base[N+b],base[N+a])for b,ps in enumerate(fp.parents)for a in ps if base[N+a]!=base[N+b])
 scc,k=rsort(len(ids),arcs);v=[scc[g]for g in base];AA=[[]for _ in range(k)];BB=[[]for _ in range(k)];ps=[set()for _ in range(k)]
 for i in range(N):AA[v[i]].append(i);BB[v[N+i]].append(i)
 for a,b in arcs:
  if scc[a]!=scc[b]:ps[scc[b]].add(scc[a])
 H=realizer(ps,AA);assert len(AA)==len(BB)and all(len(a)==len(b)>0 for a,b in zip(AA,BB));tot=len(A)
 return dict(AA=AA,BB=BB,tag=v,pa=ps,H=H,initial_components=len(ids),inversion_pairs=tot)
def make(d,U,T):
 _,E=run(d,U,T,'left',True);_,ET=run(d,U,T,'right',True);ep=Episodes(U,E);ix={v:i for i,v in enumerate(E)};L=list(range(len(E)));R=[ix[z]for z in ET];rt=[0]*len(E)
 for i,e in enumerate(R):rt[e]=i
 A=collect(d,U,ep,L);B=collect(d,U,ep,R);j=d.judge(word(U));st=tuple(j[q]for q in('cost','quality_milli','risk_milli'));assert st[0]+sum(max(e[4],0)for e in E)<=d.B
 return ep,rt,A,B,st
def subset(M,c,ep,fp):
 H=M['H'];p=H['a'][c];a=b=0
 for j,aa in enumerate(M['AA']):
  if p>>j&1:
   for i in aa:a|=1<<i
   for i in M['BB'][j]:b|=1<<i
 mask=(1<<ep.N)-1;wa=ep.lift(a);wb=fp.lift(mask^b);assert wa==wb
 for i in M['AA'][c]:a^=1<<i
 for i in M['BB'][c]:b^=1<<i
 wa0=ep.lift(a);wb0=fp.lift(mask^b);assert wa0==wb0;return[sha(word(wa0)),sha(word(wa))]
def audit(d,U,T,AM,BM,brute=False):
 ea,ta,aa,ba,sa=AM;eb,tb,ab,bb,sb=BM;M=meet(U,T,ea,eb);N=ea.N;H=M['H'];ca,ra=oneval(d,U,T,ea,ea.e,ta,aa,ba,sa);cb,rb=oneval(d,T,U,eb,eb.e,tb,ab,bb,sb);weak=ca['weak'];assert abs(weak-cb['weak'])<1e-9
 if not N:return dict(N=0,components=0,common_words='1',original_ends=ca['raw_ends']),M
 den=int(ca['denominator']);assert den==int(cb['denominator']);ha=int(ca['source_tangent_at_weak']);hb=int(cb['source_tangent_at_weak']);comp=[];widths=[];separate=[ca['certified_drop'],cb['certified_drop']]
 for i,(a,b)in enumerate(zip(M['AA'],M['BB'])):
  eda=max(a,key=lambda p:ha-ra[p][2]);edb=max(b,key=lambda p:hb-rb[p][2]);va=ha-ra[eda][2];vb=hb-rb[edb][2];comp.append(dict(i=i,count=len(a),a=eda,b=edb,marginA=str(va),marginB=str(vb),robust=str(min(va,vb))))
 win=max(range(len(comp)),key=lambda i:int(comp[i]['robust']));D=max(0,int(comp[win]['robust']));maxgroup=max(range(len(comp)),key=lambda i:comp[i]['count']);cuts=set([win,maxgroup,0,len(comp)//2,len(comp)-1]);wits={str(i):subset(M,i,ea,eb)for i in sorted(cuts)}
 for h in DEL:
  all0=[0]*4;alt=[0]*2
  for a,b in zip(M['AA'],M['BB']):
   z=[]
   for ids,rows,sh,rev in [(a,ra,ha,False),(b,rb,hb,True)]:
    bad=lambda v:(sh-v)*h.denominator>h.numerator*den;nm=[0,0,0,0]
    for e in ids:
     m,p,q=rows[e][2:5]
     if rev:p,q=q,p
     nm[0]+=bad(p);nm[1]+=bad(q);nm[2]+=bad(m);nm[3]+=bad(max(p,q))
    z.append(nm)
   for j in range(4):all0[j]+=min(t[j]for t in z)
  a,b,c,e=all0;L=max(a,b,(c+e+1)//2);widths.append(dict(log=str(h),necessary_before=a,necessary_after=b,either=c,both=e,at_least=L))
 return dict(N=N,weak=weak,original_ends=ca['raw_ends'],given_path_min_lower=max(ca['achieved_path_min'],cb['achieved_path_min']),A_B_separate_drop=separate,indiscriminate_switch_drop=weak*(-math.expm1(-D/den)),den=str(den),robust_integer=str(D),critical_component=comp[win],biggest_no_switch_steps=comp[maxgroup]['count'],inversion_pairs=M['inversion_pairs'],initial_incidence_group_count=M['initial_components'],components=len(comp),quotient_height=H['height'],quotient_comparables=H['comparables'],common_words=str(H['total']),word_pair_examples=wits,widths=widths,group_event_sizes=sorted([s['count']for s in comp],reverse=True)),M
