# Two fixed native tables: strict arrows that no total order or real rank-two alternating table can reproduce

**Scope.** These are statements about entries of two existing 500-name inputs. No feasible answer, ordering, fit, choice of task names to omit, new instance or solver was produced. At most 499 adjacencies accrue on one answer; this is not a bound on score, budget, or on the number of locally executable operations.

Use the fixed `01-chain-braid.in` (SHA256 `dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba`) and `03-fee-front.in` (`6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8`). Both are members of the original bounded 24-input panel recorded in `evidence/given-routes/endpoint-recurrence/far-priority-fee-ledger.tar.gz` (Git `202cf18ef4b50e2ab341b9697b6ac02dad2760c5`; its inner `fixed/frozen-endpoints.tar.gz` has SHA256 `df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a`). All arithmetic below is on the two existing input files themselves, not end scores or statistical estimates.

For different names mark the *single* arrow u→v if S_uv−S_vu>q **and** R_vu−R_uv>r. Unmarked pairs have no asserted sign, ties are excluded. Profiles are (q,r)=(0,0) or (5,0.05) in original units, exactly (0,0) or (5000,50) in the stored thousandths. The two strict margins in the second profile are 5% of each table's full numerical scale; every retained arrow stays strict if each original quality entry is perturbed by at most 2.5 and every risk entry by at most 0.025.

|Input, margins|Arrows|Directed 3-cycles|Disagreements of **every total order** ≥|Four-name obstructions (common source + common sink)|Sign mismatches in **every real skew table of rank ≤2** ≥|Names necessary to meet all four-name obstructions ≥|
|---|---:|---:|---:|---:|---:|---:|
|01, strict|65,918|670,643|14,974|6,785,725 + 6,885,255|8,461|103|
|01, 5%|55,304|387,402|11,976|2,358,571 + 2,400,937|6,565|98|
|03, strict|62,393|647,380|17,764|5,037,914 + 5,037,471|8,167|105|
|03, 5%|50,796|349,943|13,983|1,469,113 + 1,469,827|6,125|100|

The two disagreement columns concern different mathematical objects and cannot be added. They are necessary lower bounds, not attained minima. In particular, no amount of independent magnitude rescaling on the strict directions could make the whole fixed directed relation an alternating form of rank two. This is stronger in a different sense from computing an ordinary numerical matrix rank at a single set of magnitudes. It neither gives a numerical rank as large as the mismatch count nor rules out realizability at rank four. Every positive linear combination of the native quality advantage and risk advantage agrees on arrows, independently of the ratio of its coefficients; ties or one favorable and one unfavorable sign outside this set play no role. A single physical coefficient table O_u p_v−O_v p_u is alternating of rank at most two (as is its negative), but original objective terms are neither required to agree with these arrows nor independently negotiable.

### Four names from each *actual* raw table

All names in this paragraph are 1-based. Each pair of numbers below is an exact (quality improvement, risk reduction) in **thousandths**. For 01, name 1 favors 2,6,33 with differences (51614,156), (55768,153), (33313,106); simultaneously 2→6→33→2 with (62530,307), (61037,96), (21423,72). For 03, name 1 favors 9,25,44 with (39076,77), (30870,253), (62086,393); simultaneously 9→25→44→9 with (48648,113), (21233,328), (30090,406). This supplies explicit fixed counterexamples even at the high margins, not proposed answer orders.

### Proof and count certificates

A total order reverses at least one edge of every directed triangle. Let d_e count the triangles containing e and give triangle t the weight 1/max_{e in t} d_e. Each incident triangle contributes at most 1/d_e to e, so the sum of weights incident to any edge is ≤1. The total triangle weight is at most the number of backwards edges in **any** order, regardless of DAG, windows or budget. In table order the exact totals before taking ceilings are:

- 148258719957178777003934015136451 / 9901485154361136490407653400
- 36425859908217160480515233 / 3041654791204404174800
- 55050608520272660708300983 / 3099044504245996706400
- 53134529816168473 / 3800093497200

Independently, a directed triangle x→y→z→x with a common source a has the following obstruction. If a real alternating matrix M is strictly positive on all six arrows, then in row/column order (a,x,y,z) its Pfaffian is M_ax M_yz − M_ay M_xz + M_az M_xy, a sum of three positive numbers. A common **sink** makes all three summands negative instead. The principal determinant is the square of this nonzero number; thus rank ≤2 is impossible on this quartet. This holds for arbitrary real magnitudes, and a zero counts as a disagreement with a strict arrow. A single four-name set cannot be counted twice: its cyclic trio and common source or sink are uniquely determined by the six directions.

Let W be the resulting number of quartets, and L_e the number containing edge e. Necessarily Σ_e L_e=6W. Every set of edge-sign disagreements in rank ≤2 meets every quartet; its k edges have total incidence at most the sum of the k largest edge incidences. Similarly the name incidences are V_u=(1/3)Σ_{e incident to u}L_e, with Σ_u V_u=4W. This asserts what must survive if fewer names are omitted; it identifies no omission set. Below, each consecutive bracket shows cumulative masses just before and at the indicated lower bound, with **left < W ≤ right**:

