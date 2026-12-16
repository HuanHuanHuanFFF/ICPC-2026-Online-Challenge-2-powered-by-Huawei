# SUNDIAL: optimal rank prices and safely additive adjacent-area losses

Hand proof after H14. No execution, tests or proposal to change a frozen solver. The original fee is

    C = C₀ + Σ_{i before j} O_i p_j,      C₀=L₀Σp_i+Σq_i O_i.

Results here are independent of the supplied S,R matrices. First optimize over all permutations; every resulting **pointwise lower bound** remains valid on every restricted family, even if the underlying exact extremizers fail windows, DAG or budget tests.

* The uniform least-squares rank tariff for C also minimizes the worst absolute error among **all** task-by-position tables. Its error radius is computable by a single angular sort. The variance formula below explains why this is not the very small universal explained fraction of *link* prices in HORIZON.md.
* Each physical directed link has an exact conditional minimum of the remaining error above its lower envelope. Summing these losses naively is unsafe. But one quarter of their sum is safe, with a stronger asymmetric version and a factor one half on any disjoint matching. The universal quarter cannot be improved asymptotically.

## 1. Rank part plus a closed polygon

Take w_i=(p_i,O_i), with the **p coordinate first**, and u∧v=u₁v₂−u₂v₁. Set

    C̄ = C₀ + ½ Σ_{i<j}(O_i p_j+O_j p_i),
    A(v₁,…,v_s) = ½ Σ_{a<b} v_a∧v_b.

Then C(π)=C̄−A(w in π order). Choose any vector z and define x_i=w_i−z. Append dummy x₀=−Σ_i x_i to close the list. Its own area contribution at the end is zero. A closed list has cyclically invariant area: moving its first vector to the end changes the value by its wedge against its negative, namely zero. Expansion gives

    L_z(π) = C̄ − ½ Σ_{t=1}^n (n+1−2t) w_{π_t}∧z,
    C(π)   = L_z(π) − A(x in π order, x₀).                       (1)

Let M_z be the area of the closed x list sorted by increasing polar angle, ignoring zeros. This is the **maximum** area. To prove it choose a maximizing order. Interchanging any consecutive blocks of vector sums U,V drops the area by U∧V. By cyclic invariance every such determinant must be nonnegative. Thus every three cyclically ordered prefix vertices of the polygon have nonnegative orientation. If they are collinear the area is zero. Otherwise every nonzero side is a directed supporting segment of their convex hull, with the hull on the left. The walk follows the boundary counterclockwise. It cannot make two laps: taking three distinct extreme vertices in a reversed order using the two laps would give a negative orientation. The edge directions are therefore angularly sorted, up to the starting point and ties. Reversing gives the minimum −M_z. Rotate to put the dummy last.

Consequently the best lower envelope with that fixed L_z up to a constant is L_z−M_z. In particular z=0 gives the ordinary minimum by nondecreasing O_i/p_i. Choosing z equal to the job mean has a different advantage.

## 2. Mean centering solves minimax and all symmetric convex losses

Take z=w̄=Σ_i w_i/n, so x₀=0. The residual A is now invariant under rotation of just the real jobs. For **any** position tariff T(π)=constant+Σ_t T_{t,π_t}, the mean of T−L_z over the n rotations of any fixed order is a constant b independent of that order, since every job visits each slot once.

On an orbit of residual A, convexity gives for any convex function φ

    mean φ(C−T) ≥ φ(−A−b).

Under the uniform law, or any law invariant under rotation and reversal, the right side averages to at least mean φ(−A) for even convex φ: A and −A have the same distribution. This is attained by T=L_z. In particular L_z is optimal for all absolute moments of order ≥1. For the worst error separately, the two polar extrema and their rotations imply max |C−T|≥max(|M_z+b|,|M_z−b|)≥M_z. Equality is attained by (1). More generally any rank-only lower bound T≤C has b≤−M_z, so L_z−M_z has the best **uniform mean** among all such lower bounds.

