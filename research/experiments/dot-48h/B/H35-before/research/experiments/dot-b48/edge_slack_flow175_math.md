# Whole-path edge lower bound from one positional budget ledger (paper, after H28)

Goal: make positional feasibility, true cross-order fee, and the search graph's attractive neighboring edges constrain **one** shared relaxation, rather than merely checking unrelated relaxation values separately.

Begin with budget_support175_math.md exact identity C = floor + Σg(i,pos_i) + Σr_{ij} over selected unresolved ordered pairs, g,r nonnegative; r already absorbed by forced precedence/window pairs must be set to zero in this sum. Define S=B−floor. For each real i choose θ_i in [0,1]. With sentinels before/after the order, divide its positional debt between outgoing θ_i and incoming 1−θ_i. For an eligible edge i→j with i at t and j at t+1, charge
`b_ij(t)=θ_i*g(i,t)+(1−θ_j)*g(j,t+1)+r_ij`.
Start and finish sentinel edges carry the appropriate single endpoint term, no pair residual. Summed along any true path, positional debt is charged exactly once and immediate adjacency residuals at most once. Since all omitted pair residuals are nonnegative,
`Σ over path edges min_{eligible t} b_ij(t) ≤ C−floor ≤ S.`
Minimizing over an enclosing interval superset is safe (weaker). If no permitted position pair exists, the arc is structurally impossible. If individual min>S it is budget-impossible. More importantly, this is a whole-edge shared nonnegative resource bound, so one can reject sets of expensive jointly proposed edges, not just price them independently. It does not claim all low-charge paths meet the budget; nonadjacent pair debt and consistency of each minimizing slot are relaxed. Sentinels and full directional weights must be included to avoid over- or under-interpreting the equality.

## Computing all arc charges without quadratic windows per edge

For θ=1/2 use doubled integer units. The minimized value for real i,j is
`(d_i+d_j)*t − V_t − V_(t+1) + d_j−U_i−U_j + 2*r_ij`
over intersection [max(l_i,l_j−1), min(r_i,r_j−1)]. The only pair-dependent scan term is the query slope d_i+d_j and contiguous interval: precompute a segment tree of static lower hulls of lines whose slope is t and intercept −V_t−V_(t+1). A range query at x=d_i+d_j costs O(log²n) by querying O(log n) node hulls. Build O(n log n) from monotone slot slopes (or O(n log²n) if sorting separately), all n² adjacency charges O(n²log²n), exact signed wide arithmetic. Direct O(n³) loops are the independent oracle. With θ from finite palette, one hull family per ordered type pair; row consistency on both sides remains exact. Arbitrary rational θ values can be scaled in pair arithmetic, but do not use floating rounding as a hard exclusion.

## Optimizing a coupled global upper bound with true seams

Let W_e be additive quality/risk tangent seam merit; its positional cost term is bounded separately. Relax the single feasible path into a sentinel cycle assignment, retain sound forbidden arcs plus the resource bound above, optimize W under that resource (or upper-bound via nonnegative Lagrange multipliers). This relaxation simultaneously prices interacting edge selection and the same budget slack. Do not subtract W from an independently minimized cost without one common rigorous bound. One valid tangent example when using the original penalty and H0: true score ≤ constants + Σ (quality_e/H0 − .002 risk_e − charge_e/B), and using any multiplier λ≥0 for slack also subtract λ*charge_e, add λ*S back. Here charge_e is in original cost units (divide doubled computation by2), and the fixed constants contain −floor/B. Omitted residual cost dominates no matter whether chosen arc minimizers are coherent.

This can be used even if zero-gap support is one enormous component. It could fail to improve bounds when unconstrained slot gaps are mostly zero or when expensive residuals are all non-adjacent. Compare to one plain adjacency assignment with same hard structural support and same paid cost; need test strict headroom changes and activation on unseen synthetic families, then evaluate global rescue/score. It is not automatically worth a Hungarian iteration in 5 secs. The independent B short QA did not test this derivation, and nothing was compiled/run here.
