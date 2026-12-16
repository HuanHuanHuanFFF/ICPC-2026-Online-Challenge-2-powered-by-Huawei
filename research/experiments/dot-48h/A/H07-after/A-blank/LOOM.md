# A182–187: rank-window slices of the four-chain lattice

A175's fixed advancement allowance moves one chain far only if many successive improving recenters exist. Another option is a *symmetric* count corridor, or the entire grid when small enough. Hard budget and true nonlinear objective are checked on the answer, not part of the DP recurrence. For natural chains, if the full-grid tangent optimum is attained by a positive-quality feasible incumbent, that incumbent also maximizes the true objective, by concavity of log. This implication is mathematical; the program uses numerical arithmetic, no floating proof claim.

## Coordinates and exact transition test

Use a minimum path cover of the DAG with comparable-window edges as in CUP.md. Put the longest chains in slots 0 and 1. v[i] is the count taken of X_i; t=Σv. For a chain of length d propagate
    L[0]=0, L[u]=max(l(X[u]),L[u-1]+1)
    H[d]=n, H[u-1]=min(r(X[u]),H[u])-1.
All prefixes necessarily satisfy L[v]≤t≤H[v] in every chain and v[j]≥D_ij[v[i]], where D_ij[u] is the maximum rank in chain j required by any of the first u jobs of i. Optionally require |v[i]−A_i(t)|≤R around reference counts A. Since A_i is nondecreasing this simply tightens L,H by the first t with A_i(t)≥v−R and the last t with A_i(t)≤v+R.

These vector tests alone need not imply a reachable prefix. But a unit step between passing vectors is exact, conditioned on reaching its source: the destination tests imply release and precedence, and the source H ensures the deadline of the emitted job. Each valid full interleaving is retained. Use dummy empty chains when fewer than four are needed.

### One contiguous row

Fix v[1..3] with sum h, vary k=v[0]. Each outer chain i requires
    L_i[v_i]−h ≤ k ≤ H_i[v_i]−h,  D_i0[v_i] ≤ k ≤ max(u:D_0i[u]≤v_i).
For chain 0 the raw L_0[k]−k and H_0[k]−k are nondecreasing. Invert them at h. For its guide use |(t−A_0(t))−h|≤R by counting **non**-0 events, then subtract h. Thus all surviving values form an interval in k. The exact outer-pair restrictions (both dependencies and intersecting [L_i,H_i] ranges) also imply an interval in v_j for each fixed v_i because all four bounds are monotone. Precompute those by two pointers and enumerate only compatible outer triples. Row timestamps prevent stale predecessor values after a skipped row.

### Gauge and kernel

Fix the not-necessarily-legal order 0,1,2,3 by whole chains as a baseline. Every time y from chain i precedes remaining jobs of a chain j<i, invert each of those pairs *once*, adding the score
    μ · (p[y] · O_j_suffix(v[j]) − O[y] · p_j_suffix(v[j])).
Subtract from every chosen incoming arc to y the nominal score of y's immediate same-chain predecessor → y, using a zero dummy for each chain's first job. This changes every full path equally; actual transitions from that predecessor now pay zero adjacency. Store F_i(v), the optimum ending at chain i. For i=1,2,3, the previous vector lies on a known outer predecessor row at the same k. Among the four incoming arc-adjusted scores only the one from chain 0 uses a k-dependent adjacency; among the fee terms only j=0 depends on k. Precompute both. For i=0 there is no fee and
    F_0(k) = max(F_0(k−1), max_{j>0} F_j(k−1) + adjusted_arc(last_j,X_0[k])).
Unreachable predecessors use a large negative sentinel. At the origin all four dummy scores are zero. A184 uses native 2-lane doubles with exact comparison masks to pack predecessor indices, then a scalar horizontal recurrence. No floating reinterpretation, epsilon tie tags or rounded transition prices. One trace byte per active vector stores all four old chains. Replay in reverse by decrementing the known last chain and reading two bits.

