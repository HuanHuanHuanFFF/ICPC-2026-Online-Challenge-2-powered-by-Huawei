# Repair arbitrary fixed-slot prices into an assignment that respects true DAG

Credit: ExactOracle's existing monotone displacement matching and the older
CONE-MATH exchange proof give exact DAG/order feasibility on propagated unit
calendars. This note does **not** claim the exchange principle as new. The
extension is the least coordinatewise nonnegative affine repair of arbitrary
*real physical-slot unary prices* (true fixed-outside propagation and true
fixed adjacency) along only potentially invertible precedence pairs.

After genuine fixed absolute pins and precedence date propagation, index the
remaining real slots, not artificial stable positions. Let U_x(i) be any
finite integer unary price for keeping active task x at slot index i. For each
original active DAG edge x→y let L_x,R_x and L_y,R_y denote its compressed
allowed intervals. Both true lower and upper intervals are isotone, so any
inverted assignment t_y<t_x uses two distinct indices in the intersection
[L_y,R_x]. For every adjacent pair j,j+1 of indices in this intersection
require the corrected first difference on row x to be at least that on y:
  λ_x−λ_y ≥ max_j [(U_y(j+1)−U_y(j))−(U_x(j+1)−U_x(j))].
If the intersection contains fewer than two indices, no inversion is possible
and there is no constraint. This is exactly the affine-slope condition for all
two-slot exchange inequalities on the intersection. Its truer physical prices
may be signed. The componentwise smallest nonnegative slope vector follows by a
reverse topological pass, starting at zero and taking maxima of known successor
slope plus the corresponding (possibly negative) deficit. It sees no future
target. Merely applying an arbitrary hand-tuned positive slant is not the result.

Run complete interval Hungarian assignment on U_x(i)+λ_x i. An inverted edge
can exchange the two slots (both original propagated windows still hold). By
the exchange inequality the *corrected* objective cannot rise; since it was an
optimum, the move is a tie. Swapping decreases inversions measured in a fixed
topological order so repeated actual inversions yield a truly legal optimizer
of the corrected objective. The same repair of the **uncorrected** optimum
remains legal but may worsen the raw price: separate matched control. Compressed
slot spaces may have arbitrary fixed holes in physical time, but each single
job's allowed set of the available slots must be contiguous in index. Using
extra task-specific hole constraints invalidates the exchange proof.

A useful original price is P_x*fixedO_before(t)+O_x*fixedP_after(t), plus real
directed arcs to any immediately neighboring fixed job, at a fixed score
tangent (integer quantization is explicit). This accounts for every mixed
fixed-active fee and adjacency exactly before quantizing; active-active fee
and seams are omitted by this unary representation. At equal O/P for all
active tasks, their mutual fees are order-independent; if no active physical
slots touch, no active-active seams are omitted. In that special case an
uncorrected DAG-Monge unary tangent with the true price is exact as a linear
optimization without B, and a feasible word optimizing its own true log tangent
certifies the original nonlinear optimum in that fixed-support domain. The
generic quantized calibrated variant makes **no** such optimality claim, never
treats the slope adjustment as true fee, and checks real C<=B after decoding.

Test independent enumeration of arbitrary signed unary matrices in all small
precedence/window geometries, including disjoint common slots and many holes;
separately model the true words/price in large observed raw damaged drafts. Its
point is a different candidate generator that can move >16 tasks in wide
geometry, not another narrow chart or a Hungarian estimate misidentified as
the final model score.

**Lazy strict coordinate cuts (additional).** For an observed actual inverted
pair x→y assigned t_x=j>i=t_y, add only
  λ_x−λ_y > [U_x(i)+U_y(j)−U_x(j)−U_y(i)] / (j−i).
At integer prices use floor of this rational plus one. This is stricter than
an exactly tied incumbent and weaker than imposing the whole worst slope
everywhere. In any later exact corrected optimum, that same named inverted
seat pair is impossible: swapping these two admissible positions would improve
it. Every observed inversion therefore raises the corresponding DAG difference
constraint strictly and forbids at least one actual coordinate inversion.
There are finitely many; iteration terminates (even without a fallback
sort) with a true DAG window assignment. A bounded ordinary probe uses at
most three iterations and reports unknown rather than a geometry impossibility.
If the completely uncorrected minimum already respects DAG, it returns with
no distortion. Optimality is terminal corrected unary only.
