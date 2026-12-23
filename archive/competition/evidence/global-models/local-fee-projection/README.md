# What can any local observation of the permutation tell a true invoice?

**Object.** The native order-sensitive part of CF2291A is
\(F(\pi)=\sum_{s<t}O_{\pi_s}p_{\pi_t}\). The fixed invoice constant can be restored to any predictor. We distinguish a stationary task-pair table shared by many physical sites, a distinct table per physical site pair, and an arbitrary nonlinear table on every complete local observation. Their limits are not the same. In the unrestricted uniform permutation ensemble (or a fixed type occurrence word), however, the last and the second have exactly the same minimum mean-square invoice error if they observe the same pairs of sites. This is about the native invoice, not about the contest's adjacent rewards/risks.

**Read evidence carefully.** Positive pointwise identities restrict to every original DAG/date/budget domain. An impossibility, projection error or distribution in the unrestricted/typed experiment need not survive an arbitrary native DAG/date/budget restriction. The preceding sibling `hard-local-parity` separately gives a six-order, original n=500 legal-geometry certificate with an actual hard B barrier, diameter 32. Nothing here says the exact invoice is computationally expensive: one prefix sum evaluates it in linear time. We measure the limits of replacing that changing prefix state by static local prices.

## 1. Native area and a finite covariance identity

Write \(v_i=(O_i,p_i),\;\mu=m^{-1}\sum_i v_i,\;w_i=v_i-\mu,\;D_{ij}=\det(w_i,w_j)\).
The previous `fee-area-rank` package proves \(F=L_*+X(\Gamma,D)\), where \(L_*\) is constant plus a definite task-by-seat tariff and \(\Gamma_{st}=1/2\) for \(s<t\), extended skew-symmetrically. For arbitrary skew site and identity matrices define
\[
 X(A,H)=\sum_{s<t} A_{st}H_{\pi_s\pi_t},\quad
 \langle A,B\rangle=\sum_{s<t} A_{st}B_{st}.
\]
Use \(m\ge3\). For a skew matrix put \(r_s=\sum_t A_{st}\), and
\(A^\circ_{st}=A_{st}-(r_s-r_t)/m\). This is Euclidean projection onto skew matrices with zero row sums; its nullspace is the vertex gradients. Let \(d=(m-1)(m-2)/2\). For zero-row skew label matrices \(D,H\), and uniform label permutations,
\[
  \mathbf E[X(A,D)X(B,H)]=
  \langle A^\circ,B^\circ\rangle\langle D,H\rangle/d . \tag{1}
\]
**Proof.** Orient the edges of the complete position graph with incidence matrix M (+1 at early, −1 at late). The edge covariance for assigning D,H at endpoints of two edges is \((I-M^TM/m)\langle D,H\rangle/d\). On a repeated edge the average is \(2\langle D,H\rangle/(m(m-1))\); on edges sharing a tail or head it is minus that divided by \(m-2\), by the zero row sums, with reversed relative orientation changing the sign. For two disjoint edges it is zero by swapping the labels on one edge. These exhaust all entries. A label gradient contributes only a unary tariff. For a symmetric label matrix the expectation against the skew zero-row D term is zero: the same-edge sum cancels by reversal; for edges sharing a vertex, sum over the other available endpoint, then use the zero rows and skew/symmetric cancellation. For disjoint edges swap the endpoints of the D edge. Likewise by zero row sums each native centered statistic has mean zero conditional on any single label at any seat. This proves no missing symmetric/unary opportunity.

Suppose pattern \(J_f\) collects a set of increasing sites, and every pattern may use its own completely arbitrary directed identity table \(H_f\), shared across sites of that pattern. The constant, all unary tables and even overlaps among patterns are permitted. Project \(\Gamma^\circ\) onto the span of \(J_f^\circ\), with coefficients \(a_f\). The optimal predictor is \(L_*+\sum_f a_f X(J_f,D)\); its native minimum MSE is
\[
    \frac{\|D\|^2}{d}\operatorname{dist}^2
       (\Gamma^\circ,\operatorname{span}_f J_f^\circ).           \tag{2}
\]
Indeed (1) makes the residual orthogonal to every arbitrary label matrix in every pattern, including projections perpendicular to D; least squares now gives minimality. The normalized placement-only geometry norm is \(d/12\).

