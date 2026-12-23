"""Independent literal input/dual checker: stdlib, no generator, price-fitting or assignment solver."""
import gzip,struct,json,hashlib
from pathlib import Path
from itertools import permutations
from collections import deque,Counter
get=lambda f:json.loads(Path(f).read_text())
raw=gzip.decompress(Path('binding-doors-native-500.in.gz').read_bytes());S=iter(raw.decode().splitlines());n,L,B=map(int,next(S).split());data=[tuple(map(int,next(S).split()))for _ in range(n)]
for i in range(2*n):assert len(next(S).split())==n
m=int(next(S));E=[tuple(int(q)-1 for q in next(S).split())for _ in range(m)];W=[tuple(int(q)-1 for q in next(S).split())for _ in range(n)];assert next(S,None)is None
p0=get('doors500.json');assert p0['raw_sha256']==hashlib.sha256(raw).hexdigest()and p0['hard_B']==B
Q,O,P,q=zip(*data);c0=sum(L*p+o*s for p,o,s in zip(P,O,q))
def native(word):
 o=0;c=c0
 for u in word:c+=o*P[u];o+=O[u]
 return c
def tightened(edges,w):
 out=[[]for _ in range(n)];ins=[[]for _ in range(n)]
 for a,b in edges:out[a].append(b);ins[b].append(a)
 deg=list(map(len,ins));xx=deque(i for i in range(n)if deg[i]==0);ss=[]
 while xx:
  u=xx.popleft();ss.append(u)
  for v in out[u]:
   deg[v]-=1
   if not deg[v]:xx.append(v)
 assert len(ss)==n
 left=[a for a,b in w];right=[b for a,b in w]
 for u in ss:
  if ins[u]:left[u]=max(left[u],1+max(left[v]for v in ins[u]))
 for u in reversed(ss):
  if out[u]:right[u]=min(right[u],min(right[v]for v in out[u])-1)
 return list(zip(left,right))
def legal(pi,edges,w):
 assert sorted(pi)==list(range(n));at={u:i for i,u in enumerate(pi)}
 assert all(a<=at[j]<=b for j,(a,b)in enumerate(w))and all(at[u]<at[v]for u,v in edges)
def force(w,pairs):
 z=list(w)
 for u,t in pairs:a,b=z[u];z[u]=max(a,t),min(t,b)
 return z
Bset=set(range(250,n));assert [(i,i+1)for i in range(250,n-1)]==sorted((u,v)for u,v in E if u in Bset and v in Bset)
Aset=set(range(250));edgesA=[(u,v)for u,v in E if u in Aset and v in Aset];bands=[];remaining=Aset.copy()
while remaining:
 f=sorted(remaining-{v for u,v in edgesA if u in remaining});assert f;bands.append(f);remaining-=set(f)
assert set(edgesA)=={(u,v)for s,t in zip(bands,bands[1:])for u in s for v in t}
x,y=p0['special_one_bit'];assert [s for s in bands if len({(O[u],P[u])for u in s})>1]==[[x,y]]
Ts={};es={};offset={};stat=Counter()
for b in (0,1):
 k=str(b);rr=gzip.decompress(Path('doors-mode-'+k+'-table-i64le.gz').read_bytes());assert hashlib.sha256(rr).hexdigest()==p0['table_index'][k]['uncompressed_sha256']
 T=[row for row in struct.iter_unpack('<'+str(n)+'q',rr)];assert len(T)==n and not any(any(row)for row in T[:250])
 A=[u for block in bands for u in(reversed(block)if block==[x,y]and b else block)];bb=sorted(Bset);e=E+([(y,x)]if b else[(x,y)])
 for j,u in enumerate(bb):
  o=p=0
  for i in range(251):
   assert T[u][j+i]-T[u][j]==P[u]*o-O[u]*p;stat['native_prefix_price_cells']+=1
   if i<250:o+=O[A[i]];p+=P[A[i]]
 for a,h in e:
  for t in range(n-1):assert T[a][t]-T[a][t+1]<=T[h][t]-T[h][t+1];stat['precedence_monge_inequalities']+=1
 k0=native(A+bb)-sum(T[u][t]for t,u in enumerate(A+bb));assert k0==p0['table_index'][k]['offset'];es[b]=e;Ts[b]=T;offset[b]=k0
