# TRIDENT: exactly when one physical link table prices all topological orders

Pure hand proof after H14. No measurement, run or change to any solver. This is a **fixed DAG, arbitrary linear extension** theorem. It extends neither the quantifier to all DAGs with the same table nor the necessity to an arbitrary subset filtered by rank windows or a fee cap. Sufficiency survives any such filtering. A concrete negative witness also survives when all its eight orders remain admitted.

## 1. The criterion

Write i<j for strict precedence by reachability, i∥j for incomparability, and use distinct notation [i before j] for the order in a specific permutation. For an arbitrary directed table c let

    H(π) = Σ_{i before j} c_ij,        Δ_ij = c_ij−c_ji.

A **physical link table** means a constant plus one number T_ab for each directed consecutive link a→b, with no slot index, history, or state label. Dummy start 0 and finish ∞ are harmless: the indicator that job i is first equals one minus the sum of its incoming real-link indicators, and similarly for last.

A triangle is a three-job antichain {x,y,z}. Within this triangle call x public if it has any incomparable job outside the triangle, and private otherwise. Equivalently x is public iff its degree in the incomparability graph exceeds two. A private job in a triangle belongs to no other triangle.

**Theorem.** H has a physical link table exact on all topological orders if and only if

    Δ_xy − Δ_xz − Δ_yz = 0                                      (1)

for every triangle and each **public** x in it. Interchanging y,z merely negates the test. There is no condition on pairs outside triangles.

For the actual fee c_ij=O_i p_j, the fixed terms L₀Σp+Σq_i O_i can be put in the constant. Then (1) is exactly

    (O_x+O_y)/(p_x+p_y) = (O_x+O_z)/(p_x+p_z).                  (2)

Indeed cross multiplication gives the negative of (1). The denominators are positive. If x and y are both public, the three two-job ratios must agree. Subtracting their common ratio times p from O leaves three numbers whose pairwise sums are zero. Hence all three jobs have the **same individual ratio** O_i/p_i. The result includes zero outputs.

The criterion and an explicit table take O(n³) elementary work and O(n²) space, including ordinary transitive closure. In particular a failure has a four-job certificate; success does not require processing exponentially many ideals.

## 2. Necessity: an eight-order trade of five against five

Take any triangle and a public x. There is an outside job e incomparable with x. If e is incomparable with y,z too, these four jobs are already an antichain. Otherwise, after reversing the whole poset if necessary, e is below at least one of y,z and above neither. It cannot be above one and below the other because y∥z. Replace e by a maximal job among

    {f : e≤f and (f<y or f<z)}.

It remains incomparable with x: f<x would imply e<x, and x<f would put x below y or z. There is now no outside job strictly between the chosen e and any of its successors in the triangle, by maximality. Thus the four form an order-convex set: any job strictly between two of its jobs would be inside it.

They can be made a consecutive block with the same exterior for every internal topological order. Put all strict outside predecessors of the block first in topological order. This set is closed under predecessors, and none of its elements needs a block job before it by convexity. Follow by the four jobs in any internal order and then the rest topologically.

The following two multisets of five block words are all allowed; the superscript "×2" denotes multiplicity.

    Left:    e x y z,   e y z x,   e y x z,   x e z y ×2.
    Right:   e x z y,   e z x y,   e z y x,   x e y z ×2.

They have identical histograms of first and last jobs and identical multiplicities of every real directed link. Thus every physical table has the same sum on both sides, including all exterior contributions. The counts of x before y, x before z, y before z on the left minus right are −1,+1,+1. All other order counts cancel. The total H difference is

    −Δ_xy + Δ_xz + Δ_yz.

Reversing the words back, when required, merely negates the difference and preserves equality of link counts. This proves (1). For **any** proposed link table the maximum absolute error over just these eight distinct orders is at least |Δ_xy−Δ_xz−Δ_yz|/10.

