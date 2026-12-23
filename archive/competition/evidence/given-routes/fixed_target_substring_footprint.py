"""Fixed readout only. Uses common.py from native-invariant-lanes (Git 9e62229e5baf11f5429ec6b49b6fa502ec824107). No membership generator, no candidate/source stitching, no new contest words. The program reads already-complete target words, checks real source scores, and prints only target IDs and scalar coverage counts.
Old dictionary = all 2,165 printed P_INC words of both risk02 runs/all holders (1,785 distinct). Targets = all 26 of exactly 163 previously saved external legal words with true native score strictly above both primary terminal scores. An individually seen ordered edge, a substring witnessed by one old word, and a feasible new recombination are different things. This report addresses only the first two. It is not an optimizer, a claim about unobserved states, or evidence the same structure is sufficient to produce or discover an unseen better answer."""
from common import *
from fractions import Fraction as F
from statistics import median
import numpy as np
def bounds(g,r):
 C,H,R=r['C'],r['H'],r['R'];U=F(C,g[2])+F(R,500000);assert 0<=U<=2;z=q=F(1)
 for k in range(1,30):q*=-U/k;z+=q
 a=F(100*H,g[6]+100000*(g[0]-1));return a*z,a*(z-q)
def count_fixed(ends):
 N=len(ends);v=k=0;anchors=[]
 while v<N:assert v<ends[v]<=N;anchors.append(v);v=int(ends[v]);k+=1
 # Distinct marked positions supply the lower certificate: no admissible witnessed target interval covers consecutive marks. The upper/lower counts are for the SAME already-given word.
 assert all(int(ends[p])<=q for p,q in zip(anchors,anchors[1:])) and all(ends[i]<=ends[i+1] for i in range(N-1))
 return k
def independent_count(ends):
 # Count only. No reconstruction/backpointers. Exhaust all admitted prefix intervals of this stored target, without generating or selecting any other word.
 N=len(ends);d=[N+1]*(N+1);d[0]=0
 for i,b in enumerate(ends):
  for j in range(i+1,int(b)+1):d[j]=min(d[j],1+d[i])
 return d[N]
def footprint(P,w):
 n=len(w);idx=np.arange(n,dtype=np.int16);z=P[:,list(w)];B=np.diff(z,axis=1)==1;nov=int(np.count_nonzero(~B.any(axis=0)));R=np.ones(n,dtype=np.int16);tail=np.ones(len(P),dtype=np.int16)
 for i in range(n-2,-1,-1):tail=np.where(B[:,i],tail+1,1);R[i]=tail.max()
 full=idx+R;K=count_fixed(full);assert K==independent_count(full)
 def loc(m):
  # For each start in this fixed target, find the first violation of the short-motif audit of the supplied target. No missing substring is replaced.
  return np.minimum.accumulate(np.where(R<m,full,n)[::-1])[::-1]
 depths=[2,3,4,5,6,8,10,16,20];L={m:count_fixed(loc(m))for m in depths};assert L[2]==nov+1
 lo=1;hi=max(R)+1
 while hi-lo>1:
  x=(lo+hi)//2
  if count_fixed(loc(x))==K:hi=x
  else:lo=x
 assert count_fixed(loc(hi))==K and (hi==2 or independent_count(loc(hi-1))<K)
 assert all(L[m]==independent_count(loc(m))for m in (2,3,4,8))
 return {'unseen_arcs':nov,'min_old_substrings':K,'already_seen_arcs_at_additional_cuts':K-1-nov,'longest_original_run':int(R.max()),'same_count_first_m':int(hi),'min_count_after_all_motifs_through_m':L}
def inspect(a,m):
 assert sha(Path(a).read_bytes())==ARCH_SHA;name=CASES[1]
 with tarfile.open(a)as t:
  g=load_graph(t,name);rs,X=load_runs(t,g,name);uk=ranked(list(X),X);assert sum(map(len,rs.values()))==2165 and len(uk)==1785
  P=np.empty((len(uk),g[0]),dtype=np.int16)
  for i,k in enumerate(uk):P[i,list(X[k][0])]=np.arange(g[0])
  primary_end=[next(k for k in reversed(q)if X[k][1]['channel']!=1)for q in rs.values()];limits=[bounds(g,X[k][1])for k in primary_end];floor0,floor1=max(x for x,y in limits),max(y for x,y in limits)
  extend_menu(g,name,X,m);out={}
  for k in X:
   if not k.startswith('menu/'):continue
   w,row=X[k];l,h=bounds(g,row)
   if l>floor1:out[k]=dict(sha256=row['sha'],display=str(row['v']),**footprint(P,w))
   else:assert h<floor0
  assert len(out)==26 and sum(z['min_old_substrings']for z in out.values())==2167
  return {'history_rows':2165,'history_unique':1785,'targets':out,'terminals':[X[k][1]['sha']for k in primary_end]}
if __name__=='__main__':print(json.dumps(inspect(*sys.argv[1:]),sort_keys=True,indent=2))