There is a useful scale distinction. Let P and U be the vectors of centered p and O values, respectively, and let v=mean(p)·U−mean(O)·P. With sums over coordinates, the variance terms under a uniform permutation are

    Var(L_z)= n(n+1)||v||²/12,
    Var(A)  = (||P||²||U||²−⟨P,U⟩²)/12.

The first follows by sampling a centered vector against weights (n+1−2t)/2 without replacement. The second follows from (1) of HORIZON.md applied to the balanced skew table (P_i U_j−U_i P_j)/2, whose row sums vanish. The terms are orthogonal by averaging over rotations. If C varies then v≠0. The residual fraction of variance is exactly

    ||P_perp||² / (n(n+1) mean(p)² + ||P_perp||²),

where P_perp is P after projecting off v. This follows by replacing U by v/mean(p) plus a multiple of P in the determinant. It is at most CV(p)²/(n+1+CV(p)²), with CV computed using the population variance. The same upper bound with O holds if mean(O)>0. For example if either coefficient of variation is at most one, the unexplained fraction at n=500 is at most 1/502 under this law. This is not a concentration claim on solutions discovered by an optimizer, nor an error guarantee near a tight budget.

### Unequal block sizes

For arbitrary positive block lengths l_i, total L, set z=Σ w_i/L and x_i=w_i−l_i z. Let T_i be the cumulative length before i plus l_i/2. Expansion now replaces the rank term of (1) by

    C̄ − ½ Σ_i (L−2T_i) w_i∧z.

The centered area is again cyclic. To obtain the same minimax proof against **linear** prices in T_i, cut a fixed cyclic order between neighboring i,j with probability (l_i+l_j)/(2L). These probabilities sum to one. The difference T_j−T_i equals (l_i+l_j)/2 minus L if cut there, so every neighboring pair has zero expected difference. Since Σ_i l_i T_i=L²/2, each expected T_i is L/2 on every orbit. This suffices for the two extrema argument. Nonlinear prices in these unequal-length times are not covered.

## 3. Exact area loss of one required link

Return to arbitrary z in (1) and the full closed list including its dummy. Write

    D(π)=C(π)−L_z(π)+M_z=M_z−A(π) ≥ 0.

To force consecutive x then y, contract them to x+y and optimize the remaining area by angular sort. If M' denotes that contracted maximum,

    min D under the link = M_z − M' − x∧y/2.                      (2)

Here the order and link are cyclic with the dummy; for a real-real link this is exactly the usual directed adjacency after cutting at the dummy. Multiple disjoint ordered blocks work by the same contraction, adding back their internal A values.

For an explicit nonnegative formula, write the two vectors as a,b chosen so a∧b≥0, keeping a=x,b=y when the determinant is zero. Define

    ρ(x,y) = max(0,−x∧y),
    f_{xy}(v) = max(0, min(a∧v, v∧b)),
    F(x,y) = Σ_{v in the closed list} f_{xy}(v).

Then the exact conditional loss is

    d(x,y) = ρ(x,y) + F(x,y).                                     (3)

When a∧b>0, consider the angular sector from a to b, of width less than π. Bringing them together in the optimal direction a,b at the angle of a+b moves a over the vectors between a and a+b and b over those between a+b and b. Each passed vector v costs a∧v or v∧b respectively. These are precisely the smaller nonnegative determinants since (a+b)∧v=a∧v−v∧b. All vectors outside the sector contribute zero. The resulting contracted order is angularly sorted. Reversing the internal order when required loses another a∧b. This proves (3).

For parallel vectors on the same ray or a zero vector the cost is zero. For opposite vectors b=−λa, λ>0, the shorter vector can be moved across the intermediate half-circle to the longer one's direction, at cost min(1,λ)Σ_v max(0,a∧v). If λ=1 their sum is zero; the same move is valid. The opposite half-circle gives the same sum because the full list is closed. This agrees with (3) and covers ties.

