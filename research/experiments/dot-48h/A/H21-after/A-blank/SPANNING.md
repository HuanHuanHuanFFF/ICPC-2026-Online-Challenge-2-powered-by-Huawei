# SPANNING: exact locality and true-score optimization under the individual hard budget

After H14. Hand proof only. APERTURE.md characterized the full ideal family of a fixed position-monotone script. Its elementary-event test cannot simply ignore corners above budget. This note gives the **complete hard-budget analogue**, using path rectangles of arbitrary size. When the two raw and logarithmic tests both pass, it also gives an exact linear-work optimizer for the nonlinear score subject to the budget, without a Pareto frontier.

## 1. A path theorem with one resource

Use a layered source-to-sink DAG, possibly with parallel edges, with additive fee C. An admissible path is any source-to-sink path costing at most B. All structural requirements are already enforced by this DAG. Costs may have either sign; zero-length paths at the ends are allowed. Assume there is at least one admissible complete path.

At a common vertex v, combine prefixes A,A' ending there and suffixes Z,Z' starting there. A rectangle is admissible when all four combined paths are. A real function H on admissible paths is **edge additive** if it is a constant plus a sum of edge prices, with no constraint on the prices of inadmissible paths.

**Theorem.** H is edge additive on this domain iff

    H(AZ)+H(A'Z') = H(AZ')+H(A'Z)

in every admissible rectangle. It suffices to test rectangles with A' and Z' fixed at a single cheapest prefix P_v and cheapest suffix S_v at each vertex.

Necessity is cancellation. For sufficiency, mark an edge e:u→v live exactly if C(P_u)+C(e)+C(S_v)≤B. This is equivalent to its use by an admissible path. On a live edge assign

    w_e = H(P_u e S_v) − H(P_u S_u).

All values in this formula are defined. If A is any prefix to u of an admissible path using e next, then A e S_v, A S_u, P_u e S_v, P_u S_u are all admissible by the choices of cheapest representatives. The anchored rectangle at u yields

    H(A e S_v) − H(A S_u) = w_e.

Sum along the given path. All replacements telescope to H(path)−H(S_source), proving the representation. Dead edge prices can be zero. The reason this works with one fee cap is the nested compatibility of prefixes and suffixes ordered by their fees; no budget digit was added to the graph. ∎

## 2. The actual objectives and two cheapest distinct labels

Put U=Q+G, D=C/B+.002E, with G,E the total adjacency gain and risk. The raw objective is T=U exp(−D); the positive normalizing constant is immaterial. Where U>0 let H=log U−D. Attach the fixed Q to the initial side. All three totals G,D,C are additive. In a slot graph from SEXTANT.md the fee can be charged by the prefix-set/entering-job formula, or by event-owner charges. Adjacency is an edge cost including the preceding job. Consecutive segments share only their endpoint, **not** any contributions; count each incoming transition once.

A full path with U=0 need not cause any ambiguity in the raw test. For the logarithmic statement assume U>0 on all admissible paths. If Q=0 this can be checked by the minimum fee using only zero-gain links; all input gains are nonnegative.

For any additive label L on paths write a_L(v) for the cheapest prefix whose L differs from L(P_v), and b_L(v) for the cheapest suffix whose L differs from L(S_v). Here and below the symbols denote **fees**, with infinity when absent. We need L=G, D or the vector (G,D). Each can be computed in linear graph work by keeping a cheapest path and a cheapest path of a different label at each vertex. On extending along one common edge, labels are shifted by the same amount. If a discarded path would give a label different from the chosen anchor at the new vertex, at least one of the two propagated distinct labels would also differ and cost no more. If there was only one label at the parent it is already represented. This is also a proof by induction, with arbitrary fixed tie-breaking for cheapest representatives. Compute suffixes in reverse.

Exact comparison of D uses the integer numerator 500000 C + B E_milli over common denominator 500000 B. Use sufficiently wide integer arithmetic. No comparison of transcendental scores is required by the locality tests.

### Log test

An anchored admissible rectangle has nonzero mixed difference for H exactly when the prefix gain differs from its anchor and the suffix gain differs from its anchor. The −D term cancels and the remaining log identity is that of APERTURE.md §1. Hence H admits an edge tariff iff

    a_G(v) + b_G(v) > B          at every v.

Indeed an inequality failure yields an affordable combination of the two differing witnesses. Replacing either by its cheaper anchor preserves affordability, giving all four corners.

### Raw test

Write A₀=P_v, Z₀=S_v. Put U₀=U(A₀ Z₀). Let the differences from the anchors of prefix and suffix gain be a,b, and those of D be d,h. After dividing by the positive baseline exponential the raw mixed difference equals

    U₀ − (U₀+a) exp(−d) − (U₀+b) exp(−h) + (U₀+a+b) exp(−d−h).

If d,h are both nonzero, this is nonzero whenever the four nonnegative numerators are not all zero. In fact if U₀>0 the coefficient at exponent 0 is positive. If U₀=0 and some numerator is positive, U₀+a+b>0 and the coefficient at exponent −d−h is positive. Neither of these positive terms can share its exponent with either of the two subtracted terms, since d,h are nonzero. Use the rational exponential lemma proved in APERTURE.md §4. If d or h is zero, direct factorization gives a(exp(−h)−1) or b(exp(−d)−1).

