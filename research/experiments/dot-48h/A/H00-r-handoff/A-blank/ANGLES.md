# ANGLES: an all-rings certificate for room exchanges

Pure derivation after H14. No experiment, implementation, or claim about contest data.

## Why more than one ring matters

Take n=9, the five odd jobs fixed to their identity slots. The four even jobs have [2,8] and are named 1,2,3,4 here by their old order. No DAG. All jobs have Q=0,q=1; L0=1 and B=500000. Every odd job has (O,p)=(0,1); the four even jobs have

    (0,1), (0,11), (10,1), (0,1).

Each even job in slot i or its opposite i+2 mod 4 earns 100 on both incident arcs. All other S are zero. The incoming arcs in the original positions of jobs 1 and 2 have R=.110 and .070 respectively, all other R=0. Thus among all-high answers the four possibilities have these exact values:

    swaps      C      1000 E     C+1000 E
    none       59       180         239
    13        199        70         269
    24        159       110         269
    13+24     199         0         199

Their log scores differ by −Δ(C+1000 E)/B. Losing even one high link cannot improve the first row: 7/8 < exp(−239/B). Thus the two useful rings **each lose on their own** and jointly win. Even perfect screening of all independently improving directed cycles misses this interaction.

## Local prices and the missing signed area

As in CHAMBER.md, fix disjoint rooms separated by at least one stationary job. Each room keeps its size. It may reorder its residents and optionally exchange one outgoing job y for one incoming job x. Allow an arbitrary number of simultaneous exchanges; the active jobs form a permutation of the chosen exports. At each active room r the change in totals is d_r=v_x−v_y, v_i=(O_i,p_i); at others d_r=0. Then Σd_r=0.

Let U=Q+G>0 at the anchor, w=S−.002 U R, μ=U/B, using real, not milli, input units. For room r let F be the sum of w for its internal and two boundary edges (when present), minus μ times the sum of O_before·p_after over all ordered internal pairs. Define A_r as old total O before the room, B_r as old total p after. A local bid for x→y is

    q_xy = max [F_new−F_old] − μ (A_r d_r^p + B_r d_r^O − ½ d_r^O d_r^p).

The maximum can relax constraints but cannot discard any feasible joint move if used for certification. In particular stationary predecessors/successors and internal windows and arcs are safe to impose. **A205's and A206's exterior screens need not be necessary with more movers.** A predecessor currently in an even later room may itself move earlier. A safe extra filter: if more than one distinct conflicting predecessor/successor in a given other room would have to leave, this bid is impossible. Room-local subset DPs otherwise work as in CHAMBER.md. For an unchanged room maximize F_new−F_old with the same multiset. The certificate requires these self bids all zero (the anchor gives zero).

The change in all exterior fees is

    Σ_r (A_r d_r^p + B_r d_r^O) + Σ_{r<s} d_r^O d_s^p.

Because Σd_r=0, the second term equals −½Σ_r d_r^O d_r^p + A, with

    A = ½ Σ_{r<s} det(d_r,d_s).

This is the signed area of the closed polygon with successive steps d_r in **room order**, even if it self-intersects. Concavity of log gives

    U Δ(log score) ≤ Σ_active q_xy − μ A.

A zero new numerator cannot improve; a zero old numerator needs a separate treatment. Hard-budget feasibility can be dropped for upper bounds. With a positive anchor a nonpositive RHS proves no true improvement, not just a surrogate comparison. A positive RHS alone guarantees nothing.

## Weighted polygon inequality

Take any positive-definite two-dimensional metric K with det K=1. For positive angles α_r summing to at most π on the nonzero steps,

    |A| ≤ ¼ Σ_r cot(α_r) d_rᵀ K d_r.                         (1)

Proof. All-zero steps are trivial. Remove zero steps, and if needed append a zero step with angle π−Σα_r. Transform by an orientation-preserving square root of K, preserving determinants. Write z_j=Σ_{r≤j}d_r for the transformed polygon and φ_j=Σ_{r≤j}α_r, so z_0=z_m=0. For the step a=z_{j−1} to b=z_j,

    cot α_j |b−a|² − 2 det(a,b)
         ≥ cot φ_j |b|² − cot φ_{j−1}|a|²,

where endpoint terms with zero vectors are set to zero. The first and last step give equality. For interior steps the coefficients of |a|²,|b|² after moving the RHS to the left are

    cot α_j + cot φ_{j−1},       cot α_j − cot φ_j.

Both are positive and their product is 1+cot² α_j, exactly the squared norm of the cross-term operator cot α_j I ± J for a quarter-turn J. Cauchy gives the inequality. Sum, telescope, and reflect to cover negative area. In particular for k nonzero steps one can always use cot(π/k). For a regular k-gon equality holds, so this factor cannot be reduced universally. Two steps give A=0.