|Input, margins|W|Edge mass bracket|Name mass bracket|Min/max quartets per marked edge|
|---|---:|---|---|---|
|01, strict|13,670,980|13,669,852 / 13,671,337|13,613,577 / 13,735,642|557 / 2,548|
|01, 5%|4,759,508|4,759,090 / 4,759,742|4,752,092 / 4,795,940|172 / 1,329|
|03, strict|10,075,385|10,074,632 / 10,075,779|10,053,721 / 10,143,779|409 / 1,725|
|03, 5%|2,938,940|2,938,529 / 2,938,964|2,924,770 / 2,951,568|121 / 782|

In particular every single marked edge of each table, not merely the listed four-name examples, belongs to at least one obstruction. This does not say every one of those edges has to be contradicted.

### Independent fixed-input check

One count was by exact labeled 3-cycle enumeration with binary-set intersections for common sources/sinks; spokes were counted at each center separately. The second, below, computes the triangle incidence matrix on each induced in/out neighborhood and attaches those incidences as rims and spokes. Neither enumerates any task permutation. The two implementations agreed on all four complete triangle-max histograms, all four complete edge/quartet incidence histograms, the source and sink counts, incidence extrema, and cumulative name/edge brackets. The SHA256 for the full compact JSON result of the second check with `sort_keys=True,separators=(',',':')` is `db7a933e61603f34e1553cd60a86257f27e3f027911b16ba69dd05935d4e4651`. Finite proofs independently checked by the structural lead and objective reviewers; ordinal statement only, no engineering or official-score claim.

Run the following as `python3 -B check.py DIR_WITH_THE_TWO_VERIFIED_FILES`. It only reads matching original inputs.

```python
from pathlib import Path
from fractions import Fraction
from decimal import Decimal
from collections import Counter
import hashlib, json, math, sys
import numpy as np
D=Path(sys.argv[1])
inputs={
 '01-chain-braid':'dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba',
 '03-fee-front':'6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8'}
def parse(name,sha):
 z=(D/(name+'.in')).read_bytes();assert hashlib.sha256(z).hexdigest()==sha
 ll=z.splitlines();n=int(ll[0].split()[0]);assert n==500
 def table(start):
  rows=[]
  for line in ll[start:start+n]:
   ds=[Decimal(x.decode('ascii'))*1000 for x in line.split()]
   assert len(ds)==n and all(v==v.to_integral_value() for v in ds)
   rows.append(list(map(int,ds)))
  return np.asarray(rows,dtype='int32')
 return table(n+1),table(2*n+1)
def charge(lst,tot):
 v=np.sort(np.array(lst,dtype='int64'))[::-1].cumsum()
 k=int(v.searchsorted(tot))+1
 return [k,int(v[k-2]) if k>1 else 0,int(v[k-1])]
def cert(S,R,qs,rs):
 A=((S-S.T>qs)&(R.T-R>rs)).astype('int16')
 assert not np.any(A*A.T)
 # UInt counts of positive length-2 directed walks are at most 500.
 M=A*(A@A).T
 H=Counter()
 for u in range(500):
  V=np.flatnonzero(A[u]);V=V[V>u]
  Z=np.flatnonzero(A[:,u]);Z=Z[Z>u]
  ii,jj=np.nonzero(A[np.ix_(V,Z)])
  t=np.maximum(np.maximum(M[u,V[ii]],M[V[ii],Z[jj]]),M[Z[jj],u])
  vals,counts=np.unique(t,return_counts=True);H.update({int(x):int(y) for x,y in zip(vals,counts)})
 T=sum(H.values());assert 3*T==M.sum() and (not H or min(H)>0)
 L=np.zeros(A.shape,dtype='int64');W=[0,0]
 for u in range(500):
  for h,N in enumerate((np.flatnonzero(A[u]),np.flatnonzero(A[:,u]))):
   ids=np.ix_(N,N);P=A[ids];K=P*(P@P).T
   assert K.sum()%3==0;W[h]+=int(K.sum()//3)
   L[ids]+=K
   if h==0:L[u,N]+=K.sum(axis=1)
   else:L[N,u]+=K.sum(axis=1)
 w=sum(W);nv=L.sum(axis=0)+L.sum(axis=1)
 assert (nv%3==0).all() and nv.sum()==12*w and L.sum()==6*w and not np.any((A==0)&(L!=0))
 V=nv//3; E=L[A!=0]
 return dict(m=int(A.sum()),triangles=T,tri_share=math.ceil(sum(Fraction(y,x) for x,y in H.items())),source_wheels=W[0],sink_wheels=W[1],total4=w,min4=int(E.min()),max4=int(E.max()),wheel_ord=charge(E,w),vertex4=charge(V,w),vertexmin=int(V.min()),vertexmax=int(V.max()),tri_H=dict(sorted(H.items())),wheel_H=dict((int(i),int(j)) for i,j in zip(*np.unique(E,return_counts=True))))
out=[]
for name,sha in inputs.items():
 S,R=parse(name,sha)
 for ds,dr in ((0,0),(5000,50)):
  rec=cert(S,R,ds,dr);rec.update(name=name,Qmin=ds,Rmin=dr);out.append(rec)
print(json.dumps(out,separators=(',',':')))
```
