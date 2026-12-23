# Full-width finite negative certificate on the actual 12 development roots
Not a general impossibility theorem. The checked result is relative to the 12 exact archived native orders in the development panel. It does not apply automatically to a different native run, an earlier root on the same instance, two different displacements in interleaved cuts, adjacent endpoints from different packets, intermediate downhill states, or a result after continuation.

**Domain.** For every displacement 2≤d<n, choose *any* set U of upper physical dates in [0,n−d), not necessarily consecutive. If nonempty, require max(U)−min(U)≤d−2. Exchange each pair t,t+d for t∈U. The two bounding strips have at least one fixed guard, but every width, every offset, every number of flips and arbitrarily many holes are allowed. Add an empty no-op. Dates outside U and its translate stay fixed. No candidate capacity, basis-size, price heuristic, start-position grid or local wall limit restrict this result.

**Geometry compiled once per displacement.** A job's switch must respect both windows. For each true arrow with original positions i<j:
* If upper i is selected and j−i<d, then j must itself be an upper switch. Otherwise the new i+d lies at/after the unmoved or earlier j. If j cannot be an upper date, i is impossible.
* If lower j is selected (upper date j−d) and j−i<d, then i must itself be a lower switch (upper date i−d). If the required date does not exist, j−d is impossible.
* If j=i+d, this would reverse the arrow, so upper date i is dead.
* If both upper i and lower j are selected, their new positions are i+d and j−d. When j−i≤2d they cannot coexist. Every other orientation of that arrow is accounted for above, unchanged, or moves its endpoints farther apart. The physical span bound is an additional mutual exclusion for any two upper dates that differ by >d−2. These clauses, plus windows, are necessary and sufficient.
* Transitive implication closure of any column is its least possible geometry witness. It is individually possible iff the closure avoids dead bits/internal exclusions and fits the span. Two possible columns can coexist iff their union passes those conditions. These checks establish impossibility before the fee, not feasibility after the fee.

**A globally valid upper for the original nonlinear score.** Let X=Q_m+G_m>0 at the original budget-legal root. The supporting tangent log(1+ΔG_m/X)≤ΔG_m/X gives a numerator

    N=500000·B·ΔG_m −500000·X·ΔC − B·X·ΔR_m,

with positive common denominator 500000BX. A feasible candidate with zero final quality cannot beat a positive root either. We deliberately relax the *candidate's* hard budget, not the root's. Using the exact fee and seams in THEORY.md converts N into a binary quadratic F(x)=Σ u_i x_i + Σ b_ij x_i x_j on the geometry-compatible masks. Computing b for a pair never simultaneously feasible is unnecessary. If i⇒j, replace x_i x_j by x_i exactly; likewise j⇒i.

Introduce two independent labelings A,U. Each must obey positive implications. If i,j exclude each other, enforce A_i U_j=A_j U_i=0, not two separate exclusions. Upper-bound 2F by maximizing

    Σ u_i(A_i+U_i)
    +Σ_(b≥0) b(A_i A_j+U_i U_j)
    +Σ_(b<0) b(A_i U_j+U_i A_j).

Every allowed original x lifts to A=U=x; the larger domain can only overestimate. Write Y_i=1−U_i: all quadratic coefficients on (A,Y) are now nonnegative, and all hard limits are directed implications. A positive b z_i z_j is b z_i−b z_i(1−z_j), exactly represented by a unary and a directed cut edge. A standard s-t min-cut therefore computes the relaxed maximum in polynomial time. Two prefix/suffix implication spines enforce all long-distance incompatibilities without quadratic many infinite edges. Entire arithmetic uses signed 128-bit integers; even an incomplete *feasible* flow would retain an upper bound. This is a bound for the specified contest-calendar domain, not a general exact solver. The tool can optionally split by the first active date; the 12-root result did not need this tightening.

**Result.** [Full integer evidence per graph](bound-develop-pre.json): all 12 roots had numerator upper exactly 0 on *every* d. Zero is attained by the empty mask. Thus no qualifying geometry/budget-feasible order beats these exact roots. Collectively 1,968 root/offset pairs admitted at least one nonempty mask, 171,888 individual switch supports were feasible before budget, and there were 4,150,434 free nonzero pair terms after logical simplifications. Unlike the heuristic's 0/12, this excludes the entire domain on those twelve roots. It also excludes independently combining packets on disjoint physical spans with fixed guard endpoints between them: their original ΔC, ΔG, ΔR and therefore tangent numerators add. It does not exclude genuinely interleaving packets at different offsets or interactions between touching endpoints.

**Checks.** [C++ original-arrangement audit](bound-micro.json) checked 15,535 bounded masks across 80 separately seeded graphs, with true window/DAG and original-order recomputation; none exceeded the bound. [Independent Python double-cover oracle](double-oracle.json) used 160 additional graphs with several heterogeneous/flat fee and DAG/window regimes: it recovers implications, exclusions and pair coefficients solely by original full-order enumeration, *without using either formula or max-flow*. It enumerates both copies of the labels directly with Python integers and exactly matches the C++ integer maximum. 69,730 doubled assignments, 2,244 physical feasible masks, 577 nonzero free interactions, 15 strict relaxation gaps (so the relaxation is not simply an exact optimizer in disguise).

**Reproduce.** From this directory, compile `g++ -O2 -std=c++23 fold_bound.cpp -o /tmp/duplex-bound`. Then:
~~~sh
python3 bound_check.py micro --split --count 80 --binary /tmp/duplex-bound --tmp /tmp/duplex-check --out /tmp/micro-bound.json
python3 verify_double.py --count 160 --binary /tmp/duplex-bound --tmp /tmp/duplex-check
python3 bound_check.py dev --binary /tmp/duplex-bound --dev /tmp/cf2291a-validation-1219/dev --tmp /tmp/duplex-check --out /tmp/large-bound.json
~~~
