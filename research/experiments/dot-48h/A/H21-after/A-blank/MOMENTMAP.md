# MOMENTMAP: the exact two-rank-moment hull and a block-order sweep

Pure hand proof after H14. No code, execution, timing or scoring claim. This develops SUNDIAL.md in a different direction. The two moments here are **signed aggregates**, not a displacement norm or a Kendall distance. A large move of opposite jobs can cancel in both moments.

## 1. An exact three-dimensional support oracle

Use w_i=(p_i,O_i), W=Σ_i w_i and u∧v=u₁v₂−u₂v₁. Define

    b(π)=Σ_{t=1}^n (t−(n+1)/2) w_{π_t},
    C̄ = L₀Σp_i + Σ_i q_i O_i + ½Σ_{i<j}(O_i p_j+O_j p_i).

The vector b contains exactly two centered rank totals. For any z in the plane, the translated vectors x_i=w_i−z, completed by the dummy x₀=nz−W, sum to zero. Write A for one half of the ordered sum of wedges. Then

    C(π) − b(π)∧z = C̄ − A(x_{π₁},…,x_{πₙ},x₀).               (1)

This is expansion of the pair fee; the dummy has zero signed area contribution at the end. A closed polygon's area is cyclically invariant, and the maximum is attained by polar sorting its vectors counterclockwise. For completeness, in a maximum the sums U,V of consecutive blocks must satisfy U∧V≥0, or interchanging the blocks helps. This applies also across the cut. Every triple of successive chosen prefix vertices thus has nonnegative orientation. The noncollinear polygon follows its convex boundary once, up to ties and zero vectors; the collinear case has area zero. Reverse the order for the minimum.

More generally partition **all** jobs into m directed blocks, each a prescribed nonempty internal word. Their concatenation order is free. Block j has length l_j, vector sum W_j, mean v_j=W_j/l_j and translated vector X_j=W_j−l_j z. Then

    A(whole translated order) = Σ_j A(translated internal word j)
                                    + A(X in block order, x₀).

The first sum is fixed for each z. Thus minimizing C−b∧z is an angular sort of the m block means as seen from z with the closing dummy, then rotation to put the dummy last. Reversing just the cyclic **block order** gives the maximum; internal words stay oriented. This uses O(n+m log m) operations and no equal-length assumption.

Consequently every linear functional on the points (b₁,b₂,C) has an exact optimizer over these m! block orders. For nonzero C coefficient use (1) with the appropriate sign and z. With zero C coefficient sort directly: swapping adjacent blocks j,k changes b by l_k W_j−l_j W_k, so their projected means determine the favorable order.

The projection onto the two b coordinates alone is explicitly a zonotope up to a translation. Each block pair contributes a choice between two vectors whose difference is l_k W_j−l_j W_k. Relax the choices to be independent segments. For any support direction the favorable choices are realized simultaneously by the mean sort, hence this relaxation has the same planar support and is exact. Adding the C coordinate does **not** in general preserve this independent-pair description; a viewpoint inside a triangle of means can make the three individually preferred orientations cyclic.

## 2. What the lower hull certifies

Let

    m(z)=min_{all block orders} [C−b∧z].

For every attainable b and every mixture of orders with this mean, the mean fee is at least b∧z+m(z). In fact the least fee averaged over all distributions of block orders with prescribed mean b is exactly

    H(b)=sup_z [b∧z+m(z)].                                   (2)

This follows by an elementary finite linear-program dual: the probabilities sum to one, the two expected moments equal b, and the free coefficients of the two moment equations can be written as a wedge with z. A basic optimum needs at most three nonzero probabilities. This is a **convexified** cost. A single permutation at those exact moments may cost more; a specified moment may even be attainable only as a mixture.

For any candidate π the minimum gap to all these rank-only envelopes is

    C(π)−H(b(π)) = inf_z [ M_z − A_z(π) ],

with M_z the maximum translated area for the permitted blocks, including their internal constants. A polar sort gives a supporting plane of this convex minimization in z. This is different from the best uniform rank-only approximation of SUNDIAL.md, which uses the mean shift regardless of the queried moment.

Suppose a convex outer set K contains the rank moments of every admissible solution under additional windows and precedence constraints. Then for each z a valid fee lower bound is

    m(z) + min_{b∈K} b∧z.

This remains safe even when the polar-sorted order violates the constraints. Substituting the least **observed legal value among the polar orders** for m(z) is not safe: other legal, previously unsupported orders could be cheaper.

## 3. A visible central face