Rolling in outer coordinate 1, the earlier row of that coordinate may be overwritten in place **after** reading all its incoming data for the same k; i=2,3 use distinct already-computed rows. With d0≥d1≥d2≥d3 and n≤500 the buffer has at most 4·2,107,392 doubles: apply AM–GM to (d0+1), 1.5(d2+1), 1.5(d3+1), whose sum is ≤504. At most 126³ outer addresses; trace capped at 80,000,000 bytes. Reuse buffers; in production explicitly release smaller allocations before requesting larger ones. CPU and trace cutoffs abort without accepting a partial optimum. Work is linear in visited outer triples plus active grid cells after cover and O(n²) preprocessing.

## Tests

- micro182.cpp compared 20,364 optima/1,101,082 leaves over 6,600 graphs (first summary had stale hardcoded label 1,950; corrected micro183, micro184, micro187). A183 UBSan includes outer screening and repeated-call arena. A184 2-lane checks equal. A187 integrated micro187 all match.
- probe182/183/184, .55s per radius on two true q=4 Warm152 roots. 480-4-973-0 radius 8 adaptive recenter +1.13068 → +2.53378 → +2.81229; A184 reaches that in .398 CPU s. 500-4-981-2 full grid +.56558 in .413 → .184 → .110 s. See results/Pulse18{2,3,4}{,B}. Unfinished final calls are recorded separately in .out column 13. CUP.md baseline already near these gains.
- A185: artificially color the current order into 4 fixed subsequences and compare all cross-color interleavings with count radius 4. Modes by hundreds: random, short/long fixed runs, raw Smith quartile, approximate merge with earlier reference, density quartile, 6..11 several ways to merge real DAG chains. micro185 22,035 optima over 6,600 graphs and 1,639,090 leaves match. Best 7-lane aggregate +1.33928 and 12 broad +.03965 at .19/.12s per root per method, many early stops. Real-chain merges much better than arbitrary colors on lanes but no evidence of competitiveness with the existing beam. Results/Pulse185{,B}. Cloud connection interrupted approx 23:49 during first compile; retries after reattach.
- isle186.py generates two deliberately isolated arrangements; proof and actual solver outcomes below. A187 = A180 + A184, eliminating A181's quota DP for a distinct fork. A preliminary independent-set check and exact chain cover require 2≤q≤4. When full Cartesian size is within an estimate of remaining CPU, use the full grid; otherwise start R=8, doubling on a miss. Recenter successful labels. Shortened LOCAL override list for source size; retained old safety stages, including nested repair. See gen187.py and verify187.

## A186: a forced long alternating circuit

Let n=4m, four chains in round-robin order α=(A1 B1 C1 D1 A2 ... Dm), and β=all A then B then C then D. Fix the first and last tasks, allow all other windows, impose each chain order. Give α edges score 100−ε, β edges 100, all others 0. Let ε(n−1)<100. Set risk and constant quality to zero, L=1, O=q=1 and p decreasing from n to 1, B=10^15. Then α uniquely minimizes cost by the strict adjacent interchange rule. A sequence with even one zero edge has lower total G than α and no lower cost. A sequence with only positive edges is a perfect matching from non-final jobs to non-initial jobs in the union of α and β successor sets. Compare β's chosen column to the α row owning that column, giving permutation P on n−1 rows. On each P-cycle perfect matching forces either all α or all β choices. isle186.py directly checks that P is *a single n−1 cycle* for m=41,59; thus α and β are the only positive-arc-only paths. β actually wins and α cannot be improved without changing all n−1 real arcs simultaneously. The test concerns escaping that solution, **not** equivalence to a single legal move.

results/Isle186.txt: (m,ε)=(41,.5),(59,.4). Production A104 and A181s each return α on both in 4.52s. From α a fixed radius-8 grid returns α. The same A184 without the radius gives β on both in .06049 s and .25933 s, gains .49999997 and .39999992. These adversarial inputs demonstrate a real state-space distinction, not similarity to any official data. No test-name, index, size or matrix-pattern branch occurs in production.

**A187 full entry point.** Both A187-CF outputs exactly equal β (results/Isle187). Independent full-time q=4,4,3 seeds 1531/1532/1533 against A181s-CF: +.27202795, 0, 0 (results/A187prodLanes/pairs.json), total 74.54560316→74.81763111. This is narrow targeted evidence with only one non-tie. Eight forced q=2..4 CHECK+UBSan runs logged 3..11 completed passes each; CPU exits during later passes are expected. Four official-local ordinary production total 143.64474 and seven budget regression cases all valid C=B. No similarity to unseen instances is claimed.
