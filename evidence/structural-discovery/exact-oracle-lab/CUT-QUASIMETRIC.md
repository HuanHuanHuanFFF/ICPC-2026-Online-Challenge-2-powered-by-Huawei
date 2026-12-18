# What one physical cut implies about every other: sharp dual witnesses

Scope: two previously supplied original-DAG/window-feasible job orders P,T. This study concerns just their monotone endpoint hull's *cut transfer counts*, not unrestricted scheduling or its nonlinear score. Original global fee still has to be checked on the decoded physical words.

Put n+1 cuts around n task slots, with positions zero based. Let s(u),t(u) be the two job positions. Define an oriented nonnegative integer distance D(a,b) by
* a<b: count a≤s(u)<b≤t(u) (starting between the cuts, leaving to their right);
* a>b: count t(u)<b≤s(u)<a (starting between, leaving to their left);
* a=b: zero.

The previous Hall calculation says g[b]−g[a]≤D(a,b) for every feasible net-transfer profile. This bound is **exact**, simultaneously at all b for each fixed pivot a, even when the original precedence DAG is reinstated.

### Triangle inequality and explicit extension

D already satisfies the directed triangle inequality, not merely after taking a shortest-path closure. For a<b and a<m<b, D(a,m)+D(m,b)−D(a,b) counts contained right-moving jobs starting before m and ending at/after m but before b. If m<a, D(m,b) already includes every departure counted by D(a,b). If m>b, let I=[a,b), J=[b,m). The excess is (#departures from J)−(#arrivals in J from I), nonnegative by conservation of the number of physical slots in J. Reflection gives all cases with a>b. D(a,0)=D(a,n)=0 and D(0,b)=D(n,b)=h[b], the full parent displacement. Thus row D(a,.) is itself a realizable profile, starts with zero traffic across a and saturates every other upper bound simultaneously. Decode it by EDF with the earlier physical proof. In particular D(a,b)=max_g(g[b]−g[a]); this is not an approximation.

For any supplied intervals [L_i,U_i] at physical cuts (clip to [0,h_i] and include endpoints), one may satisfy them all iff every single interval is nonempty and **every ordered pair** meets L_j≤U_i+D(i,j). The explicitly smallest and largest extensions at any k are

  low[k]=max(0, max_i(L_i−D(k,i))),   high[k]=min(h[k], min_i(U_i+D(i,k))).

Both are attainable all at once, even if many other coordinates were never prescribed. A contradictory set of independent cut bounds therefore always has a witness of one or two cuts, regardless of n. It need not have a single-cut witness. Physical identity restrictions outside this representation, and the hard cost, are not certified by the two-cut fact.

For proposed integer exact quotas z[k] at a chosen set S, the smallest uniform integer tolerance necessary (min max error on just these coordinates) is max(0, max_k(z[k]−h[k]), max_k(−z[k]), ceil(max_{i,j}(z[j]−z[i]−D(i,j))/2)). Clipping the bands to the structural box does not introduce another obstruction since h is an attainable profile and D is nonnegative.

There is also a compact exact certificate for **how many proposed quotas must be discarded**, not only worst error. Remove individually impossible intervals. On the remaining indexed requirements put i≺j iff L_j>U_i+D(i,j). This is a strict partial order: transitivity follows from U_j≥L_j and the triangle inequality, and a cycle would force strictly increasing values. A compatible subset is exactly an antichain, by the pair criterion. Maximum bipartite matching on the transitive comparison graph returns a largest antichain and a partition into equally many chains (classical Dilworth/Kőnig). The antichain's lower/upper envelopes decode a compatible physical schedule; the chain partition proves that no physical schedule can meet any larger number. This only reconciles proposed directional cut quotas between **two given schedules**, not general objective or arbitrary job constraints.

### Where a single indivisible unit can act

D(a,b)+D(b,a)=the number of positions of [min(a,b),max(a,b)) whose original jobs leave this interval in T. Equivalently, the two cuts have identical net traffic in *every* possible profile iff the subword strictly between the cuts contains the same job set in P and T. This is also equality of the complete signed prefix discrepancy vectors 1_(P prefix)−1_(T prefix). The quotient classes are noncrossing: if a<b<c<d with [a,c) and [b,d) preserving their job sets, the intersection [b,c) does too, hence the two cut classes coincide.

In the threshold closure representation all implications preserve or lower the level. Thus each strongly connected group at level z consists of exactly one signed-discrepancy cut class G at that same z; no cycle can use a positive bound or drop one level. Conversely zero-distance groups share every level. Every cover in the lattice of integer profiles adds one to *all* cuts in one such class, and nothing else. Covers, not arbitrary physical search moves, are ranked by sum_G g[G]. Shortest cover-graph distance between two arbitrary profiles is sum_G |g[G]−p[G]|. This is distinct from the previous minimum jump count (which permits many simultaneous cover units under per-cut capacities).

A single cover need not be physically local. At 500 jobs exchange the outer pair and independently reverse 249 disjoint interior adjacent pairs between P and T. All 250 odd cuts have the same signed discrepancy. A cover can change them together while all intervening even cuts stay fixed. The two EDF words then have all 500 physical positions different; each can be certified legal at C=B. This does NOT say these physical words cannot be connected by some nonmonotone sequence using different profile states. It identifies exactly what one cover of the chosen cut coordinate means.

### Falsification frozen before reading results

Check the one-pivot extremizers, all directed triangles, cut-class interval equivalence, noncrossing, and actual Hasse edges against literal job orders on small graphs. Compare maximum antichain and minimax-tolerance reconstructions with exhaustive schedules and the lower and upper extensions, including imprecise bands, impossible singletons, and contradicting pairs without a singleton obstruction. Verify all-500 flipped example independently.

On ten frozen ordinary synthetic archives take one declared two-step lag arena at each time t≥2: P=current, T=two records earlier. The **old third donor** is the intervening record; each donor's proposed cut progress is the deficit of the number of right-type P-jobs in its prefix, relative to P. Only old states guide the physically scored max-count and minimax reconciliations, each with both extremal extensions. Compare their best score with the same two endpoints and scalar half-transfer rounding. Separately test the next actual record's counts as a retrospective description only; never score it as a blind discovery. Use all internal cuts when reporting rejection counts and identify trivially constant h=0 coordinates explicitly; report number of different signed discrepancy classes rather than counting every copy as an independent mechanism. A quota-compatible order is not necessarily the donor's identity order, or even close in true score. No production solver or CF submission.