def cd(b,e,w,pi,alpha,beta,value,alt=None):
 t=Ts[b];D=tightened(e,w);legal(pi,e,w);assert native(pi)==value==offset[b]+sum(alpha)+sum(beta);assert all(alpha[u]+beta[s]==t[u][s]for s,u in enumerate(pi));stat['matching_rows_tight']+=n
 for u,(a,z)in enumerate(D):
  for s in range(a,z+1):assert alpha[u]+beta[s]<=t[u][s];stat['dual_allowed_edges_checked']+=1
 if alt is not None:
  assert sorted(alt)==list(range(n))and all(D[u][0]<=s<=D[u][1]and alpha[u]+beta[s]==t[u][s]for s,u in enumerate(alt));at={u:i for i,u in enumerate(alt)}
  return sum(at[a]>at[h]for a,h in e)
for b in range(2):
 for key,d in p0['branch_results'][str(b)].items():
  assert d is not None;w=force(W,p0['preselected_by_physical_template_positions'][key])
  viol=cd(b,es[b],w,d['actual_word'],d['alpha'],d['beta'],d['true_min_C'],d['pre_uncross_primary_optimal_assignment'])
  assert viol==d['violated_native_arrows_in_adversarial_primary_tie'];stat['diagnostic_finite_duals']+=1
records=json.loads(gzip.decompress(Path('all-clock-price-duals.json.gz').read_bytes()));assert records['B']==B
ss=get('all-clock-price-summary.json');groups={}
for d in records['rows']:
 b=d['mode'];s=d['start'];ids=d['ids'];tag=d['word'];assert ids==ss[tag]['ids'];w=force(W,[(u,s+i)for i,u in enumerate(ids)]);D=tightened(es[b],w);key=(tag,b,s);assert key not in groups
 if 'C'in d:
  assert d['pi'][s:s+len(ids)]==ids;cd(b,es[b],w,d['pi'],d['alpha'],d['beta'],d['C']);stat['all_clock_finite_duals']+=1;groups[key]=d['C']
 elif d['obstruction']=='propagated-empty-row':
  assert any(a>z for a,z in D);stat['empty_propagation_certificates']+=1;groups[key]=None
 else:
  assert d['obstruction']=='interval-Hall';a,z,c=d['hall'];assert all(l<=r for l,r in D);assert c==sum(a<=l<=r<=z for l,r in D)>z-a+1;stat['overfull_interval_certificates']+=1;groups[key]=None
for tag,d in ss.items():
 ids=d['ids'];a=max(W[u][0]-i for i,u in enumerate(ids));z=min(W[u][1]-i for i,u in enumerate(ids));assert d['raw_candidate_interval']==[a,z]
 for s in range(a,z+1):
  row={str(b):groups[(tag,b,s)]for b in(0,1)if groups[(tag,b,s)]is not None};assert row==d['all_C_by_start'][str(s)]
j=get('common-block-six.json');ls=j['labels'];s=j['start'];fixed=set(ls);assert all(W[u][0]<=s<=s+2<=W[u][1]for u in ls);w=force(W,[(u,s+i)for i,u in enumerate(ls)])
for u,v in E:
 if u in fixed or v in fixed:
  assert not(u in fixed and v in fixed)
  if u in fixed:w[v]=max(w[v][0],s+3),w[v][1]
  else:w[u]=w[u][0],min(w[u][1],s-1)
pi=j['reference_word'];ref=j['reference_minimum_among_common_exteriors'];cd(0,es[0],w,pi,j['alpha'],j['beta'],ref);stat['common_exterior_reference_duals']+=1
x,y,z=ls;cs=[];delta=[]
for g in [(x,y,z),(y,z,x),(z,x,y),(x,z,y),(z,y,x),(y,x,z)]:
 c=pi[:s]+list(g)+pi[s+3:];legal(c,E,W);cs.append(native(c));delta.append(native(g)-native(ls));stat['true_hard_common_schedules']+=1
assert all(a-ref==h for a,h in zip(cs,delta))and cs==j['six_actual_C']and ref+max(delta)==max(cs)==j['certified_robust_minmax']<=B and sum(cs[:3])-sum(cs[3:])==j['three_vs_three_contrast']!=0
stat['full_native_jobs']=n;stat['largest_original_dag']=len(E);print(json.dumps(dict(stat),indent=1))
