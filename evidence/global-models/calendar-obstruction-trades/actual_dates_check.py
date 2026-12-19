from general_tariff import *
from calendar_cores import generate
from itertools import combinations,permutations
from collections import Counter,defaultdict
from pathlib import Path
from random import Random
from math import factorial
import sys,json
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'rank-exchange-tariff'))
from rank_check import literal_fit

def robustcheck(r):
 ct=Counter();special=None
 for it in range(285):
  n=r.randint(3,8);pr=r.uniform(0,.44);E=[e for e in combinations(range(n),2)if r.random()<pr];W=[(0 if r.random()<.35 else r.randint(0,i),n-1 if r.random()<.35 else r.randint(i,n-1))for i in range(n)];wds=generate(n,E,W)
  k=r.randint(2,min(4,n));ids=r.sample(range(n),k);marks=set(ids);P=r.sample(list(permutations(ids)),r.randint(1,min(7,factorial(k))));pins={}
  if it%3==0:
   j=r.randrange(k);u=r.randrange(n);v=r.randint(u,n-1);pins[j]=(u,v)
  H=defaultdict(set);individual=defaultdict(set)
  for p in wds:
   seq=tuple(u for u in p if u in marks);slots=tuple(i for i,u in enumerate(p)if u in marks);ext=tuple(u for u in p if u not in marks)
   if all(lo<=slots[j]<=hi for j,(lo,hi)in pins.items()):H[slots,ext].add(seq);individual[slots].add(seq)
  truth=any(all(p in pp for p in P)for pp in H.values());super0=any(all(p in pp for p in P)for pp in individual.values())
  o=robust(n,E,W,P,pins);assert (o is not None)==truth
  if o:
   assert all(windows_legal(p,E,W)for p in o)
   assert len(set(tuple(u for u in p if u not in marks)for p in o))==1
   assert len(set(tuple(i for i,u in enumerate(p)if u in marks)for p in o))==1
  elif super0 and special is None:special=dict(n=n,E=E,W=W,patterns=P,pins=pins,shared_clock_individual_exterior_exists=True,common_exterior_exists=False)
  ct.update(cases=1,raw_orders=len(wds),checked_position_and_full_exterior_groups=len(H),positive_common_shell=truth,shared_positions_only_false_positive=super0 and not truth)
 return dict(ct),special
def tariffs(r):
 ct=Counter();nons=None;maxden=1
 for it in range(150):
  n=r.randint(3,7);pr=r.uniform(0,.42);E=[e for e in combinations(range(n),2)if r.random()<pr];W=[(0 if r.random()<.36 else r.randint(0,i),n-1 if r.random()<.36 else r.randint(i,n-1))for i in range(n)]
  V=[(r.randrange(40),r.randrange(1,19))for i in range(n)]
  if it%4==0:V=[(8+2*i,3+4*i)for i in range(n)]
  if it%11==0:
   j=r.randrange(n);W[j]=(0,0);W[(j+1)%n]=(0,0)
  words=generate(n,E,W);S=set(words);ret=certificate(V,E,W);s=ret['status'];truth=literal_fit(n,words,lambda p:cash(p,V));ok=s in('empty','exact-tariff')
  assert ok==truth
  if s=='empty':assert not words
  elif s=='exact-tariff':
   T=ret['T'];off=ret['offset'];assert all(cash(p,V)==off+sum(T[u][j]for j,u in enumerate(p))for p in words);maxden=max(maxden,*(v.denominator for row in T for v in row))
  elif s=='four-word-interlaced-context':assert all(p in S for p in ret['positive']+ret['negative'])
  else:
   assert all(p in S and m in S for _,p,m in ret['terms'])
   if nons is None or len(ret['terms'])>len(nons['terms']):nons=dict(n=n,E=E,W=W,V=V,terms=ret['terms'],real_native_contrast=ret['value'],scope='returned basis circuit is not a claim of minimum support or absence of a simpler three-label witness')
  ct.update(cases=1,raw_orders=len(words));ct[s]+=1;ct.update(ret['stats'])
 return dict(ct),nons,maxden
def context_path(r):
 ct=Counter()
 for it in range(180):
  n=r.randrange(4,9);E=[e for e in combinations(range(n),2)if r.randrange(6)==0];W=[(r.randrange(i+1)if r.randrange(2)else 0,r.randrange(i,n)if r.randrange(2)else n-1)for i in range(n)];V=[(r.randrange(35),r.randrange(2,25))for i in range(n)]
  S=set(generate(n,E,W));g=defaultdict(dict);squares=set();edge=set()
  def swap(p,i,j):q=list(p);q[i],q[j]=q[j],q[i];return tuple(q)
  for p in S:
   for i,j in combinations(range(n),2):
    u,v=p[i],p[j]
    if u>v:continue
    w=swap(p,i,j)
    if w not in S:continue
    key=(u,v,i,j);g[key][p]=cash(p,V)-cash(w,V)
  for key,u in g.items():
   labels=set(u);a,b,i,j=key
   if len(u)<2:continue
   # Common-completion graph edges are transpositions of two exterior labels.
   start=next(iter(u));q=[start];visit={start};found=False
   for p in q:
    for k,l in combinations([t for t in range(n)if t not in(i,j)],2):
     x=swap(p,k,l)
     if x not in u:continue
     if x not in visit:visit.add(x);q.append(x)
     if u[p]!=u[x]:
      assert (i<k<j<l or k<i<l<j);found=True
   assert visit==labels and found==(len(set(u.values()))>1);ct['common_completion_connected_fibers']+=1;ct['middle_fee_changed']+=found
  ct['input_graphs']+=1;ct['live_endpoint_rectangles']+=len(g)
 return dict(ct)
if __name__=='__main__':
 r=Random(999124);a,b=robustcheck(r);v,c,den=tariffs(r);ct=context_path(r)
 o=dict(robust=a,one_shared_position_false_positive=b,full_general_tariff=v,largest_returned_example_rectangle_circuit=c,max_denominator_of_returned_exact_prices_observed_only=den,live_common_completion_lemma=ct)
 Path('calendar-exact-audit.json').write_text(json.dumps(o,indent=1)+'\n');print(a,v,ct,'maxden',den)
