from monge import *
from itertools import permutations,combinations
from random import Random
from collections import Counter
from pathlib import Path
import json
def test():
 r=Random(965011);cnt=Counter();witness={}
 for rep in range(860):
  n=(7 if rep%42==0 else r.randrange(3,7));N=tuple(range(n));A=tuple(r.sample(N,n));B=tuple(r.sample(N,n));P=poset(A,B);D={(u,v)for u,v in P if r.randrange(9)==0};ia={u:i for i,u in enumerate(A)};ib={u:i for i,u in enumerate(B)}
  w=[(r.randrange(min(ia[u],ib[u])+1),r.randrange(max(ia[u],ib[u]),n))for u in N];word=tuple(r.sample(N,n));k=r.randrange(1,min(n-1,5));named=r.sample(N,k)
  if rep%4==0:word=A
  pp={v:word.index(v)for v in named};M=set(pp);ext=set(N)-M;G=[]
  # Fix the marker seats and enumerate all remaining labels in the truly free physical slots.
  seats=[i for i in N if i not in pp.values()]
  for m in permutations(ext):
   z=list(word)
   for t,u in zip(seats,m):z[t]=u
   cnt['literal_fixedpin_permutations']+=1
   if native(z,w,D,pp):
    cnt['original_legal_pinned_words']+=1;g=debt(z,P,M);t=debt(z,P);G.append((g,t,tuple(z)))
  H=fixed(A,B,D,w,pp,'native_marker_min');U=fixed(A,B,D,w,pp,'no_exterior_flips');cnt['fixed_templates']+=1
  if not G:assert H is None and U is None;cnt['empty']+=1;continue
  floor=min(x[0]for x in G);v=min(x[1]for x in G);up=min((t for g,t,z in G if t==g),default=None)
  assert H['price']==floor and ((up is None and U is None)or(U and U['price']==up and U['actual_full_debt']==up));assert (floor==v)==(floor==up);assert not H['isotone_after_raw']or floor==v
  if floor==v:cnt['all_native_true_debt_solved_by_equality']+=1
  elif up is None:cnt['full_lower_strict_no_clean_completion']+=1
  else:cnt['strict_but_clean_upper_exists']+=1
  if v>floor and (up is None or v<up):
   tag='outside_flip_genuinely_needed_for_optimum' if up is not None else'outside_flip_needed_for_any_completion'
   if tag not in witness or witness[tag]['n']>n:
    witness[tag]=dict(n=n,A=A,B=B,original_arrows=sorted(D),raw_windows=w,markers=pp,marker_min=floor,full_min=v,best_zero_outside=up,floor_witness=H['word'],cheapest_true_word=min(G,key=lambda x:x[1])[2],zero_exterior_best=U['word']if U else None)
 for rep in range(90):
  n=r.randrange(3,8);N=list(range(n));A=tuple(r.sample(N,n));B=tuple(r.sample(N,n));P=poset(A,B);W=tuple(r.sample(N,r.randrange(1,n)));c,z=single(A,B,W);truth=[None]*len(c);M=set(W);ext=set(N)-M
  for un in permutations(ext):
   for j in range(len(un)+1):
    pi=un[:j]+W+un[j:];L=debt(pi,P);truth[j]=L if truth[j] is None else min(truth[j],L);cnt['literal_one_word_placements']+=1
  assert c==truth and all(c[i+2]-c[i+1]>=c[i+1]-c[i]for i in range(len(c)-2));cnt['single_all_clock_profiles']+=1
 return dict(stat=dict(cnt),witnesses=witness)
if __name__=='__main__':
 z=test();Path('monge-audit.json').write_text(json.dumps(z,indent=1)+'\n');print(z)