This trade is sharp in size on the four-job fork whose only relations are e<y and e<z. There are exactly eight legal orders, the six with e first and the two beginning x e. Physical values on the first six span dimension six: use just the six directed links of x,y,z. Each oriented three-cycle gives three pairwise sums of three link variables, an invertible 3-by-3 system over the reals. The indicator of starting with x supplies another dimension. The displayed trade bounds the dimension by seven, so it is exactly seven. The integer dependence has a coefficient 1, making this primitive trade the only dependence up to scaling. Two different equal-link-count multisets with common words canceled must therefore each have size at least five. On this fork the worst-case error lower bound is also attained for real tariffs: the attainable vectors form exactly the hyperplane of the trade, and perturbing the eight target values by equal absolute amounts in the signed direction that cancels the discrepancy reaches that hyperplane.

## 3. Sufficiency I: every pair outside triangles is directly priceable

Comparable pairs are constant. Consider i∥j with no job incomparable to both. We can recover [i before j] using a cut charge, even when i and j never become consecutive in the desired order. Let

    C = {v : v<j and v∥i},          E = C ∪ {j}.

On a link a→b, including dummy endpoints, assign the price

    [a≥i] [b∈E] − [b>i] [a∈C],                                 (3)

where ≥ and > are **poset** comparisons and 0<i<∞. They do not compare job IDs.

To verify this, temporarily let X be the indicator that i has already been seen at the link boundary after a and before b. Summing X([b∈E]−[a∈C]) gives exactly [i before j]: the incoming and outgoing values of X at every v∈C are identical because v≠i. If b∈E and a∉C, then a is comparable with i or is i. Otherwise a would be incomparable with i, hence comparable with j and necessarily below j, putting it in C. Thus here X=[a≥i]. If a∈C and b∉E, job j has not yet occurred and b is likewise comparable to i or equal to it, so X=[b>i]. If a∈C and b∈E both terms vanish in (3) and the X terms cancel. This proves (3).

Apply (3) to each unordered pair of this kind using one arbitrary orientation i,j, constant c_ji and weight Δ_ij. One does not need a separate n² loop per pair. Store the chosen weights as w_ij, zero elsewhere. For each i and job v form

    F_i(v) = [v∥i] Σ_{j:v<j} w_ij,       G_i(v)=F_i(v)+w_iv,

with both zero at dummies. Their combined price is

    Σ_i ( [a≥i] G_i(b) − [b>i] F_i(a) ).

Building the sums and then all link coefficients takes O(n³) work.

## 4. Sufficiency II: triangle terms

For every pair that occurs in a triangle put (c_ij+c_ji)/2 into the constant, **once per unordered pair**. The order-dependent part uses A_ij=Δ_ij/2, skew-symmetric. If two jobs x,y of a triangle are public, applying (1) at both gives Δ_xy=0 and Δ_xz=−Δ_yz. In particular any pair belonging to multiple triangles has zero skew term: both endpoints are public. We may therefore sum the following construction over triangles without double-counting any nonzero term. Triangles with all jobs public have all skew terms zero.

For one triangle compress the order to just its three markers. If they read a,b,c, its centered contribution is

    A_ab+A_ac+A_bc = U_ab + U_bc,
    U_ab = (3 A_ab + A_ac − A_bc)/2,

where c in the formula for U is the third marker. U is skew. Condition (1) at public x is exactly U_xy=U_xz, since their difference equals A_xy−A_xz−A_yz.

**Three private markers.** Every outsider is comparable to all three and is either below all or above all, as straddling two would order the markers. The three are consecutive. Charge U on their direct links.

**Two private markers y,z and one public x.** Every outsider is either below both y,z or above both. Call these classes E and L, including start in E and finish in L. No outsider lies between y and z. Put u=U_xy=U_xz. Give direct links y→z and z→y their U charges. Add u for an E→x link and −u for x→L.

Indeed x is first of the three iff its predecessor is in E. If x is first, its predecessor cannot be above y,z; conversely an immediate predecessor below both ensures neither has yet occurred. Similarly x is last iff its successor is in L. When x is first or last the private pair is physically adjacent. When x is middle, neither indicator fires and the compressed U values at x cancel.

