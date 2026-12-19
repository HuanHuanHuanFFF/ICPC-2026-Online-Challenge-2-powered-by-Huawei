"""A second integral maximum flow (recursive blocking paths) and an independently validated
sparse dual of true word rent. Every original arc and all 500 labels are checked from raw bytes."""
from pathlib import Path
from collections import defaultdict
from math import exp
from hashlib import sha256
import json,gzip,sys
D=Path(__file__).resolve().parent
def generate_raw():
 from word500 import data
 n,W,O,p,q,L,E=data();j=json.loads((D/'native-triangle-500.json').read_text());B=j['B'];e=tuple(W)
 raw='\n'.join([f'{n} {L} {B}']+[f'1 {a} {b} {c}' for a,b,c in zip(O,p,q)]+[' '.join('0' if u==v else '100' if (u,v)==e else '1'for v in range(n))for u in range(n)]+[' '.join(['0.000']*n)for _ in range(n)]+[str(len(E))]+[f'{u+1} {v+1}'for u,v in E]+['1 '+str(n)]*n)+'\n'
 (D/'triangle-500.in.gz').write_bytes(gzip.compress(raw.encode(),mtime=0))
def parser():
 b=(D/'triangle-500.in.gz').read_bytes();raw=gzip.decompress(b);it=iter(raw.splitlines());n,L,B=map(int,next(it).split());V=[tuple(map(int,next(it).split()))for _ in range(n)];G=[tuple(map(int,next(it).split()))for _ in range(n)];R=[next(it).split()for _ in range(n)];E=[tuple(int(x)-1 for x in next(it).split())for _ in range(int(next(it)))];w=[tuple(int(x)-1 for x in next(it).split())for _ in range(n)];assert next(it,None)is None
 return V,G,R,E,w,L,B,dict(raw_sha=sha256(raw).hexdigest(),gzip_sha=sha256(b).hexdigest(),raw_bytes=len(raw),gzip_bytes=len(b))
def second_flow(N,C,s,t):
 A=[[] for _ in range(N)];ref={}
 for (u,v),w in C.items():
  if not w:continue
  a=[v,w,len(A[v])];b=[u,0,len(A[u])];A[u].append(a);A[v].append(b);ref[u,v]=a
 total=0
 while True:
  lev=[-1]*N;lev[s]=0;dq=[s]
  for u in dq:
   for v,cap,j in A[u]:
    if cap and lev[v]<0:lev[v]=lev[u]+1;dq.append(v)
  if lev[t]<0:break
  cur=[0]*N
  def push(u,bot):
   if u==t:return bot
   while cur[u]<len(A[u]):
    a=A[u][cur[u]];v,cap,j=a
    if cap and lev[v]==lev[u]+1:
     f=push(v,min(bot,cap))
     if f:a[1]-=f;A[v][j][1]+=f;return f
    cur[u]+=1
   return 0
  while True:
   f=push(s,10**80)
   if not f:break
   total+=f
 return [(u,v,C[u,v]-a[1])for (u,v),a in ref.items()if C[u,v]-a[1]],set(dq),total
def audit(emit):
 from word_flow import WordFlow
 if emit:generate_raw()
 V,G,R,E,w,L,B,out=parser();n=len(V);W=[498,499];assert all(t==(0,n-1)for t in w)
 O=[a[1]for a in V];p=[a[2]for a in V];q=[a[3]for a in V];F=WordFlow.native(O,p,q,L,E);z=F.solve(W,with_graph=True);N,s,t,H,edges=z['cut_problem'];C=defaultdict(int)
 for u,v,c in edges:C[u,v]+=c
 if emit:
  flo,cut,val=second_flow(N,C,s,t);data=json.dumps(dict(flow=flo,cut=sorted(cut),value=val),separators=(',',':')).encode();(D/'triangle-maxflow.json.gz').write_bytes(gzip.compress(data,mtime=0))
 b=(D/'triangle-maxflow.json.gz').read_bytes();cert=json.loads(gzip.decompress(b));cut=set(cert['cut']);assert s in cut and t not in cut;balance=[0]*N;seen=set()
 for a,b0,f in cert['flow']:
  assert (a,b0)not in seen and 0<f<=C[a,b0];seen.add((a,b0));balance[a]-=f;balance[b0]+=f
 val=sum(c for (a,b0),c in C.items()if a in cut and b0 not in cut);assert val==-balance[s]==balance[t]==cert['value'] and not any(x for i,x in enumerate(balance)if i not in(s,t))
 J=json.loads((D/'native-triangle-500.json').read_text());pi=J['all_real_original_word'];pos={v:i for i,v in enumerate(pi)};assert len(pi)==n==len(pos) and all(pos[a]<pos[b]for a,b in E) and pos[W[1]]==pos[W[0]]+1;C0=0;cur=L
 for v in pi:C0+=p[v]*cur+O[v]*q[v];cur+=O[v]
 assert C0==B==val+H==J['lower'] and len(E)==J['dag_arrows']
 assert all(len(row)==n and all(G[u][v]==(0 if u==v else 100 if [u,v]==W else 1)for v in range(n))for u,row in enumerate(G)) and all(len(row)==n and all(v==b'0.000'for v in row)for row in R)
 return dict(**out,dual_sparse_file_sha256=sha256(b).hexdigest(),sparse_nonzero_flow_arcs=len(seen),network_nodes=N,aggregate_positive_capacity_arcs=sum(v>0 for v in C.values()),cut_value=val,physical_base_and_cycle_debt=H,verified_complete_native_C_B=C0,all_flow_capacities_balances_and_matching_cut_verified=True,all_raw_500_square_entries_windows_arrows_and_named_contact_pass=True)
if __name__=='__main__':print(json.dumps(audit('--emit'in sys.argv),indent=2))
