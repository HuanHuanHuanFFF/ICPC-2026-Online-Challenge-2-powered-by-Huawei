"""Multiple RAW fixed windows in the three predeclared original comparison inputs. No optimizer; constructs one deterministic pin-only sharpness witness from maximal old runs."""
import csv,itertools,collections,sys
import numpy as np
from CHECK_H42_16_ORIGINAL_INPUTS import graph,extra
from verify_T537_sibling_components import evaluate
def collect(P,H,J):
 P,H=tuple(P),tuple(H);n=len(P);J=sorted(J);K=[-1,*J,n];ps=(-1,*P,-2);hs=(-1,*H,-2);edges=set(zip(hs,hs[1:]));pinlabels={-1,-2,*[P[j]for j in J]};assert all(P[j]==H[j]for j in J)
 c0={};ct={};start={};end={};intervals=[]
 for c,(l,r)in enumerate(zip(K,K[1:])):
  lpin=-1 if l==-1 else P[l];rpin=-2 if r==n else P[r];intervals.append((l,r,lpin,rpin))
  if r-l>1:start[lpin]=c;end[rpin]=c
  c0.update((z,c)for z in P[l+1:r]);ct.update((z,c)for z in H[l+1:r])
 def allowed(u,v):
  if u in pinlabels and v in pinlabels:return (u,v)in edges
  if u in pinlabels:return start.get(u,-1)==ct[v]
  if v in pinlabels:return end.get(v,-1)==ct[u]
  return ct[u]==ct[v]
 keep={(u,v)for u,v in zip(ps,ps[1:])if allowed(u,v)};loss={(u,v)for u,v in zip(ps,ps[1:])if not allowed(u,v)};W=[]
 for c,(l,r,x,y)in enumerate(intervals):
  if l>=0:W.append(x)
  if r==l+1:continue
  runs=[list(f)for key,f in itertools.groupby(P,key=lambda v:ct.get(v,-1))if key==c]
  fi=next((j for j,rr in enumerate(runs)if (x,rr[0])in keep),None);la=next((j for j,rr in enumerate(runs)if (rr[-1],y)in keep),None)
  if fi is not None and fi==la:assert len(runs)==1;ids=[fi]
  else:ids=([fi]if fi is not None else[])+[j for j in range(len(runs))if j not in(fi,la)]+([la]if la is not None else[])
  W.extend(a for j in ids for a in runs[j])
 assert len(W)==n and set(W)==set(H)and all(W[j]==P[j]for j in J)and all(set(W[a+1:b])==set(H[a+1:b])for a,b,x,y in intervals)
 we=set(zip((-1,*W),(*W,-2)));assert keep<=we and loss.isdisjoint(we)and len(keep)+len(loss)==n+1
 flow=collections.Counter((a,ct[z])for z,a in c0.items()if a!=ct[z]);M=sum(flow.values());d2=sum(min(x,flow[b,a])for(a,b),x in flow.items()if a<b);lower=M-d2-(M-2*d2)//3
 return len(loss),sum(a>0 and b>0 for a,b in loss),M,len(set(zip(ps,ps[1:]))-edges),tuple(W),d2,lower
def run(path):
 with open(path,encoding='utf-8-sig',newline='')as f:rows=list(csv.DictReader(f))
 nums=[]
 for key in ('dev3-mix500','dev3-swap425','dev3-tight465'):
  z=next(r for r in rows if r['case']==key and r['version']=='T43_2');H=tuple(map(int,z['order'].split()));n=len(H);k=key[5:-len(str(n))];g=(graph if k=='mix'else extra)(k,n);assert g[-1]==z['input_sha'];P=tuple(map(int,np.argsort(g[0])+1));J=sorted(int(g[9][i,0])for i in g[0]if 0<g[9][i,0]==g[9][i,1]<n-1)
  for tag,a,b in [('W→F',P,H),('F→W',H,P)]:
   z1=collect(a,b,J);raw=evaluate(g,z1[4]);singles=[collect(a,b,[j])[0]for j in J];x=(*z1[:4],z1[5],z1[6],max(singles));nums.append((tag,key,x))
   print(key,tag,'forced arcs/real-only/moved tasks/actual changed arcs/possible reciprocal pairs/transposition lower/best individual pin',x,'stable-free-run sharp pin-only witness: DAG,window,fee-excess',raw[3:6])
 return nums
if __name__=='__main__':run(sys.argv[1])
