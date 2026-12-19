from word_flow import *
from math import exp
import json
def data():
 n=500;k=166;W=[498,499];O=[];p=[10000]*n;q=[1+u%7 for u in range(n)];E=[];L=1
 for i in range(k):
  # Global density bands do not overlap, but every native 'high before low' inverts the Smith rule.
  lo=120*i+20;O.extend([lo+90,lo,lo+53]);a,b,c=3*i,3*i+1,3*i+2;E.append((a,b))
  if i%23==4:E.append((a,W[0]))
  if i%23==14:E.append((W[1],b))
 # Add only forward native interband arrows from complete compatible groups. Do not force all bands to one side.
 for i in range(k-1):
  if i%23 in (1,2,8,9,18,19):
   for a in range(3*i,3*i+3):
    for b in range(3*i+3,3*i+6):E.append((a,b))
 O.extend([18890,667]);p[498]=9900;p[499]=9950
 return n,W,O,p,q,L,E
def run():
 n,w,O,p,q,L,E=data();F=WordFlow.native(O,p,q,L,E);a=F.solve(w,False);b=F.solve(w,True);assert a and b and b['lower']==b['witness_cost'];assert all(s<=3 for s in b['exterior_scc_size_hist']);pi=b['geometry_word'];B=b['witness_cost'];z=L;C=0
 for v in pi:C+=z*p[v]+O[v]*q[v];z+=O[v]
 assert C==B and tuple(pi[pi.index(w[0]):pi.index(w[0])+2])==tuple(w);assert all(pi.index(u)<pi.index(v)for u,v in E)
 # Dense off-diagonal native gain=1 except w0->w1=100, risks all zero, Qi=1.
 H0=n+n-1;H1=H0+99;all_other_saving=B-F.base;assert 99*B>H1*all_other_saving
 res={k:v for k,v in b.items()if k not in ('side','ext','geometry_word')};res.update(n=n,dag_arrows=len(E),named_word=w,O=O,p=p,q=q,L0=L,raw_edges=E,all_dates_open=True,B=B,original_baseline_Smith_plus_inevitable_DAG_debt=F.base,minimum_before_triangle_cancellation=a['lower'],triangle_lower_increase=b['lower']-a['lower'],all_real_original_word=pi,any_nonword_score_upper_analytic=100*H0/(n+100*(n-1))*exp(-F.base/B),true_global_original_score=100*H1/(n+100*(n-1))*exp(-1))
 return res
if __name__=='__main__':print(json.dumps(run(),indent=2))