## 2. Exact value for stationary lag prices

For a lag d, \(J_d(s,t)=1[t-s=d]\). Put \(b_d=(m-d)(m-2d)/(2m)\) and
\[
 G_{de}=(m-d)1_{d=e}-2\min(d,m-d,e,m-e)/m .
\]
These are exactly the inner products of the centered target/patterns; to obtain them observe that the row sum of \(J_d\) is +1 on its first \(\min(d,m-d)\) sites, −1 on its last that many, and zero elsewhere. Solve \(Ga=b\); the squared residual geometry norm is \(d_{space}/12-b^Ta\) with \(d_{space}=(m-1)(m-2)/2\). Singular Gram systems are harmless.

A **single shared directed adjacency table**, unrestricted in label identities and used alongside arbitrary seat tariffs, optimally takes \(a_1D_{ij}\) with \(a_1=(m-1)/(2(m+1))\). The remaining fraction of placement-only residual variance is exactly \((m-2)(m-3)/(m(m+1))\). Thus a full native directed-neighbor table can explain only **1.19520958%** of that variance at m=500, on unrestricted permutations with noncollinear native data. For stationary lag radii 1,2,4,8,16,32 the explained fractions are respectively about .01195210, .02378491, .04709650, .09232984, .17744273, .32782067.

