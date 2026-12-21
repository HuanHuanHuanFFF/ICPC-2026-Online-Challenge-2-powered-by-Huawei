# Four old position records give a genuinely four-dimensional distance

**What is actually measured.** On each of the frozen 24 inputs, take the four existing independent terminal records A,B,2×,8×. For two original names u,v define

d(u,v) = Σ_j |r_j(u)−r_j(v)|,

where r_j(u) is its original 1-based position in record j. This is the distance *between two task names*, not a distance between competing answers. The four terms have equal weights by definition, not equal CPU budgets. The panel sizes are 384–500 and all even. No generated word, fitted coordinate, optimized certificate, input property outside the given four records, or score is involved.

**Results.**
- On **18 of 24** panels it is impossible to reproduce d as the sum of absolute differences of **any three real-valued task attributes**, even nonlinear ones depending on all four original records. Four are necessary and sufficient. On all 24, two do not suffice. On the six panels where the certificate only shows a lower bound of three, it does not determine whether four are necessary.
- On **06, 10, 12, 18**, d needs exactly **eight** real attributes if the readout is the *maximum* coordinate difference. This is the full dimension possible from four absolute position gaps. Even approximate seven-attribute readings on those four panels must get at least one task-pair distance wrong by **9.5, 5, 13.5, 10.5** total position units, respectively. Divide by four if using the average rather than the sum. Whether any of the other twenty panels also require eight max coordinates remains open here; no alternative central cuts were tested.
- On each of these four actual panels the entire tight span of the finite metric (defined below) has polyhedral dimension exactly eight. Its natural central point is interior to an eight-dimensional bounded face. This describes the metric itself, not the dimension of a unanimous precedence order or a majority-vote relation. It does not say the four records were independent samples.

### Why two diameters can force different coordinates

Let c=(n+1)/2 for all four physical position axes, fixed without a scan. For every name none of r_j(u)−c is zero. Its four signs specify one of 16 classes. Pair each class with its antipode. Say q such *pairs* have both classes nonempty. Take one native name from each of those 2q classes; pair complementary classes. The choices only witness a geometric lower bound and never denote candidate answer orders.

Take two of these pairs (a,b),(u,v). On a single real axis their two intervals both strictly contain c. Their summed lengths equal one of the two alternating cross sums; the other cross sum is lower by twice the positive overlap length. Two different sign classes modulo global sign agree in at least one coordinate and disagree in at least one. Consequently, upon summing over all four axes, **both** cross sums are strictly below d(a,b)+d(u,v). For the displayed frozen representatives let Γ be the least of
d(a,b)+d(u,v)−max{d(a,u)+d(b,v),d(a,v)+d(b,u)}
over the two distinct pairs.

Under any readout using the maximum of fewer than q coordinate differences, two of the q paired distances must be attained in the same coordinate. Orienting the differences on that real line shows that at least one cross sum in the proposed metric is ≥ the paired sum: one uses either (a,v),(b,u) or (a,u),(b,v) according to signs. (Equivalently, sums on the real line have no uniquely largest pairing.) If each of the six pair distances is within ε of d, it follows that **4ε≥Γ**. Exact representation is impossible. This is an obstruction even if one freely chooses all the attributes; it does not find or optimize any such attributes.

Conversely, the elementary norm identity `Σ |t_j| = max_s |Σ s_j t_j|`, with one from each opposite pair of sign vectors, gives the abstract upper bound 2^(k−1) when d is originally a sum of k absolute coordinate differences. This gives eight for four original records. Applied to a hypothetical three- or two-attribute absolute-sum reading, it gives upper bounds four and two, respectively, on the required max dimension. Thus q>4 certifies the exact sum dimension four, and q>2 excludes dimension two.

### A full-dimensional central face, not just a quartet of distances

For the original names form the finite polyhedron P={f: f_u+f_v≥d(u,v) for all u,v, including u=v}. Its tight span is the set of coordinatewise minimal f in P. Such a point has a tight incident constraint for each u (possibly f_u=0), and conversely; therefore this subset is polyhedral, a finite union of faces. At the native point f_u=Σ_j|r_j(u)−c|, equality is precisely between opposite sign classes. Equality on a single coordinate of the defining triangle inequality requires that c be between the two rank positions; their being integers and c a half-integer makes the sign test exact.

If all 16 classes occur, the tight graph of this point is the disjoint union of eight complete bipartite components. Infinitesimal changes preserving these equalities alternate a single scalar on each side of each component; the eight scalars are independent. All other inequalities are strict, so f is relatively interior to a face of dimension eight. In the whole face every name has an equality partner, and 0≤f_u≤d(u,v) for that partner; the face is bounded and consists of minimal points.

No higher-dimensional face occurs anywhere in the tight span. The norm identity places the finite d-table abstractly in an eight-dimensional max-norm space, with representatives z_u. For any minimal f, the closed axis boxes of radii f_u about z_u are pairwise intersecting by d(u,v)≤f_u+f_v. Finitely many intervals on each coordinate that intersect pairwise have a common point, hence all boxes intersect. At such a point z, the distances g_u=‖z−z_u‖∞ are ≤f_u and themselves in P, so are exactly f_u by minimality. The map z↦(‖z−z_u‖∞)_u is piecewise affine on finitely many polyhedra in eight dimensions. Its image, and therefore the tight span contained therein, cannot contain a face of dimension >8. No actual layout is needed or produced.

