"""Short companion to native_hard_cycle_projection.py; use common.py from the fixed native invariant lanes packet (Git 9e62229e5baf11f5429ec6b49b6fa502ec824107).
Two self-owned native graphs; actual printed words only, not independent statistics or a way of constructing/ranking competition candidates. Keep the 100 highest-scoring DISTINCT words from each physical primary trace (the boundary is strict); risk02 also has 26 frozen external words genuinely scoring above both primary endpoints. Vote on every named order pair. The intersection uses the minimum of the groups' own fractions, not their pooled votes. In each cohort the quoted level still yields a directed cycle, and above that level the graph is acyclic; an acyclic preference graph need not be consistent with all windows and the budget. For the joint sets inspect only the previously stored legal words and report minimum mismatch count, never construct a new word. The two runs have shared prefix/ancestry; no probability, competition selector or online performance claim."""
from common import *
import numpy as np
from fractions import Fraction as F
from math import lcm
# (which groups, inclusive strongest cyclic quorum, one particular cycle actually found)
FIX={CASES[0]:[([0],F(63,100),[4,180,414,78]),([1],F(16,25),[2,97,301,361]),([0,1],F(51,100),[65,149,122])],
     CASES[1]:[([0],F(7,10),[42,125,407,117]),([1],F(69,100),[60,83,352,409,427,375]),([2],F(17,26),[34,88,412,149]),([0,1,2],F(1,2),[224,306,168])]}
def cycle_free(A):
 # Only delete current zero-indegree layers and return whether anything is left; no output word/topological completion is constructed.
 d=A.sum(axis=0,dtype=np.int32);live=np.ones(len(d),dtype=bool)
 while np.any(live):
  z=np.where(live&(d==0))[0]
  if not len(z):return False
  live[z]=False;d-=A[z].sum(axis=0,dtype=np.int32)
 return True
def guarded_bounds(g,A):
 # Only a certificate for this ONE already-fixed joint majority relation. Do not build/output any extension. Per-pair extremes need not be jointly attainable.
 n,L,B,jobs,dag,wi=g[:6];assert n==441 and int(A.sum())==94113;succ=[sum(1<<int(j)for j in np.flatnonzero(A[i]))for i in range(n)]
 for k in range(n):
  b=1<<k;m=succ[k]
  for i in range(n):
   if succ[i]&b:succ[i]|=m
 assert all(not ((s>>i)&1)for i,s in enumerate(succ))and all((succ[u]>>v)&1 for u,v in dag)
 pred=[sum(1<<j for j,x in enumerate(succ)if (x>>i)&1)for i in range(n)]
 lo=hi=sum(L*p+o*q for o,p,q in jobs)
 for i,(oi,pi,_)in enumerate(jobs):
  for j in range(i):
   oj,pj,_=jobs[j];a,b=oi*pj,oj*pi
   if (succ[i]>>j)&1:lo+=a;hi+=a
   elif (succ[j]>>i)&1:lo+=b;hi+=b
   else:lo+=min(a,b);hi+=max(a,b)
 issues=[]
 for i,(l,r)in enumerate(wi):
  a=1+pred[i].bit_count();b=n-succ[i].bit_count();assert a<=r and b>=l
  if a<l or b>r:issues.append([i+1,a,b,l,r])
 fixed=sum(z.bit_count()for z in succ);assert (fixed,lo,hi,B,B-hi)==(94582,9935867966810,10066440716737,10296070603427,229629886690)
 assert [a[0]for a in issues]==[345,351,413]
 return {'forced_pairs_transitive':fixed,'unresolved_pairs':n*(n-1)//2-fixed,'universal_cost_enclosure':[lo,hi],'integer_budget':B,'bound_alone_does_not_guarantee_original_windows':issues,'joint_feasibility':'not proved'}
def run(a,m):
 assert sha(Path(a).read_bytes())==ARCH_SHA;O={}
 with tarfile.open(a)as t:
  for fam in CASES:
   g=load_graph(t,fam);n=g[0];rs,X=load_runs(t,g,fam);main=[[k for k in z if X[k][1]['channel']!=1]for z in rs.values()];sets=[]
   for v in main:
    z=ranked(v,X);assert X[z[99]][1]['v']>X[z[100]][1]['v'];sets.append(z[:100])
   if fam==CASES[1]:
    extend_menu(g,fam,X,m);ss=[k for k in X if k.startswith('menu')and X[k][1]['v']>max(X[z[-1]][1]['v']for z in main)];assert len(ss)==26;sets.append(ss)
   mats=[];positions={}
   for k in X:
    p=np.empty(n,dtype=np.int16);p[list(X[k][0])]=np.arange(n);positions[k]=p
   for z in sets:
    M=np.zeros((n,n),dtype=np.int16)
    for k in z:p=positions[k];M+=(p[:,None]<p[None,:])
    mats.append(M)
   result=[];focus=FIX[fam][0][2];U=[j-1 for j in focus];turn=[]
   for z in sets:
    cut=Counter();ns=0
    for k in z:
     p=positions[k];bb=[p[j]<p[U[(i+1)%len(U)]]for i,j in enumerate(U)]
     if sum(bb)==len(bb)-1:cut[bb.index(False)]+=1;ns+=1
    turn.append(dict(n=len(z),rotation_count=ns,cut_hist=[cut[i]for i in range(len(U))]))
   for group,critical,names in FIX[fam]:
    den=lcm(*(len(sets[i])for i in group));Z=np.minimum.reduce([mats[i]*(den//len(sets[i]))for i in group]);th=int(den*critical);assert F(th,den)==critical
    u=[j-1 for j in names];w=[u[(i+1)%len(u)]for i in range(len(u))];supports=[[int(mats[j][x,y])for j in group]for x,y in zip(u,w)];assert min(int(Z[x,y])for x,y in zip(u,w))==th and cycle_free(Z>th)
    line=dict(groups=group,quorum=str(critical),cycle=names,cycle_vote_counts=supports)
    if len(group)>1:
     ii,jj=np.where(Z*2>den);arc=len(ii);keys=ranked(X,X);best=min(int(np.count_nonzero(positions[k][ii]>positions[k][jj]))for k in keys)
     assert (len(keys),arc,best)==((1779,103259,311)if fam==CASES[0]else(1948,94113,468))
     line.update(strict_agreed_pairs=arc,old_words=len(keys),fewest_broken_among_old=best)
     if fam==CASES[1]:line["fixed_relation_bounds"]=guarded_bounds(g,Z*2>den)
    result.append(line)
   if fam==CASES[1]:assert [v['rotation_count']for v in turn]==[97,67,7]
   O[fam]=dict(groups=list(map(len,sets)),thresholds=result,fixed_first_group_cycle=focus,same_cycle_other_cohorts=turn)
 return O
if __name__=='__main__':print(json.dumps(run(*sys.argv[1:]),sort_keys=True,indent=2))
