#!/usr/bin/env python3
"""Four measured words on 24 self-owned inputs: joint ranks, not a restart experiment.

Run: python -B fixed_24_budget_rank_reference.py path/to/bills-24.tsv
This fixed TSV is in the previously archived far-priority-fee-ledger.tar.gz, fixed/.
It contains 96 recorded words' bills, not 12 observations on any input. There is
NO new solver, schedule, race, performance measurement or inference about hidden
contest data. Previous two-short-reference-identification studied powers of a
threshold probability conditional on the 8x word; it did not use the complete
order including the actually distinct 2x word.

Two mathematical references, not statements about the experimental setup:
Q: all four terminal ranks on each graph are exchangeable, without ties.
P: put 12 exchangeably ordered, tie-free observations into four labeled groups
(1,1,2,8), report group maxima. A distinct continuous graph-specific CDF per graph
is allowed. The probability that a group is first is its size / total. On deleting
all its labels, the remaining relative order is still uniform: conditional on
its being first depends only on its group's label positions, not the ordering
of the other groups among them. This proves the successive probability formula.
Full 24-input product of rank probabilities and rank-tail calculations additionally
assume independent relative rankings across inputs. The experiment used timed
runs with common input/implementation, NOT independent latent draws by design.

Predeclared before inspecting the four ranks × named input-family table: complete
rank likelihood ratio P/Q (two fixed reference laws, not fitted), and within-
family pair count among non-L winners given 5 such graphs. Previously published:
L won 19/24 overall, 20/24 vs max(A,B), D beat max(A,B) on 12/24. Thus this is
retrospective, not blind evidence. Whole-family sensitivity after inspection:
average e_i=24 P(r_i) inside each of six fixed four-graph families, then multiply.
Under Q, E(e_i)=1, so E(mean_f(e_i))=1 without independence within family. If the
six families are independent, E(product)=1, hence P(product>=t)<=1/t. No such
assumptions verified on these 24 actual runs. A model can win a comparison without
being true; an observed rank compatible with P is not evidence for a literal restart.
"""
import csv, hashlib, itertools as I, math, sys
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from pathlib import Path
from collections import Counter, defaultdict
getcontext().prec=80
raw=Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(raw).hexdigest()=='1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266'
gd=defaultdict(dict); fam={};sh={}; wh=set()
for r in csv.DictReader(raw.decode('ascii').splitlines(),delimiter='\t'):
 i=int(r['i']); k={'A':'A','B':'B','2x':'D','8x':'L'}[r['label']]
 assert k not in gd[i] and r['order_sha'] not in wh; wh.add(r['order_sha'])
 assert sh.setdefault(i,r['input_sha'])==r['input_sha'] and fam.setdefault(i,r['family'])==r['family']
 H,C,B,R,n,Q=map(int,(r['h'],r['c'],r['B'],r['r'],r['n'],r['Q']))
 val=D(100)*H/(Q+100000*(n-1))*(-D(C)/B-D(R)/500000).exp()
 assert abs(val-D(r['archived_score_decimal']))<D('1e-55')
 gd[i][k]=val
assert sorted(gd)==list(range(24)) and len(set(sh.values()))==24 and set(Counter(fam.values()).values())=={4}
def rp(order):
 w={'A':1,'B':1,'D':2,'L':8};p=F(1)
 for k in order:p*=F(w[k],sum(w.values()));del w[k]
 return p
def mul(xs):return math.prod(xs)
oo={};sig=Counter();fails=Counter();likes=defaultdict(list); mind=None
for i in range(24):
 g=gd[i];assert set(g)==set('ABDL') and len(set(g.values()))==4
 o=oo[i]=''.join(sorted(g,key=g.get,reverse=True)); sig[''.join('S'if c in'AB'else c for c in o)]+=1
 gap=min(g[a]-g[b]for a,b in zip(o,o[1:]));mind=gap if mind is None else min(mind,gap)
 if o[0]!='L':fails[fam[i]]+=1
 likes[fam[i]].append(24*rp(o))
assert mind>D('1e-8')
LR=mul(24*rp(o)for o in oo.values())
print('descending A,B / D=2x / L=8x:',sorted(oo.items()),'collapsed counts',dict(sig),'minimum native gap',mind)
print('ordered-rank likelihood ratio P/Q =',LR,float(LR),'log2',math.log2(float(LR)))
assert LR==F(73786976294838206464,350137245645)
types=Counter(rp(p)for p in I.permutations('ABDL')); den=math.lcm(*(p.denominator for p in types))
assert den==5940 and sum(p*n for p,n in types.items())==1 and sum(types.values())==24
def floorlog(x,scale):
 # Exact floor(scale*log_2(Fraction)), with no floating point.
 n,d=(x**scale).as_integer_ratio();k=n.bit_length()-d.bit_length()
 return k if (n>=(d<<k) if k>=0 else n<<(-k)>=d) else k-1
def tail(t,scale=128):
 # Certified outward bracket for Pr_model(LR(R)>=LR(observed)). Per-graph floor
 # removes [0,1) grid units, at most 24 for an entire ranking array.
 q=Counter({0:1}); base=den if t=='P' else 24; weights=Counter()
 for p,n in types.items():weights[floorlog(24*p,scale)]+=n*(int(p*den) if t=='P' else 1)
 assert sum(weights.values())==base
 for j in range(24):
  y=Counter()
  for k,c in weights.items():
   for v,z in q.items(): y[k+v]+=c*z
  q=y
 h=floorlog(LR,scale); N=base**24;assert sum(q.values())==N
 lo=F(sum(count for s,count in q.items()if s>=h+1),N);hi=F(sum(count for s,count in q.items()if s+24>h),N)
 return lo,hi
for name in ('P','Q'):
 a,b=tail(name);print('rank statistic upper-tail interval under',name,str(a),str(b),float(a),float(b))
m=sum(fails.values());t=sum(math.comb(v,2)for v in fails.values());nh=Counter()
for ids in I.combinations(range(24),m):
 c=Counter(fam[i]for i in ids);nh[sum(math.comb(v,2)for v in c.values())]+=1
p=F(sum(v for s,v in nh.items()if s>=t),sum(nh.values()))
print('family counts among non-L winners',dict(fails),'conditional within-family-pair upper tail:',p,float(p))
family_e=mul(sum(xs)/len(xs)for xs in likes.values());print('six independent groups but arbitrary dependence inside each:',family_e,'Markov upper bound under Q',1/family_e,float(1/family_e))
assert family_e==F(295694624,793881)
