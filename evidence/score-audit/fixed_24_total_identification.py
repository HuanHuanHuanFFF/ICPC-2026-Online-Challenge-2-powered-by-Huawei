#!/usr/bin/env python3
"""Exact total versus finite-precision total: twenty-four FIXED, already known inputs.

Run: python -B fixed_24_total_identification.py /path/to/bills-24.tsv
Old immutable table: far-priority-fee-ledger.tar.gz / fixed/bills-24.tsv.
No judge submissions, hidden inputs, new task words, schedules, trial selection,
fitting, recovery of unknown data, or new solver runs. This checks integer
certificates on the 96 old words; alternatives below enter only a universal proof.

Theorem for these original inputs. In each choose one of its four saved, legal
words. Fix that selection (one of 4^24). If ANY other selection of one legal
word on each of the SAME original inputs has exactly the same mathematical
sum of native display scores, then its score agrees on EVERY graph. In fact its
H and combined penalty agree graph by graph. This does not identify the word,
guarantee its optimality, or always split the fee and risk.

Proof: graph g has numeric display A exp(-p), A=100H/Z a positive rational,
p=C/B+R_m/500000 a rational with reduced denominator dividing
D_g=lcm(B_g,500000). These are actual ledger units; Q>0. Each of the 96 fixed
p values has reduced denominator dividing its own D_g but NONE of the other
23 D_j (checked on this table). Hence the 24 terms of any selection have
distinct exponents. For D=lcm_g D_g set X=exp(-1/D); it is transcendental
because X^(-D)=e. This uses the classical transcendence of e, not a new
theorem about it. An identity of totals is a rational polynomial identity in
X: coefficients at each integer exponent agree separately. At each exponent
used by the fixed selection the coefficient is positive, so an alternative
must provide it. The only graph whose denominator allows it is its own;
there is exactly one contribution per graph, so its amplitude too agrees.
This applies to ALL feasible unseen words on these same specified, known inputs,
not only other table rows. It is an equality implication, NOT a rule for
obtaining hidden scores. The four saved scores are separately distinct on
each graph, hence all 4^24 exact totals differ without enumerating them.
Earlier 18,187-word rational linear-span certificate concerned only vectors from
a closed archive; it implied no uniqueness against unrecorded feasible words.

Precision reverses the conclusion. The archive permits full recomputation from
integers. Below the exact minima/maxima over this Cartesian product are enclosed
by rational Taylor intervals; independent choices across graphs as a formal
Cartesian product, NOT as a randomness assumption. Interval for the total is
only about 3.3621 wide around 763. Consequently many selections necessarily
collide if the TRUE SUM IS ROUNDED ONCE. This is neither a claim about any
contest scoreboard's rounding order nor a probability estimate.
"""
import csv,sys,hashlib,math
from pathlib import Path
from fractions import Fraction as F
from itertools import pairwise
from collections import defaultdict,Counter
raw=Path(sys.argv[1]).read_bytes();assert hashlib.sha256(raw).hexdigest()=='1c38ea6e6a6013c55cb9440d65a07d232ae8be104f08d3cfbc04cc06ae39a266'
rows=list(csv.DictReader(raw.decode('ascii').splitlines(),delimiter='\t'))
def e_minus(t,k=52):
 # rational lower/upper for exp(-t) from exp(t) positive series plus geometric tail
 assert 0<t<k+2
 a=s=F(1)
 for j in range(1,k+1):a*=t/j;s+=a
 rem=a*t/(k+1)/(1-t/(k+2))
 return 1/(s+rem),1/s
Dg={};sig={};G=defaultdict(dict);wh=set()
for x in rows:
 i=int(x['i']); B,C,Q,H,r,n=map(int,(x['B'],x['c'],x['Q'],x['h'],x['r'],x['n']))
 assert sig.setdefault(i,(x['input_sha'],B,Q,n))==(x['input_sha'],B,Q,n) and 0<C<=B and H>=Q>0
 assert Dg.setdefault(i,math.lcm(B,500000))==math.lcm(B,500000)
 assert x['order_sha']not in wh;wh.add(x['order_sha'])
 p=F(C,B)+F(r,500000);amp=F(100*H,Q+100000*(n-1));lo,up=e_minus(p)
 k=x['label'];assert k not in G[i];G[i][k]=(p,amp*lo,amp*up)
assert set(G)==set(range(24)) and len({sig[i][0]for i in sig})==24
mv=[];Mv=[];common=Counter()
for i,M in sorted(G.items()):
 assert set(M)=={'A','B','2x','8x'}
 for k,(p,lo,hi)in sorted(M.items()):
  compatible=[j for j in sorted(Dg)if Dg[j]%p.denominator==0]
  assert compatible==[i]
  common[len(compatible)]+=1
 by=sorted((lo,hi,k)for k,(_,lo,hi)in M.items())
 assert all(left[1]<right[0]for left,right in pairwise(by))
 mv.append(by[0][:2]);Mv.append(by[-1][:2])
assert common=={1:96}
a0=sum(a for a,b in mv);a1=sum(b for a,b in mv);b0=sum(a for a,b in Mv);b1=sum(b for a,b in Mv)
N=4**24
print('private exponent IDs',dict(common),'graphs',len(G),'distinct exact totals',N)
print('min [lo,hi], max [lo,hi] ~',float(a0),float(a1),float(b0),float(b1))
assert F('761.6057001947598665432451658')<a0<=a1<F('761.6057001947598665432451660')
assert F('764.9677941458381261861798334')<b0<=b1<F('764.9677941458381261861798336')
assert 512<a0<b1<1024
def nearest_interval(lo,hi,scale):
 x,y=lo*scale+F(1,2),hi*scale+F(1,2);assert x.denominator!=1 and y.denominator!=1 and x//1==y//1
 return x//1
for label,scale in [('decimal3',10**3),('decimal10',10**10),('decimal13',10**13),('binary64',1<<43)]:
 low,high=nearest_interval(a0,a1,scale),nearest_interval(b0,b1,scale)
 cells=high-low+1
 print(label,'possible rounded cells AT MOST',cells,'some cell has AT LEAST',(N+cells-1)//cells,'fixed selections')
gap=(b1-a0)/(N-1)
assert gap<F('1.195e-14')
print('closest pair difference guaranteed below 1.195e-14; outward bound',float(gap))
