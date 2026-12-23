# Is a profitable coalition really indivisible?

This is about finite calendars whose only choices are disjoint two-job orientations. It makes no assertion about unrestricted optimization. Even in that finite chart there are three different statements: a single swap loses; every small group loses; every proper subset, however large, loses. Also report the size of the remaining true gain. Knowing the answer in a generated example is not forecasting an improving native candidate.

## A test using the true scoring units

Let P be a positive-grade root, T a winning word, and partition its changes into A and B. Suppose the original C, total quality and risk are each **exactly additive between these two sides**. This holds for two separated runs when no boundary term touches both, and also if the actual physical seam's two-by-two mixed S and R differences are both zero. The original DAG, dates and hard B must be checked on all four words; “A+B is valid” is insufficient. Write q for the positive root quality Q+G, and a,b for the two changes in quality. If the qualities of all four words are positive, then exactly
```
score(T) score(P) / (score(A) score(B))
 = q(q+a+b) / [(q+a)(q+b)]
 = 1 / [1+ab/{q(q+a+b)}].
```
The original exponentiated fee and risk cancel between numerator and denominator. This is the two-by-two physical factorization of [the component score](true-score-composition.md), applied to strict improvements. If neither A nor B beats P yet T does, then **a and b must have opposite signs**, and log(score(T)/score(P)) cannot exceed −log(1+ab/[q(q+a+b)]). Consequently a coalition that genuinely needs every change in the presence of componentwise additivity and an inactive cap must pass this test for *every* proper bipartition, including a component versus its complement. A single partition with same-sign or zero changes contradicts the all-or-nothing explanation. Actual nonzero mixed seams, an illegal proper subset, or a zero-quality partial need separate tests; the strictly positive ratio is not silently assigned to any of those.

## Two generated native controls, intentionally different

**Large gain, short profitable nucleus.** In the [250-cell physical chain](../raw/parity-shadow-fixtures.json), every unflipped/unflipped interface is worth A=75, flipped/flipped is B=100, and mixed is 0; original cost and risk are constant. Among exactly k flipped cells, 0<k<250, an end-attached run maximizes gain at (B−A)k−B. Indeed, for t runs and e selected endpoints the gain is (B−A)k−(A+B)t+Ae; each extra run costs at least B. All choices with up to three flips lose; four can tie; five can already strictly improve. Flipping all 250 gains 12.46871 original points. This positive control alone cannot establish that a large indivisible set is needed. In this *same* family, if no k changes can improve, B−A≤B/k, so delaying the profitable nucleus limits the full attainable gain; it is not a general bound on the competition.

**Genuine 250-change necessity, very small gain.** There are 249 equal ordinary switches and one key. Absolute windows allow either order in each two-job cell and nothing else. No precedence edges, no shared S/R contributions, every permutation in the cube below half the native fee cap. Each ordinary flip adds 0.4 quality units and 1 risk unit; the key removes 99.6 quality units, saves 498,000 original cost units and cuts risk by .001, at B=1,000,000. The root's total quality is 200. For k ordinary flips and key bit s, the exact true log score ratio is
```
z=(k−249s)/500,   log(score(k,s)/score(0,0))=log(1+z)−z+.000002 s.
```
Without the key, every nonempty choice loses strictly. With it, k≤248 gives z≤−.002 and −.002−log(.998) > .000002, so even the best proper subset loses. At (249,1) the quality is exactly restored and the full true gain is a factor exp(.000002). No hard budget, mixed seam, unsafe intermediate, or approximate test explains this. All three unnormalized ingredients are individually additive; all-or-nothing comes from compensation and the original score curvature, not the all-coordinate adverse-regime witness in M's T657. This is an existence example, at a sub-micro original-point increase, not a reason to expect a meaningful gain near a contest-strength root. [Native input](../raw/disconnected-log-synergy-500.in.gz), [independent original-grader/80-digit orbit check](../raw/disconnected-log-synergy.json), [all 500 symmetry representatives](../raw/disconnected-log-synergy-rows.json.gz), [fixture source](../tests/disconnected_gain.py).

For ordinary roots [the separately registered readout](../tests/RUN-GAIN.md) checks literal original endpoints and compensating partitions, rather than treating either manufactured mechanism as prevalent.

The [many-component magnitude ceiling](indispensable-gain-cap.md) turns that strong all-proper-subset quantifier into a bound in actual original points, without solving for a new word.

For a known candidate whose switched neighbors *do* share a seam, a useful audit rather than an error diagnosis is still exact. Let q be original root quality, Δg_i the singleton total-quality changes, Δg_T the full quality change, and h(x)=x−log(1+x). For each adjacent switched pair use its literal four-corner mixed original quality/risk differences J_G,J_R (all quantities in consistent units; γ=.002 when risk uses original units). Costs are always independently additive on these disjoint equal-slot exchanges. Then
```
log(S_T/S_P) = Σ_i log(S_i/S_P) + Σ_i h(Δg_i/q) − h(Δg_T/q)
             + Σ_adjacent switched pairs (J_G/q − γ·J_R).
```
It follows by expanding the tangent at this actual root and subtracting its exact logarithmic error. Use only strictly positive original scores passing the hard cap; if a singleton is inadmissible, it has no such log ratio and one cannot re-label gate closure as an adjacency interaction. The last sum is a **measured mixed interaction**, not simply the existence of two geographically adjacent changes.

**Reality check on archived strong words.** For all 506 ordinary complete single-parity domains, the native fixed chart's exact best original score required at most one adjacent swap. In the 488 proved unique-root cases none improves. In the other 18, the literal best single reaches the *entire* certified chart optimum exactly (six fresh, twelve H10). This is materially stronger than “few of the tested subsets improved”: all combinations, not just the ones we sampled, were accounted for by prior finite-domain certificates. The two native controls distinguish this negative from algorithmic insensitivity to synergy. [Fresh](../raw/run-gain-fresh-summary.json), [H10](../raw/run-gain-h10-summary.json), [per-chart H10](../raw/run-gain-h10-records.json.gz).