Set z=W/n. The dummy vanishes. Every cyclic cut of the angularly sorted translated blocks minimizes the same functional. Moving the first block j to the end changes b by

    n W_j − l_j W = n X_j.

Thus the b points of the successive cuts follow a convex polygon with edge vectors n X_j in angular order. If the vectors are nonzero with distinct directions and not all collinear, these are exactly the optimal block orders and their moment polygon is the whole exposed face projected onto b. Tied directions merely subdivide sides; a zero block may be inserted anywhere without changing its b contribution under these exchanges. At the opposite extreme, when z equals one block mean, that block is a zero vector in the translated polygon. Inserting it anywhere in a maximizing order of the other vectors preserves support optimality.

## 4. A one-parameter frontier by adjacent swaps

Take z(t)=z₀+t e, e≠0. Consider a line avoiding the m block means and the overall mean. These exclusions prevent zero vectors and coincident viewpoint lines; they can be enforced when choosing a probe. Identical block means, if any, are handled as a fixed consecutive group, as explained below. No assumption of unique intersection times is needed.

For any two real block vectors the determinant

    X_i(t)∧X_j(t) = W_i∧W_j − l_j W_i∧z(t) − l_i z(t)∧W_j

is affine in t. So is the determinant against x₀(t). If an isolated zero occurs, retain it as an event only when the two directions coincide (positive dot product), not when they are opposite. The circular angular order changes only at these events. There are at most binomial(m+1,2). Start at a parameter below the first event, compute the cyclic order once, sort event times, and visit them in increasing order. Rational inputs allow exact comparisons; this statement counts arithmetic operations, not unbounded fixed-word precision.

At a time of one crossing the two vectors are circular neighbors and exchange positions. At a simultaneous event, the components of the coincident-direction pairs form consecutive runs on the circle. Within each run every pair with distinct centers reverses angular order. To justify reversal, each has a simple determinant zero and all lie in one narrow arc near the event. Reversing each run by neighboring exchanges costs one transposition per such pair. Every intermediate order at the tie gives exactly the same support value there because the direction-tied vectors have zero pairwise determinant. The dummy belongs to a run by the same rule. Identical real means are positive multiples for all t. They can be merged into a fixed internal group without losing any support **value**: at each t their vectors can occur consecutively in a polar optimum. This does not enumerate all possible tie permutations or all score-optimal tie choices.

Between events the order is constant. Thus the sweep explicitly generates the lower convexified frontier of

    (b∧e, C−b∧z₀).

The objective at t is the second coordinate minus t times the first. The interval orders give the supporting vertices, with tied event orders on the exposed segments. At most O(m²) neighbor exchanges and O(m² log m) sorting operations suffice, including the initial angles. A line through a zero-vector point requires separate handling; the bound here is for the stated probes.

## 5. True objective and structural checks during the sweep

Treat each block or fixed group as one unit. Reversing chains or moving internal jobs is not allowed. Compute in advance each unit's total O and p, length, endpoints, internal fee, internal S,R totals and the intersection of its shifted job windows for its possible start. Every internal DAG edge must point forward. Collect constraints between distinct units in a table, counting multiplicity if desired. A full order is structurally legal exactly if each start lies in its interval and every interunit edge points forward.

For an exchange of consecutive real units i,j:

* The only changed precedence comparisons are between i and j. Only their two starts change, by +l_j and −l_i.
* The true fee changes by O_j p_i−O_i p_j, where symbols now denote unit totals. The two rank moments change as in §1.
* The directed S,R changes involve just the three old and three new boundaries, with zero gain/risk on dummy links.

Thus a linked sequence, start data and violation counters suffice for a constant number of operations. A dummy exchange rotates the front unit to the back or vice versa. It may change every start. Recompute all starts, all affected precedence counts against the moved unit and all objective totals from the unit summaries in O(m). There are at most m such exchanges because each unit crosses the dummy at most once.

Consequently checking the sweep's supporting orders and the chosen tie intermediates under the **actual** constraints, integer budget and original nonlinear score costs O(n+M+m² log m) operations including preparation and O(n+M+m²) space, where M is the DAG edge count. Any stored winner should still be reconstructed and verified before use. This is neither enumeration of all supported permutations in degenerate ties nor an exact constrained optimizer. It is a finite family of global block reorderings with an exact support interpretation.

A practical limitation is immediate: distinct calendar positions can cancel in both moments, and the probe does not price directed adjacency in its sorting criterion. Checking S,R during the sweep does not repair a poor candidate family. No empirical improvement is claimed.