### Frozen receipts

`fixed/frozen-endpoints.tar.gz` (SHA256 `df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a`) inside [the old far-priority fee ledger](far-priority-fee-ledger.tar.gz), Git blob for the outer archive `202cf18ef4b50e2ab341b9697b6ac02dad2760c5`. Γ is for one deterministic set of already-existing names: in a sign class use the largest minimum clearance from the four central cuts; break ties by smallest original name. This was not optimized over centers or over competing families of witnesses.

|Panel|n|Original family|Both sides occupied, q|Exact Γ|
|---|---:|---|---:|---:|
|00|448|wide-mesh|7|84|
|01|500|chain-braid|6|10|
|02|384|window-pins|3|36|
|03|500|fee-front|6|30|
|04|426|directed-affinity|6|10|
|05|478|risk-coupled|4|6|
|06|448|wide-mesh|8|38|
|07|500|chain-braid|5|22|
|08|384|window-pins|5|38|
|09|500|fee-front|5|42|
|10|426|directed-affinity|8|20|
|11|478|risk-coupled|3|6|
|12|448|wide-mesh|8|54|
|13|500|chain-braid|3|14|
|14|384|window-pins|5|26|
|15|500|fee-front|5|56|
|16|426|directed-affinity|7|48|
|17|478|risk-coupled|4|10|
|18|448|wide-mesh|8|42|
|19|500|chain-braid|4|14|
|20|384|window-pins|7|18|
|21|500|fee-front|7|14|
|22|426|directed-affinity|6|22|
|23|478|risk-coupled|5|4|

The eight pairs of old task names in the four exact max-dimension certificates (1-based; these are edges of a matching, **not** a whole word or proposed order):
- 06: (150,407) (348,361) (169,271) (196,366) (412,261) (341,289) (266,396) (141,435).
- 10: (164,295) (369,403) (426,80) (156,23) (304,386) (395,171) (409,85) (212,196).
- 12: (281,285) (448,37) (282,149) (235,342) (378,13) (326,430) (41,3) (10,254).
- 18: (137,111) (315,387) (355,379) (172,62) (304,259) (336,86) (423,291) (176,353).

A second read used `full-native-slices.json.gz` SHA256 `0711564450056af67a4e1732eb806fa3209eef01c65ababa8b264de7e0fe6b44` and its independently stored 0-based names. On restoring the 1-based convention, all 24 values of q and Γ and all witness names agreed exactly with the direct original outputs. The original-output recomputation below prints a compact 2912-byte ASCII JSON array before its trailing newline, SHA256 `0b163e34288b8aac64d5432fe0fe09345aca8d26560e2f60913cdad4f16a2455`. The objective reviewer independently checked the four-point inequalities and both directions of the tight-span dimension statement. The remaining twenty panels' true max dimensions are **not** classified by a missing central sign class.

```python
from pathlib import Path
from itertools import combinations
from collections import Counter
import sys,tarfile,json,hashlib
p=Path(sys.argv[1])
assert hashlib.sha256(p.read_bytes()).hexdigest()=='df2fd66c23ed614b3bd06788bc9910dbf84c05bff3187d045b8102b33ae01b1a'
out=[]
with tarfile.open(p) as T:
 for rec in json.load(T.extractfile('replay/inputs.json')):
  i,n=rec['index'],rec['n'];assert n%2==0
  s=[]
  for k in ('A','B','2x','8x'):
   w=list(map(int,T.extractfile(f'replay/outputs/{i:02d}-{k}.out').read().split()))
   assert len(w)==n and set(w)==set(range(1,n+1))
   s.append({x:j for j,x in enumerate(w,1)})
  # Fixed witness rule: farthest from nearest central cut inside each signed cell;
  # first original name breaks ties, independent of any contest score.
  cells={}; counts=Counter()
  for x in range(1,n+1):
   q=[2*a[x]-n-1 for a in s];z=sum(2**j for j,v in enumerate(q) if v>0)
   counts[z]+=1;t=min(map(abs,q));key=(t,-x)
   if z not in cells or key>cells[z][0]:cells[z]=(key,x)
  pairs=[(cells[z][1],cells[15-z][1]) for z in range(8) if z in cells and 15-z in cells]
  def d(x,y):return sum(abs(a[x]-a[y]) for a in s)
  def strict_gap(P,Q):
   x,y=P;v,w=Q
   return d(x,y)+d(v,w)-max(d(x,v)+d(y,w),d(x,w)+d(y,v))
  g=min(strict_gap(P,Q) for P,Q in combinations(pairs,2));assert g>0
  out.append([i,n,rec['family'],len(pairs),g,pairs,[counts[j] for j in range(16)]])
print(json.dumps(out,separators=(',',':')))
```
