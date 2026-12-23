# What the four actual endpoint histograms do not identify

**Object.** Twenty-four frozen, self-generated contest inputs, each with four saved complete valid words: ordinary A, B, 2× and 8×. Let K be the originally higher-scoring of A and B on that input; K is never reselected. L is the existing 8× word (originally 20 wins / 4 losses vs K; not an equal-time comparison). No other permutations or hidden inputs are used. Edges here are directed adjacent pairs in the words, not precedence arcs. The native quality of an edge is an integer in 0..100000 thousandths, its risk in 0..1000 thousandths.

A statement like “L has more edges that are **both** high-quality and low-risk” is not the same as L having good quality and risk histograms separately. We keep the *entire separate histograms*, not just means, and test which joint conclusions they actually force. We do not dispute the original matrix or the count read directly from it. The modified matrices below are information/attribution witnesses, not predictions about inputs in the competition.

## Simultaneously sharp bounds on the observed physical arc set

Assign each observed arc its four membership bits in (A,B,2×,L). Within one membership class we may permute its actual native risk entries while leaving each cell's quality unchanged. Each swap changes neither the separate histograms in any of the four words nor the graph-wide separate histograms, including unobserved entries (not touched). Fees, windows, precedence, jobs, budget and all four raw scores are identical, even after any independent recalibration of quality and risk. The list of original task names and membership bits remains fixed.

In a class g with n arcs, define a=#(S≥s), b=#(R≤r). The number of qualifying joint arcs is between l=max(0,a+b−n) and u=min(a,b). Write c=1{L uses g}−1{K uses g}. The tight lower bound for D=#qualifying(L)−#qualifying(K) sums c·l for positive c and c·u for negative c; the upper bound interchanges them.

These are **not unrelated threshold-specific witnesses**. Assign the smallest risks to the largest qualities to attain u at every threshold simultaneously: the two selected sets are nested. Same-direction sorting of risk and quality attains l because the selected sets lie at opposite ends. Choose the appropriate sort independently by c, leave c=0 classes unchanged. Thus two single, native, complete risk matrices attain all bounds simultaneously. Sorting ties by tail and head simply makes the reconstructed bytes deterministic. The same matrices extremize every nonnegatively weighted sum of joint-threshold counts, including every supermodular utility of (S,1000−R) on the native grid: expand it into additive one-coordinate terms (fixed) and lower-orthant steps weighted by its nonnegative mixed finite differences.

Across all positive s=1..100000 and r=0..999 (100 million pairs), summing joint counts gives the product sum Σ S_milli·(1000−R_milli): each actual edge contributes exactly that many rectangles. On **each of the 24 inputs** this L−K product difference takes both strict signs in the elementary orbit. Graph 1 has native +414307536 and bounds [−1059814597,1767480487]; graph 11 has native −150471056 and bounds [−1274383799,1118222508]. Number of thresholds with *both* strict signs ranges from 8,353,589 (graph 9) to 51,848,936 (graph 23). This is identification, not a scorer modification.

| Prespecified edges | Original native L more / K more / tie, among 20 L winners | Both signs attainable, of 20 / of 24 |
|---|---:|---:|
| S≥90, R≤.100 | 12 / 5 / 3 | 19 / 23 |
| S≥80, R≤.200 | 15 / 2 / 3 | 19 / 23 |
| S≥75, R≤.250 | 13 / 3 / 4 | 17 / 20 |

Do not replace this with “every threshold is ambiguous.” For S≥90,R≤.100, graph 17 has D in [−1,0], native 0. For 80/.200 graph 21 has D in [4,35], native +22. These are exact within the stated elementary orbit, not necessarily over every simultaneous change to the input.

## A four-cell physical counterexample to confusing the orbit with the whole fiber

If we require *every individual transposition* to preserve all four whole-word risk histograms, then two cells exchanging unequal values must have the same membership mask: an answer that contains exactly one cell would otherwise notice the changed value. Conversely any permutation within a mask splits into such swaps. This explains exactly what our bounds cover. A larger change can preserve the same observations without being reachable by these elementary operations (within the observed-cell universe; even considering untouched cells as mask zero makes no difference for the minimality argument).

Four genuinely changed cells are the least possible to break maskwise risk histograms while preserving graph-wide and all four word histograms. One nontrivial change cannot preserve the graph histogram. With two, the values swap and we have the argument above. With three changed positions, all three former values must be distinct: two equal former values have only one different final position to occupy unless at least one is unchanged. A permutation of the three different values that changes all three is a 3-cycle. Following any value to its new position, equality of the four word histograms forces equal masks, since that value is removed once and inserted once among changed cells. Thus the entire cycle stays inside one mask.

Graph **04 directed-affinity**, an exploratory threshold s=65.495, r=.293, provides sharpness on an actual owned native input and its four already saved words. The native D is −4. The elementary-orbit bounds are [−14,0], so L *cannot have more* within that orbit. At the elementary upper extremizer, modify exactly four cells as follows (1-based task IDs; low mask bit is A; next bits B,2×,L).

| Arc | Mask | S | Risk before → after |
|---|---:|---:|---:|
| 360→213 | 4 | 88.063 | .293→.305 |
| 83→320 | 9 | 61.856 | .293→.305 |
| 402→225 | 5 | 100.000 | .305→.293 |
| 240→311 | 8 | 72.976 | .305→.293 |

The two old-.293 masks 4,9 have the same **coordinatewise counts** as the two old-.305 masks 5,8; this is an integer vector identity, not an XOR heuristic. All four word and the graph-wide histograms survive. L's count goes 396→397; K=B stays 396. Thus a physical strictly positive D=+1 is attainable despite the elementary upper bound zero. The four cells are relative to the elementary extremizer, not a four-cell edit of the original stored input; the direct within-mask upper matrix already differs from that original at 429 risks. Post-trade and original differ at 431.

Independent native readback regenerates the original graph from the frozen seed and checks the original full input SHA, four source word SHAs, all task windows, precedences, integer fees, S/R totals and histograms, exact signed integer comparisons, graph-wide risk histograms and score equality. Full matrix text SHA256 (numeric fields have the native 3 decimals):
- original: `a86988ed419c989ecaaeb74e6a9e635ed962c3d45fee3e0fe5b1d4bd0d9d0ace`
- elementary upper: `bfec588c8689ea52f30cd4698e915d9404ef2e549ceb926fa1a22d07300125d2`
- balanced four: `ebd2810781ff1956a8166490f3e2fcfd6625512bd696f448b317d9092e81618d`

**Consequence for interpreting work, not for the submission score.** The known exact S/R histograms and the native score cannot by themselves justify attributing the win to physically co-located high-quality/low-risk arcs. The original edge identities and joint readings on those same edges are meaningful additional information. We have not shown a causal effect of those arcs on search, that every simultaneous histogram-preserving change is generated by 4-cell trades, any claim about hidden graphs, a new candidate or a competition gain. Elementary bounds use Fréchet/rearrangement counting; the packet's contribution is the sharp all-threshold physical realization and the native archive-level identification/nonidentification witnesses.

Reproduction: see `arc-pairing-certificates.tar.gz` in this directory.