**One private marker z and two public x,y.** Their centered contribution is

    λ ( [x before z] − [y before z] ),      λ=Δ_xz=−Δ_yz,

since Δ_xy=0. Every job outside x,y,z is comparable with z. For m=x use weight λ/2 and for m=y use −λ/2. Give that weight to the link into m if its predecessor is not in {x,y} and is strictly below z. Also give it to the link out of m if its successor is not in {x,y} and is at or below z. Include the two dummies as in (3).

If x,y are not adjacent, each receives both charges exactly when before z. If they are adjacent they are on the same side of z, so the desired difference is zero. Their two outside incidences either both fire with opposite weights or both fail; the interior link is not charged. This proves the last case, even if the edge x,y appears in further triangles. For the contest fee this case has λ=0 by (2); the construction matters for general directed pair tables.

There are at most n triangles having any private job, since each such job belongs to just one. The all-public ones need only testing. Thus a direct scan of all triples, marking triangle pairs and checking (1), followed by §§3–4 has the claimed complexity. These prices are real identities; for integer c, multiplying all constants and prices by four makes this particular construction integral. This is a representation result, not a relaxation of the fee budget.

## 5. Boundary examples

**Three or more independent nonempty chains, n≥4.** All stable merges are allowed. With at least four chains every incomparable pair lies in a four-antichain, so all chain-crossing ratios agree by (2). With three chains take one job from each. Some chain has at least two jobs; the two sampled from the other chains then have another incomparable neighbor and are both public. Again the three individual ratios must agree. Applying this to every triple forces all jobs to have the same ratio. Thus in these families **the original fee admits one physical table iff it is constant**. This includes two singleton chains and one chain of length two. In contrast, for two chains no triangle exists and every directed pair sum admits a physical table. For three singletons n=3, all are private and every ordered-pair objective is also admissible.

**Smallest positive fork with a genuinely varying triangle fee.** Use e<y,z only, all windows full, L₀=q_i=1, with

    job             e   x   y   z
    O               0   0   2   3
    p               1   1   1   2.

Only x is public in the triangle x,y,z. The two ratios in (2) are 2/2 and 3/3, equal although the individual ratios differ. The exact fee is

    16 − 2.5 [x first among x,y,z] + 2.5 [x last among x,y,z]
       + 0.5 [link y→z] − 0.5 [link z→y].

The first indicator is the sum of 0→x and e→x; the last is x→∞. For instance e x y z costs 14, whereas e y z x costs 19. Taking B=19 includes all eight orders.

**One private triangle job and nonconstant contest fee.** Use five jobs with a<y,z and x,z<b, no other generating relations. The incomparability graph is triangle x,y,z with leaves a at x and b at y. Only z is private in the triangle. Take p_i=q_i=L₀=1, O_a=0, O_b=2 and O_x=O_y=O_z=1. The triangle ratios coincide as required. The remaining variable pairs a,x and b,y are outside triangles. In fact

    C = 16 + [first job x] + [last job y].

The reference a x y z b costs 16. A reversal x before a is equivalent to x being first; b before y is equivalent to y being last. Full windows and B=18 include every order. This is minimal in n for this pattern with nonconstant original fee: at n=4 a single outside job making x and y public is incomparable to both; if z is private it is comparable to z, giving the second triangle through x,y. Both triangles force all four ratios equal. For an arbitrary pair objective already at n=4 with e<z only, [x before z]−[y before z] is a nonzero instance of the half-incidence rule above.

## 6. Scope

The property is not about being able to price one move at a time from a known order, which is much easier. It asks for the **same** position-free prices, exact on every order in the family. A single monotone exchange script can admit prices even when the full DAG family fails the four-job test. Conversely passing this test certifies exact physical prices even if additional windows or C≤B select only some orders. A failed test on the unfiltered DAG says nothing on its own about the filtered subset unless a whole witnessing trade survives.