One global polar sort with vector prefix sums evaluates each sector at the angle of a+b by binary searches and two determinant sums. Opposite rays use a half-circle instead. This gives all d,ρ,F in O(n² log n) elementary operations and O(n²) storage. No floating angle is necessary; half-plane, determinant and tie comparisons suffice. Exact rational shifts need scaled arithmetic. At mean centering even integer x scaled by n can lead to sums beyond signed 64-bit; widening has to precede the products and accumulation.

## 4. Safe additive tolls by random contraction order

Let E be any vertex-disjoint matching of directed links from a particular order. Contract its links one at a time in a uniformly random sequence. The endpoints of each not-yet-contracted link remain unchanged. The exact loss at each step relative to the **current** maximum is (3) on the current list. The sum over steps telescopes to the joint minimum loss for forcing E, which cannot exceed D of the given order. Indeed the contracted maximum drops by the step loss plus the fixed internal pair area; those internal areas are restored in the final order.

For a particular link e, ρ_e is always charged. Each original third vector v not used by E remains available for its f_e(v) term. Each v belonging to a different matched pair has probability 1/2 of still being present. Newly merged vectors have nonnegative f and can only help. The two endpoints themselves have f=0. Thus

    D ≥ Σ_{e∈E} (ρ_e + F_e/2).                                    (4)

One may add another half of the fan terms contributed by vertices not covered by E. The proof needs no stochastic implementation; the expectation is only a certificate.

Split the real path's edges into odd and even matchings and average their two bounds:

    C(π) ≥ L_z(π) − M_z + Σ_{real links e} (ρ_e/2 + F_e/4).          (5)

This is at least the envelope plus one quarter of the exact single-link losses. For any fixed order one can instead take a maximum-weight path matching with (4), in linear time after looking up the prices. With endpoints, deleting one dummy edge gives a path too; average deletion of either dummy edge to keep the real coefficients of (5) and half of these coefficients on each dummy edge. An additive profit upper bound with nonnegative fee multiplier can subtract the prices in (5) directly, without inferring that the maximizing solution is affordable.

### Sharpness of the common quarter

Take the four centered vectors E=(1,0), W=(−1,0), N=(0,1), S=(0,−1), each repeated r times. These are legal after adding z=(2,2) to obtain (p,O), taking L₀=q_i=1, full windows and a loose budget. The polar maximum is the square area r². In the real path

    (E,W)^r (N,S)^r

the area is zero by cancellation. There are 4r−2 opposite links, each of penalty r by the half-circle formula. The bridge W→N has determinant −1 and empty open fan, hence penalty 1. Thus Σd/D=(4r²−2r+1)/r², tending to four. No universal factor above 1/4 works for all sizes. With the actual n≤500 limit, r=125 gives the finite ratio 3.984064, not an assertion of exact finite-n optimality.

## 5. Extra orientation information in the uncentered case

When z=0 the minimum is Smith order and D is the sum over inverted pairs u before v with O_u/p_u>O_v/p_v of w_uv=O_u p_v−O_v p_u. Call a link rising or falling by these ratios. The dummy lies outside each real sector. For each task k strictly between the endpoint ratios of a real link, k must be before both or after both. It therefore witnesses an inversion against the low endpoint or the high one. Its contribution to F is the smaller of the two possible inversion costs, never more than the actual one.

Each inversion u before v can be charged by at most two rising links: one ending at u and one starting at v. It can also be charged by at most two falling links: one starting at u and one ending at v. If u,v are directly consecutive in that order, no falling fan can use their inversion; both relevant incidences are then this same link. Hence two separate valid lower bounds are

    D ≥ ½ Σ_{rising e} F_e,
    D ≥ Σ_{falling e} (ρ_e + F_e/2).

Their average recovers (5). The second can be useful when unusually large falling links are being tested. Adding both in full would double count. Likewise none of these inequalities justifies summing unscaled single-link conditional prices from other models, such as DAG-dependent corrections.