## Converting loss to angles

Make a directed graph on candidate export jobs, with bids x→y entering y's room. Each room uses at most one selected vertex. Ignore this restriction when finding potentials ψ with

    ℓ_xy = −q_xy + ψ_y−ψ_x ≥ 0.

Such potentials exist iff the graph has no strictly positive bid cycle: take maximum path labels from a zero-edge supersource. A positive cycle can be spurious because it repeats a room; failing the test is not a claim of gain. On any valid selection the potentials cancel.

For an edge e=x→y put h_e=μ dᵀK d/4 and charge the angle

    θ_e = 0                         if h_e=0,
          π/2                       if h_e>0 and ℓ_e=0,
          atan(h_e/ℓ_e)             otherwise.

**Every strict improvement must spend more than π in angles**. Indeed, if the total is at most π use (1) on all nonzero steps with these angles. Then μ|A|≤Σℓ_e and the log upper bound is nonpositive. This handles arbitrary numbers of overlapping rings and all their pairwise area interactions simultaneously.

For the four-gate example above, restrict to high placements, use fee units μ=1 and K=I. The steps for both swaps are (10,0),(0,−10),(−10,0),(0,10), so A=−100. Equalize the two reduced losses on each two-cycle: ℓ=15 per edge, θ=atan(25/15)>π/4. If instead the original risks are .090 and .050, then each swap alone loses 50 fee units, both together tie, ℓ=25 per edge, and Σθ=π exactly. Thus the strict threshold and simultaneous-rings qualification are both substantive.

## Checkable consequences

1. For each room take the maximum θ over bids entering it (empty maximum zero). If the sum of the k largest room maxima is at most π, **no selection with at most k active rooms** can improve, irrespective of all other reorders. In particular k=m gives an all-room certificate. Outgoing maxima work too.
2. A better bound uses a maximum-weight assignment of source rooms to destination rooms. On distinct rooms s,t take the maximum θ over all x in s and y in t; diagonal weights zero for unchanged rooms. Each real move extends to a permutation by self loops. Ignoring export consistency at a room only overestimates the possible angle sum. A cardinality-k upper bound is min over λ≥0 of kλ plus the assignment optimum after subtracting λ from each off-diagonal entry. No equality or integrality of this cardinality relaxation is required.
3. For fixed K the angle with h>0 is a decreasing convex function of ℓ≥0: derivative −h/(ℓ²+h²), second derivative 2hℓ/(ℓ²+h²)². Thus minimizing either bound over feasible ψ is convex (for the assignment version jointly with λ). A nonoptimal ψ remains valid. For rational K, μ and bids, comparing rational slopes h/ℓ suffices for maxima and sorting. To test a sum against π exactly, multiply the nonzero-angle factors ℓ+i h in order. Starting from 1, before crossing π the argument after the next factor can be at most 3π/2. Negative imaginary part means the bound has been exceeded; a negative real with zero imaginary means equality, and any further positive angle exceeds it. This is an exact-arithmetic observation, not a floating-point safety claim.
4. Split the bid graph into strongly connected components. A selected ring lies inside one component and each component's steps sum to zero. Link two components if their room footprints overlap, or if their disjoint footprints alternate A,B,A,B or B,A,B,A along the order. Unlinked components have zero cross area: their letters form at most three runs, so one whole component is consecutive after deleting the others, and its step sum vanishes. Test the angle threshold **separately** in each connected component of this new graph, choosing its own K. If all pass, no strict improvement. A failing island does not imply that moving only this island respects DAG or budget.
5. If every possible step within an island lies on one line through the origin, A there is identically zero and no angles are needed. With one fixed export per room and a complete exchange graph, this yields an exact characterization of when the gate-gate fee is additive in job-to-rank assignments: **the original (O,p) points are collinear on an affine line**. Sufficiency follows from the bids and vanishing area. Conversely, if the fee equals a constant plus Σ b_x(rank x), swapping x,y in two neighboring ranks changes it, up to sign, by det(v_x,v_y)=c_x−c_y where c_x=b_x(r)−b_x(r+1). Summing around any triangle gives det(v_x−v_z,v_y−v_z)=0. Restricted domains can be additive without full collinearity.
6. In the m-room, one-fixed-export case with independent feasible local choices (e.g. no DAG edges among moving jobs and all stationary checks enforced), collinearity therefore makes a single assignment exact for the unrestricted-budget tangent. Generally the angle test is a sufficient negative certificate, **not** an exact solver nor an empirical improvement. Unrestricted multiple exports per room, anchor numerator zero, budget-constrained recovery, and maximizing the nonlinear objective rather than bounding it all need separate handling.

Read alongside CHAMBER.md (two and three rooms) and MARKET.md (moving vacancies); neither their measurements nor their feasibility screens establish the all-room claim here.