Consequently the raw test fails precisely when at some v at least one of

    a_D(v) + b_G(v) ≤ B,
    a_G(v) + b_D(v) ≤ B,
    a_D(v) + b_D(v) ≤ B   and   U(P_v S_v)>0

holds. This version includes zero-score paths. For positive U the third condition needs only the fee comparison.

### Simultaneous test and exact optimization

Assume U>0 on admissible paths and write Z=(G,D) as a feature vector. The log and raw tests **both** pass iff

    a_Z(v) + b_Z(v) > B         for all v.                         (1)

Indeed a_Z=min(a_G,a_D), similarly for b_Z. The four scalar comparisons in the two tests are exactly (1).

Under (1), any admissible complete path has, at every vertex, its prefix feature equal to that of the cheapest representative **or** its suffix feature equal to that of the cheapest representative. Otherwise its cost would be at least a_Z+b_Z. The prefix assertion holds at the source and the suffix assertion at the sink. Thus there exists an edge u→v where the prefix is represented at u and the suffix is represented at v: take the edge into the first vertex where the prefix fails, or the last edge if it never fails. The zero-edge graph is trivial.

For that edge the path P_u e S_v is affordable and has **the same full (G,D)**. Thus every possible true score is already represented by one of the at most |edges| cheapest bridges P_u e S_v. Evaluate these live bridges and return a best one. This is exact for the nonlinear score and the hard budget in linear graph work, using comparisons of actual scores (not just of their tangents). Equal raw scores of different features can be handled by the usual high-precision precautions. The certificate (1) is sufficient for this optimizer, not claimed necessary for bridge coverage in isolation.

For the single-script graph this test, the failure witnesses, tariff construction, and this conditional exact optimization all require O(n²) arithmetic work. The time bound for evaluating real functions is an arithmetic count, not a guarantee for distinguishing arbitrarily close floating-point values. A constructed additive edge tariff can be projected to ordinary physical directed links using SEXTANT.md on the full graph with arbitrary extensions of the live-edge prices. Conversely physical link additivity implies edge additivity, so the tests are also exact tests for those **physical** tariffs in this script family.

## 3. Exact minimum word length with the cap, without building exponential contexts

For k-local physical words in TELESCOPE.md, retain strings of k−1 consecutive slot stages as states, using overlaps as edges. Include source/terminal edges to the initial/final strings. Every real path corresponds to precisely one path of this context graph. Existing additive totals can be charged once, with the initial string carrying its internal costs.

Edge additivity on admissible context paths is equivalent to k-local physical representability there: physical words give such edge costs directly. Conversely apply §1 on the restricted domain, extend the prices to unused context edges, and invoke the full-family stage-word inverse of TELESCOPE.md. This also covers initial or terminal string prices of length k−1.

A nontrivial rectangle in the context graph shares a middle string M of k−1 stages. Let its first stage be s, last stage t, with slot(t)−slot(s)=k−2. The paths are A M Z, where A ends at s, M contributes only the transitions after s through t, and Z starts just after t. The differing prefixes and suffixes and their affordable combinations can now be tested on the **original** graph. For H a failure at this middle string is exactly

    a_G(s) + C(M) + b_G(t) ≤ B.

For T use the three tests above with a at s, b at t and C(M) added once. In the last test the positivity condition becomes U(P_s M S_t)>0. This formulation handles any tied cheapest prefixes/suffixes by fixing the anchor at a given middle string to use P_s and S_t.

For each possible starting slot i initialize labels on its stages s by a_L(s). Sweep forward by cheapest-path relaxation. At every later slot j, including i itself, test the propagated values plus b_{L'}(t) at all stages t of that slot. This detects precisely the affordable differing rectangles of span j−i. For the raw D,D test with possible zero gains, keep a Boolean for whether the initial prefix and M have accumulated a strictly positive numerator; update by OR with positive gain and include S_t's positivity at the test. The input gains are nonnegative. Only a constant number of sweeps per starting layer is needed.

Each detected failure excludes k=j−i+2. A failure for a larger k automatically excludes smaller k. Thus the least length from 2 to n is 2 if there is no failure, otherwise one plus the largest failed k. Work O(n³), storage O(n²) including the original graph. No context graph is actually generated for this radius calculation. Explicit construction of large-word tariffs can still be expensive.

## 4. Why the budget qualification is substantive

The elementary co-enabled test of TELESCOPE.md alone is not sufficient if only four **affordable elementary** corners are tested. Consider two separated three-job gadgets with respective windows [1,3] and [5,7], separated by job 4 fixed at rank 4. Let p_i=q_i=L₀=1. In each gadget the local reference is a b c with O_a=1,O_b=2,O_c=0. The two-event script swaps its first pair then its last pair, giving a b c → b a c → b c a; positions are monotone. Use both gadgets independently and set B equal to the initial fee 33. Cross-gadget fee is constant. Each gadget's three local cross terms are 4,5,4. Hence exactly the two endpoint states of each gadget are affordable in this family, giving four global affordable orders, with **no** elementary affordable exchange between them.

Take Q_i=1, all risks zero, and value 1 only on c→a inside either gadget. The four numerators are 7,8,8,9. Their log mixed difference is log(63/64)≠0. The separated common-slot rectangle at job 4 detects it immediately. This is a witness about the chosen script, not a claim that no other structural orders exist in the original input.

The general two-sided bridge idea when (1) fails, including safe bounds from dropped states, is developed in CAUSEWAY.md.

