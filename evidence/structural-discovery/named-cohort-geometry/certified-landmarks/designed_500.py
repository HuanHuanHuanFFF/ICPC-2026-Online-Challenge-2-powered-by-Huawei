from pathlib import Path
from random import Random
from math import factorial,comb,exp
from hashlib import sha256
import json,sys
from frontier_debt import *
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT))
from type_cactus import cmp_score

def make(P=486,k=4):
 m=k+1;A=P+k;n=A+2*m;w=[(0,A-1)]*A+[(A,A+m-1)]*m+[(A+m,n-1)]*m
 E=[(u,u+1) for u in range(P-1)]+[(u,u+1) for u in range(P,A-1)]+[(u,v) for u in (P-1,A-1) for v in range(A,A+m)]+[(u,v) for u in range(A,A+m) for v in range(A+m,n)]
 e=(-2,1,2,-1,0,1,-1,0)
 O=[100+37*e[i%len(e)] for i in range(P)]+[100]*k+[100+37*((u*3+1)%5-2) for u in range(2*m)]
 p=[10]*n;q=[1+u%23 for u in range(n)];L0=137;Qm=n*1000*8;rng=Random(649802)
 S=[[1000*(1+rng.randrange(100)) if u!=v else 0 for v in range(n)] for u in range(n)]
 R=[[300+rng.randrange(2) if u!=v else 0 for v in range(n)] for u in range(n)]
 return (w,E,O,p,q,L0,S,R),Qm
def run():
 P0,k=486,4;args,Q=make(P0,k);w,E,O,p,q,L0,S,R=args;n=len(w);P=event_model(w,E);profile=[P.chain(name) for name in ('all','real','clock')];H=profile[0]
 assert [p['width'] for p in profile]==[k,2*k,2*k+1]
 A=Frontier(*args,P,H['chain']);D=Debt(A);num=A.count();assert num==comb(P0+k,k)*factorial(k+1)**2
 # All 13 capacities fixed in advance, integer sealed Fourier-free score comparator.
 label,recover,stats=D.labels(12*370);W={};results=[]
 for z in range(13):
  B=D.floor+370*z;menu=[(C,G,Rm,d) for C,G,Rm,d in label if C<=B];best=menu[0];ties=1
  for a in menu[1:]:
   st=cmp_score(a[:3],best[:3],Q,B)
   if st>0:best=a;ties=1
   elif st==0:ties+=1
  c,g,r,d=best;pi=recover(d,r);assert physical(pi,*args)==best[:3];hs=sha256(','.join(map(str,pi)).encode()).hexdigest();W[hs]=pi
  score=100*(Q+g)/(Q+100000*(n-1))*exp(-c/B-r/500000)
  results.append(dict(budget_ticks=z,B=B,best_native_C_Gm_Rm=best[:3],unused_budget_ticks=(B-c)//370,global_true_score=score,final_nondominated_at_most_B=len(menu),tied_distinct_final_triples=ties,winner_id=hs))
 terminal_triples_sha=sha256(json.dumps(sorted((c,g,r) for c,g,r,d in label)).encode()).hexdigest()
 return dict(terminal_triples_sha=terminal_triples_sha,scope='original self-designed 500-label scheduling input, not ordinary/online',n=n,connected_DAG_edges=len(E),physical_windows_differ_from_fully_open=sum(x!=(0,n-1) for x in w),dense_nonzero_directed_gain_and_risk_arcs=n*(n-1),geometric_native_words=num,skeletons=[{k:v for k,v in x.items() if k not in ('chain','width_hist')} for x in profile],native_frontier_states=A.num_states,native_frontier_transitions=A.num_transitions,least_C=D.floor,spectrum=stats,capacities=results,winners=W)
if __name__=='__main__':print(json.dumps(run(),indent=2))
