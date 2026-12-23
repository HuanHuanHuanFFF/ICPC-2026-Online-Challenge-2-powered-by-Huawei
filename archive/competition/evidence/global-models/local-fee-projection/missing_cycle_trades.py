"""Balanced nonlinear-observation certificate on any ungraded missing cycle.
Verifies for each orbit below even the entire maximal windows (maximal
independent sets of the omitted cycle), not just one- and two-seat counts.
"""
from itertools import permutations,combinations
from collections import Counter
from fractions import Fraction as F
from math import factorial
from pathlib import Path
from random import Random
import json

def det(a,b):return a[0]*b[1]-a[1]*b[0]
def cash(pi,V):
 s=v=0
 for i in pi:o,p=V[i];v+=s*p;s+=o
 return v
def trade(k,cycle,V):
 edge=list(zip(cycle,cycle[1:]+cycle[:1]));delta=sum(1 if i<j else -1 for i,j in edge);ix=set(range(k));mark={(0,1):1,(1,2):1,(2,0):1,(1,0):-1,(2,1):-1,(0,2):-1};tri=det((V[1][0]-V[0][0],V[1][1]-V[0][1]),(V[2][0]-V[0][0],V[2][1]-V[0][1]))
 win=[S for v in range(k+1)for S in combinations(range(k),v)if all(x not in S or y not in S for x,y in edge)]
 win=[S for S in win if all(any((x in S and y==z)or(y in S and x==z)for x,y in edge)for z in ix-set(S))]
 fibers=Counter();c=absw=0;wads=Counter()
 for pi in permutations(range(k)):
  w=sum(mark.get((pi[x],pi[y]),0) for x,y in edge);c+=w*cash(pi,V);absw+=abs(w);wads[w]+=1
  assert abs(w)==sum(pi[x]<3 and pi[y]<3 for x,y in edge)
  for j,S in enumerate(win):fibers[j,tuple(pi[t]for t in S)]+=w
 assert not any(fibers.values())and c==k*factorial(k-3)*delta*tri and absw==factorial(k)*6//(k-1)
 assert F(abs(c),absw)==F(abs(delta*tri),6*(k-2))
 return dict(length=k,cycle=cycle,ascending_orientation_imbalance=delta,triangle_fee=tri,independent_maximal_physical_windows=len(win),full_observation_fibers=len(fibers),physical_orders=factorial(k),raw_signed_contrast=c,positive_mass=absw//2,universal_minimax_lower=[abs(delta*tri),6*(k-2)],nonzero=delta*tri!=0)
if __name__=='__main__':
 r=Random(883223);ret=[]
 for k in range(3,8):
  for case in range(9 if k<=6 else 3):
   cycle=[i for i in range(k)];V=[(r.randrange(31),r.randrange(1,29))for i in range(k)]
   if case:r.shuffle(cycle)
   ret.append(trade(k,cycle,V))
 Path('missing-cycle-trades.json').write_text(json.dumps(ret,indent=1)+'\n')
 print(len(ret),'cycles',sum(x['physical_orders']for x in ret),'words',sum(x['full_observation_fibers']for x in ret),'complete observation fibers;',sum(x['nonzero']for x in ret),'nonzero contrasts')
