# B / H42 before review

Research handoff: 2026-12-17 ~11:22 UTC. Planned H42: 11:40:37 UTC. This note records the handoff only; the older shared filesystem view cannot substantiate a local freeze or new file hashes.

## Layered flow and true adjacency/position bound

Retain a unit source-to-sink flow over (n) layers. Relax each task's required count of one into a price (z_i). Same-layer state already coordinates window-compatible arrival and departure; flow conservation enforces unit layer occupancy. The inner longest path charges exact per-position cost and (z_i) on a task visit, uses true adjacent quality/risk and residual adjacent directional cost on each arc, and subtracts the sum of all z_i at the end. Prices cancel for true permutations. Maximizing a tangent yields an upper bound, not a feasible output. For example, a half-mixture of ABAB and CDCD has balanced expected counts without containing a permutation.

## ABA-free bound at the same asymptotic cost

Keep the last two tasks ((a,b)); append only c only if c differs from both a and b. For each (b), keep the two best incoming records with distinct (a); choosing the best excluding (c) is constant time. Thus (O(n^2)) per layer, (O(n^3)) total, (O(n^2)) rolling memory. Compatible with window masking and prefix sentinels. Throughput unmeasured; the relaxation does not enforce DAG, budget or longer repeats.

## Donor candidates

M's synchronized left/right seam shift can provide actual two-state support to B's existing quadratic factor solver; the cycle containing 0 must stay on one branch and both arrays must align 0 to the same slot. This upstream generator differs from B's historical two-parent decoder. Also track the dual-seam same-shape repair, box transitions, named arcs, and core-window pruning as hypotheses. Confirm true reachability before treating a formula as an engineering result.

No new official score, run or submission candidate reported in this handoff.
