"""Companion to fixed-local-pareto-order-obstructions: same 12 named self-made families on two distinct historical batches, NOT CF or unknown tests.
Every unambiguous role:path contains the graph name exactly once and has a retained output for all 24 cells. Collapse identical 24-output byte profiles. No timing/ELF equivalence, IID assumption, fitted weights, prediction probability, or online selection proposal. Exact observed equal-weight sums, split ties explicitly. USAGE: python replicate_same_families.py path/to/known-bills.json.gz"""
from collections import Counter,defaultdict
from itertools import combinations
from pathlib import Path
from fractions import Fraction as F
import gzip,hashlib,json,re,sys
def s(x):return (x>0)-(x<0)
def go(p):
 raw=Path(p).read_bytes();assert hashlib.sha256(raw).hexdigest()=='c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f'
 G=json.loads(gzip.decompress(raw))['graphs'];tags=defaultdict(lambda:defaultdict(set));fam=sorted(['chains','cluster','corr','cost','dense','fixed','mix','risk','small','sparse','tight','wide']);K=[(i,f)for i in (0,1)for f in fam]
 for (i,f)in K:
  k='bench%d-%s'%(i,f);d=G[k]
  for role,fn,h,tm in d['order']:
   if isinstance(fn,str)and fn.count(k)==1:tags[role+':'+fn.replace(k,'{case}')][i,f].add(h)
 full={k:v for k,v in tags.items()if all(u in v for u in K)};assert len(full)==119 and all(len(zz)==1 for z in full.values()for zz in z.values());profiles=defaultdict(list)
 for k,v in full.items():profiles[tuple(next(iter(v[u]))for u in K)].append(k)
 P=sorted(profiles);assert len(P)==107
 def read(i,f,h):
  g=G['bench%d-%s'%(i,f)];d=g['readings'][h];x=F(d['score'])*10**24;assert x.denominator==1
  return int(x),(g['Q']+d['g'],500000*d['C']+g['B']*d['r'])
 data=[[read(i,f,h)for (i,f),h in zip(K,hs)]for hs in P]; sc=[[v for v,tr in row]for row in data];n=len(P);tot=[[sum(r[:12]),sum(r[12:])]for r in sc];D=Counter();per=Counter();pareto=[];aliases={i:sorted(profiles[h])for i,h in enumerate(P)}
 for i,j in combinations(range(n),2):
  z=[a-b for a,b in zip(sc[i],sc[j])];a,b=sum(z[:12]),sum(z[12:]);D[s(a)*s(b)]+=1
  for d in (0,1):
   lo=12*d
   if not(a,b)[d]:assert all(data[i][u][1]==data[j][u][1]for u in range(lo,lo+12)) # hence no cancellation-only apparent ties in aggregate
   else:assert abs((a,b)[d])>24 # dominates even one ulp per archived cell.
  for q,(v,w)in enumerate(zip(z[:12],z[12:])):
   per[s(v)*s(w)]+=1
   for off,dd in [(0,v),(12,w)]:
    if not dd:assert data[i][q+off][1]==data[j][q+off][1]
    else:assert abs(dd)>2
  for panel in (0,1):
   initially=z[12*panel:12*panel+12];later=z[12*(1-panel):12*(1-panel)+12];sg=s(sum(initially))
   if sg and min(sg*v for v in initially)>=0 and sg*sum(later)<0:
    a0,b0=(i,j)if sg==1 else(j,i);pareto.append({'panel':panel,'A':aliases[a0][0],'B':aliases[b0][0],'strict_cases':sum(v!=0 for v in initially),'gain_scaled':str(sg*sum(initially)),'other_scaled':str(sg*sum(later))})
 order=[sorted(range(n),key=lambda i:(-tot[i][a],i))for a in range(2)]
 cuts=[k for k in range(1,n+1)if (k==n or all(tot[o[k-1]][a]>tot[o[k]][a]for a,o in enumerate(order)))and set(order[0][:k])==set(order[1][:k])]
 assert cuts[0]==5;top5=order[0][:5];within=Counter(s(tot[i][0]-tot[j][0])*s(tot[i][1]-tot[j][1])for i,j in combinations(top5,2));assert D=={1:5480,-1:186,0:5}and within=={1:4,-1:6}and len(pareto)==3
 return {'scale':24,'tag_count':len(full),'different_24_word_profiles':n,'same_batch_sum_direction':dict(D),'all_per_family':dict(per),'first_strict_identical_top_k':cuts[0],'common_strict_ordered_blocks':len(cuts),'same_top_five_internal_directions':dict(within),'same_five_batch0_order_and_batch1_rank':[(aliases[i][0],order[1].index(i)+1)for i in top5],'fixed_pareto_but_aggregate_reversed':pareto}
if __name__=='__main__':print(json.dumps(go(sys.argv[1]),sort_keys=True,indent=2))