For noncollinear native data a family of stationary pair-by-lag tables is *exact pointwise* iff at most one lag in \(1,\dots,m-1\) is omitted. Proof: if the remaining position kernel is a gradient, its value is constant along each diagonal. On the first diagonal the vertex potential has a constant first difference c, so every unquoted lag d requires \(dc=1/2\). Two distinct missing distances cannot do that. With one missing distance use \(c=1/(2d)\) and set every supplied coefficient to \(1/2-d'c\); with no missing lag use all \(1/2\). Hence contiguous lag coverage must reach 498 at m=500. This particular stationary necessity is **not** asserted for unrestricted higher-order stationary substring scores.

## 3. Position-specific pair sites, or arbitrary nonlinear window observations

Let a distinct arbitrary table be available at each observed site pair, and let H be the graph of **missing** pairs, oriented in increasing position order. Geometry (2) reduces to
\[
     \min_u\sum_{(s,t)\in H}(1/2-u_s+u_t)^2.             \tag{3}
\]
Indeed subtracting a gradient does not affect (2); on each furnished pair a separate coefficient kills the residual exactly. This is ordinary vertex least squares on the missing graph. For noncollinear data the fee is representable exactly iff there is an integer grading \(f_s-f_t=1\) on all missing increasing edges. Equivalently, every undirected missing cycle has equal numbers of forward and backward steps. Propagate unit jumps on a spanning forest; non-forest edges give precisely these tests. For affine-collinear data D=0 and no observations are needed.

**Nonlinear windows add nothing beyond pair coverage.** Let \(\mathcal W\) be any prespecified family of subsets (not necessarily contiguous). We may now add an arbitrary function of the *complete labeled tuple* in each subset, different for each subset, with unbounded table sizes and all nonlinear terms. Define observed pairs to be those contained together in ANY one of these sets. Its optimal MSE is still exactly (2)–(3), with the same optimal predictor. Proof: for any skew site kernel A and any single S, put \(q=m-|S|\) and \(a_s=\sum_{t\notin S}A_{st}\). Conditional on the full contents of S when q>0,
\[
 E[X(A,D)\mid\pi_S]=
 \sum_{s<t\in S}(A_{st}-(a_s-a_t)/q)D_{\pi_s\pi_t}. \tag{4}
\]
Outside–outside terms average to zero by antisymmetry. For a mixed pair with known label i, its other endpoint has mean \(-\sum_{k\in\pi_S}D_{ik}/q\) by zero rows; grouping the two known endpoints gives (4). For q=0 the original statistic itself is a sum of pair functions inside S. The residual of the best pair-shadow projection is still an X statistic. It is orthogonal to every pair function in S, hence to its own conditional expectation (4). Its conditional expectation therefore vanishes. Every arbitrary function on S is orthogonal to this residual, for each S separately, proving the claim. It is valid for arbitrary cardinalities, intersections and separate physical position-dependent lookups.

**Sharp combinatorics.** A gradable missing graph is bipartite by parity, so at most \(\lfloor m^2/4\rfloor\) pairs can be omitted. Omit all early-half→late-half pairs to attain equality; at least \(\lfloor(m-1)^2/4\rfloor\) co-observed physical pairs are necessary in the noncollinear case (62,250 at m=500). For all intervals of diameter r, exactness holds iff \(m\le2r+2\) (r=249 at m=500). If not, the missing triangle \(0,r+1,2r+2\) is ungradable. If yes, every missing edge starts at \(i\le r\) and finishes at \(j>r\), a grading. The latter has a simple native explanation: inside either half compute each native subtotal, and cross charge is \(O_{first}(p_{total}-p_{first})\), a nonlinear function of the first half alone. A missing triangle is not necessary: at m=4, missing pairs 01,12,23,03 form an unbalanced square of three forward steps and one back step, even though every triple of sites contains a co-observed pair.

**Certified magnitude at m=500.** For arbitrary nonlinear physical interval tables of diameter r=1,2,4,8,16,32,64 the respective explained fractions of the placement-only residual variance are .0119520960, .0237849109, .0470965123, .0923300030, .1774448906, .3278500990, .5609489777. They need not be equal to stationary lag fractions; the gain from physical specialization is small at short radii on the uniform ensemble. These are exact-to-displayed-digit enclosures, not fitted estimates. With observed graph Laplacian \(L_G\), the missing \(L_H=mI-11^T-L_G\) has gap at least \(m-4r>0\) on mean-zero vectors for these radii. Starting at zero, iterate \(u\leftarrow(b+L_Gu)/m\) with \(b_i=(out_H-in_H)/2\). At any rational iterate the value of (3) lies between its current objective minus \(\|L_Hu-b\|^2/(m-4r)\) and the current objective. The JSON stores exact interval endpoints; even the widest normalized enclosure is below 3e−47.

## 4. A localizable signed witness and genuine uniform-error obstruction

Let an unbalanced **simple** missing cycle of length k have signed forward/back imbalance \(\delta\ne0\), and let three independently movable labels a,b,c have \(\tau=\det(v_b-v_a,v_c-v_a)\ne0\). Fix all other physical seats outside the cycle and all labels used on its k positions, including these three. Terms crossing the fixed exterior are unary. On this k! domain let T be the skew circulation placing +1 on a→b→c→a and let A be the +1 circulation along the position cycle. Assign each physical permutation the signed integer mass \(Z=X(A,T)\). Every supplied observed window intersects the cycle in an independent set. By zero row sums, on that known set both the internal coefficients and the external-row sums in (4) vanish. Hence Z annihilates every complete window marginal and all seat marginals exactly. But by (1),
\[
 E[FZ]=\delta\tau/((k-1)(k-2)),\qquad E|Z|=6/(k-1).
\]
The second equality is direct: among the marked three labels all cycle edges connecting two of them contribute with the same sign (there are at most two except on a triangle), and a given cycle edge connects two with probability \(6/(k(k-1))\). Thus the best uniform worst-case error of **any** sum of allowed nonlinear window tables is at least \(|\delta\tau|/(6(k-2))\) on this domain. No enumeration of m! permutations is required for the certificate. With any fixed noncollinear data and unrestricted seats, the length of a shortest unbalanced missing cycle is exactly the minimum number of movable *sites* needed to exhibit any nonrepresentable restriction: fewer sites induce no unbalanced cycle, so their subslice has an exact tariff. This algebraic fee lower bound by itself does not imply impossibility of a threshold classification for an already-fixed B.

## 5. Fixed physical type chronology

Independently permute identities among each type's occurrence sites. Center real task vectors within each type (cf. `fee-weave-variance`); within-type native data are the skew zero-row D above. Distinct types A,B with a,b occurrences have rectangular \(D^{AB}_{ij}=\det(w_{Ai},w_{Bj})\), with zero row/column sums. Their residual is \(\sum (1[A_s<B_t])D^{AB}_{\pi_s,\pi_t}\); the missing additive −1/2 cancels by zero sums. These within/between components are orthogonal: for a label class present only once in a product integrate its independent centered argument; similarly within vs cross. The arbitrary state-independent intercept/rank parts are already captured by unary tariffs.

For stationary identity adjacency prices split by physical type (the task identity determines it), project within types using section 1 on the corresponding genuinely adjacent occurrence pairs. For a type pair A,B, let \(P_a=I-11^T/a\), \(K_{st}=1[A_s<B_t]\), \(J^+_{st}=1[A_s+1=B_t]\), \(J^-_{st}=1[B_t+1=A_s]\) using physical positions. Project \(P_aKP_b\) onto the span of \(P_aJ^+P_b,P_aJ^-P_b\). The residual squared norm multiplied by \(\|D^{AB}\|_F^2/((a-1)(b-1))\) is this pair's minimum MSE; use the fitted coefficients times D in the correspondingly oriented label tables (for backward B→A, tabulate with A-label index first). The rectangular covariance identity follows by sampling a uniform label at a site and a distinct one at another; the row covariance of an assigned zero-sum vector is its inner product times \(P_a/(a-1)\), and the two types permute independently. Singleton classes have zero centered data and contribute zero. For physical \(ABAB\ldots AB\) repeated m times each, the fraction of cross variance unexplained by shared adjacency is \(((m-2)/(m+1))^2\); fitted slopes for m≥3 are \(\pm m/(2(m+1))\). One can verify directly from \(K_{ij}=1[i\le j]\), \(J^+=I\), and \(J^-\) the first subdiagonal.

For arbitrary position-specific nonlinear windows, take the same pair shadow. Within each type use (3) on the induced missing occurrence graph. Between A,B only the missing-slot bipartite graph M matters:
\[
 \mathrm{geometry}_{AB}=\min_{u,v}\sum_{(s,t)\in M}(K_{st}-u_s-v_t)^2.
\]
It vanishes iff the alternating sum of K is zero around every undirected missing bipartite cycle. This is the standard solve-by-propagation argument on vertex potentials, with an opposite side sign. These zero tests are required exactly for data components of nonzero norm. Nonlinear optimality extends by conditioning on each type independently: for any unobserved label of one type its mean centered vector is the negative sum of the observed centered labels divided by the unobserved count. A cross determinant conditioned on a local tuple is thus a sum of observed pair determinants by bilinearity and independent completions. If a type is completely observed there are no mixed or missing terms for it; single-type terms use (4). Orthogonality to all shadow pairs suffices again. Summing the separate minimum variances is exact.

## 6. Verification and nonclaims

* `projection.py`, `projection_check.py`, `local-l2-audit.json`: 62 unrestricted raw cases/16,536 permutations, and 104 typed cases/8,675 permutations. Calculations in exact rational arithmetic. Orthogonality to all 3,224 and 2,367 independent directed lookup coordinates, respectively, in addition to unaries. 1,096 possible small physical graphs and 348 radius conditions verified.
* `window_projection_check.py`, `nonlinear-windows-audit.json`: independent direct all-observation validation: 40 unrestricted cases/26,016 labeled orders, 82 type-clock cases/8,394 orders; all 20,503 fibers of all entire labeled window observations have exactly zero raw residual sum. This expressly tests nonlinear, possibly non-contiguous, overlapping, empty, nearly full, and full windows; not just pair-feature covariance.
* `missing_cycle_trades.py`, `missing-cycle-trades.json`: directly balances all maximal window marginals for 39 small missing cycles (22,950 real orders, 8,577 complete labeled fibers); exact raw fee contrast, positive mass, and minimax bound checked. 31 nonzero trials, the remainder balanced/degenerate controls.
* `radius_envelopes.py`, `radius-envelopes.json`: exact rational m=500 geometry-only error brackets, no CF benchmarking or ordinary/hidden test claims.
* `PositionGraph.lean`, `lean-check.txt`: Lean 4.19.0 + Std checks the physical radius iff, parity obstruction, stationary adjacent-lag obstruction, finite least-squares square identity, no sorry/admit/new axioms. The broad covariance, nonlinear projection and quantitative witness results here are **paper theorems plus independent finite checks**, not claimed Lean-certified as a whole.
* Reproduce inside this directory with `python -B projection_check.py`, `python -B window_projection_check.py`, `python -B missing_cycle_trades.py`, `python -B radius_envelopes.py`. Tiny scripts import two prior sibling research modules. No third-party source and no raw ordinary solver comparison.
